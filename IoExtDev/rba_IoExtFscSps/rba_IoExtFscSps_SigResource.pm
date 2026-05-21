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

package rba_IoExtFscSps_SigResource;

use conf_process;
use strict;
use warnings;
use Data::Dumper;
use rba_IoExtFscSps_Library qw(exitError getEcuContent getEcuValue getContainers);

########################################################################################################################
#
# Constructor
#
# Initialise a HWconf signal with the values given by the configuration
#
# \param   [0]  Self object
#          [x]  HwPtr     -> hold the sequencer name
#          [x]  datPtr    -> hold the signal name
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
    unless(exists($PARA_h{HwPtr}))  { exitError("rba_IoExtFscSps_SigResource::new Configuration 'HwPtr' must be given");}

    $self_ph->{HwModule}   = getEcuValue  ($PARA_h{HwPtr}, 'Module',               "DUMMY");
    $self_ph->{HwFileRef}  = getEcuValue  ($PARA_h{HwPtr}, 'FileRef',              "DUMMY");
    $self_ph->{DevChSeq}   = getEcuContent($PARA_h{HwPtr}, 'rba_IoExtFscSps_HwConf__KEY'  );
    $self_ph->{CurrSrc}    = undef;

    #---------------------------------------------------------------------------------------------------------------------
    # Setup config set name and configuration source
    unless(exists($PARA_h{datPtr})) { exitError("rba_IoExtFscSps_SigResource::new Configuration 'datPtr' must be given");}

    $self_ph->{Module}     = getEcuValue  ($PARA_h{datPtr}, 'Module',               $self_ph->{HwModule} );
    $self_ph->{FileRef}    = getEcuValue  ($PARA_h{datPtr}, 'FileRef',              $self_ph->{HwFileRef});
    $self_ph->{SpsName}    = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_HwConfSignal__KEY'          );
    $self_ph->{AOut}       = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_HwConfSignalAOut',   "DUMMY");
    $self_ph->{Hs}         = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_HwConfSignalHSFet',  "DUMMY");
    $self_ph->{Ls}         = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_HwConfSignalLSFet',  "DUMMY");
    $self_ph->{Sense}      = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_HwConfSignalSense',  "DUMMY");
    $self_ph->{State}      = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_HwConfSignalState',  "DUMMY");

    #-------------------------------------------------------------------------------------------
    # check if sense and AOut are configured as pair
    if(   ( ('DUMMY' ne $self_ph->getSense()) &&  ('DUMMY' eq $self_ph->getAOut()) )
       || ( ('DUMMY' eq $self_ph->getSense()) &&  ('DUMMY' ne $self_ph->getAOut()) )
      )
    {
        exitError( "rba_IoExtFscSps_HwConfSignal::new [".$self_ph->{SpsName}."]          \n".
                   " not complete measurement config -> please configure :               \n".
                   "  rba_IoExtFscSps_HwConfSignalSense : used measurement channel       \n".
                   "  and                                                                \n".
                   "  rba_IoExtFscSps_HwConfSignalAOut  : used for ADC                   \n".
                   "---------------------------------------------------------------------\n".
                   " Current values :                                                    \n".
                   " AOut    :".$self_ph->getAOut.                                      "\n".
                   " Sense   :".$self_ph->getSense.                                     "\n".
                   " Module  :".$self_ph->{Module}.                                     "\n".
                   " FileRef :".$self_ph->{FileRef}.                                    "\n"
                 )
    }

    #-------------------------------------------------------------------------------------------
    # store optional linked signal
    my @links_s            = getContainers($PARA_h{datPtr}, 'rba_IoExtFscSps_HwConfSignalLnkSig', 0);

    if ( 1 < scalar @links_s )
    {
        exitError( "rba_IoExtFscSps_HwConfSignal::new [".$self_ph->{SpsName}."]          \n".
                   "to many linked signals for this signal                               \n".
                   "---------------------------------------------------------------------\n".
                   "LS Fet       :.".$self_ph->{Hs}.                                    "\n".
                   "HS Fet       :.".$self_ph->{Ls}.                                    "\n".
                   "Module       :.".$self_ph->{Module}.                                "\n".
                   "FileRef      :.".$self_ph->{FileRef}.                               "\n".
                   "---------------------------------------------------------------------\n".
                   join (" ",@links_s)
                  );
    }

    $self_ph->setLink("DUMMY");
    foreach my $link_ph ( @links_s )
    {
        $self_ph->setLink( getEcuValue($link_ph, 'content') );
    }

    #-------------------------------------------------------------------------------------------
    # store used stage
    if    (  ( $self_ph->{Hs} eq "DUMMY" )   # <-- use LS
           &&( $self_ph->{Ls} ne "DUMMY" )
          )
    {
        $self_ph->{Stage} = $self_ph->{Ls};
    }
    elsif (  ( $self_ph->{Hs} ne "DUMMY" )   # <-- use HS
           &&( $self_ph->{Ls} eq "DUMMY" )
          )
    {
        $self_ph->{Stage} = $self_ph->{Hs};
    }
    elsif (  ( $self_ph->{Hs} ne "DUMMY" )   # <-- use LS
           &&( $self_ph->{Ls} ne "DUMMY" )   # <-- use HS
          )
    {
        $self_ph->{Stage}   = $self_ph->{Ls};
        $self_ph->{CurrSrc} = $self_ph->{Hs}
    }
    else
    {
        exitError( "rba_IoExtFscSps_HwConfSignal::new [".$self_ph->{SpsName}."]          \n".
                   " missing Fet config for HWConf signal                                \n".
                   "---------------------------------------------------------------------\n".
                   "LS Fet       :.".$self_ph->{Hs}.                                    "\n".
                   "HS Fet       :.".$self_ph->{Ls}.                                    "\n".
                   "Module       :.".$self_ph->{Module}.                                "\n".
                   "FileRef      :.".$self_ph->{FileRef}.                               "\n"
                  );
    }

    return($self_ph);
}

########################################################################################################################
#
# simple methods
#
# \param   [0]  Self object
#
########################################################################################################################
sub getModule    { return( $_[0]->{Module}      )  ; }
sub getFileRef   { return( $_[0]->{FileRef}     )  ; }
sub getSpsName   { return( $_[0]->{SpsName}     )  ; }
sub getAOut      { return( $_[0]->{AOut}        )  ; }
sub getStage     { return( $_[0]->{Stage}       )  ; }
sub getSense     { return( $_[0]->{Sense}       )  ; }
sub getPin       { return( $_[0]->{State}       )  ; } # PIN return the used STATE pin
sub setPin       {         $_[0]->{State} = $_[1]  ; }
sub getDevChSeq  { return( $_[0]->{DevChSeq}    )  ; }
sub getDevCh     { $_[0]->getDevChSeq  =~ m/(DEV\d+CH\d+)/;
                   return($1);
                 }
sub getDev       { $_[0]->getDevChSeq  =~ m/DEV(\d+)/;
                   return($1);
                 }
sub getCh        { $_[0]->getDevChSeq  =~ m/CH(\d+)/;
                   return($1);
                 }
sub getSeq       { $_[0]->getDevChSeq  =~ m/SEQ(\d+)/;
                   return($1);
                 }
sub getHwModule  { return( $_[0]->{HwModule}    )  ; }
sub getHwFileRef { return( $_[0]->{HwFileRef}   )  ; }
sub getCurrSrc   { return( $_[0]->{CurrSrc}     )  ; }
sub getLink      { return( $_[0]->{Link}        )  ; }
sub setLink      {         $_[0]->{Link} = $_[1]   ; }

########################################################################################################################
{
  1;
}
