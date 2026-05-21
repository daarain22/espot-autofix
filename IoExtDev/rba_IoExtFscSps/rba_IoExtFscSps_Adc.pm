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

package rba_IoExtFscSps_Adc;

use conf_process;
use strict;
use warnings;
use Data::Dumper;
use rba_IoExtFscSps_Stage;
use rba_IoExtFscSps_Library qw(exitError);



########################################################################################################################
#
# Constructor
#
# Initialise a ADC object
#
# \param   [0]  Self object
# \param   [1]  stageList
# \param   [2]  dirPtr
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

    #-------------------------------------------------------------------------------------------
    # check the input parameter
    unless(exists($PARA_h{stageList})) { exitError("rba_IoExtFscSps_Adc::new Configuration 'stageList' must be given"); }
    unless(exists($PARA_h{dirPtr}))    { exitError("rba_IoExtFscSps_Adc::new Configuration 'dirPtr' must be given");    }

    $self_ph->{dirPtr} = $PARA_h{dirPtr};
    #---------------------------------------------------------------------------------------------------------------------
    # collect sense stuff
    foreach my $stg_obj ( @{$PARA_h{stageList}} )
    {
        # check if new sense
        unless ( defined $self_ph->{Sense} )
        {
            # write the value
            $self_ph->{DevChSeq}        = $stg_obj->getDevChSeq;
            $self_ph->{Sense}           = $stg_obj->getSense;
            $self_ph->{SenseGain}       = $stg_obj->getSenseGain;
            $self_ph->{SenseShunt}      = $stg_obj->getSenseShunt;
            $self_ph->{AOut}            = $stg_obj->getAOut;
            $self_ph->{AOutGain}        = $stg_obj->getAOutGain;
            $self_ph->{AOutSwitchDelay} = $stg_obj->getAOutSwitchDelay;
            $self_ph->{IntervalMeas}    = $stg_obj->getIntervalMeas;

            if (  ( $self_ph->getSense           eq "DUMMY" )
                ||( $self_ph->getSenseShunt      eq "DUMMY" )
                ||( $self_ph->getSenseGain       eq "DUMMY" )
                ||( $self_ph->getAOut            eq "DUMMY" )
                ||( $self_ph->getAOutSwitchDelay eq "DUMMY" )
                ||( $self_ph->getAOutGain        eq "DUMMY" )
               )
            {
                exitError("rba_IoExtFscSps_Adc : uncomplete current measurement data                      \n".
                          "                                                                               \n".
                          "  Sequencer       ".$self_ph->getDevChSeq.       "                             \n".
                          "  Sense           ".$self_ph->getSense.          " -> given HwConf             \n".
                          "  Sense-Gain      ".$self_ph->getSenseGain.      " -> given by SignalParameter \n".
                          "  Sense-Shunt     ".$self_ph->getSenseShunt.     " -> given by SignalParameter \n".
                          "  AOut            ".$self_ph->getAOut.           " -> given HwConf             \n".
                          "  AOut-Gain       ".$self_ph->getAOutGain.       " -> given by SignalParameter \n".
                          "  AOut-SwitchDelay".$self_ph->getAOutSwitchDelay." -> given by SignalParameter \n".
                          "  IntervalMeas    ".$self_ph->getIntervalMeas.   " -> given by SignalParameter \n".
                          "-------------------------------------------------------------------------------\n"
                         );
            }
        }
        else
        {
            # check the value
            if (  ($self_ph->getDevChSeq         ne  $stg_obj->getDevChSeq)
                ||($self_ph->getSense            ne  $stg_obj->getSense)
                ||($self_ph->getSenseGain        !=  $stg_obj->getSenseGain)
                ||($self_ph->getSenseShunt       !=  $stg_obj->getSenseShunt)
                ||($self_ph->getAOut             ne  $stg_obj->getAOut)      
                ||($self_ph->getAOutGain         !=  $stg_obj->getAOutGain)
                ||($self_ph->getAOutSwitchDelay  !=  $stg_obj->getAOutSwitchDelay)
                ||($self_ph->getIntervalMeas     !=  $stg_obj->getIntervalMeas)
               )
            {
                exitError("rba_IoExtFscSps_Adc::new given 'stageList' hold stages on different vsense                     \n".
                          "-----------------------------------------------------------------------------------------------\n".
                          "  Sequencer        ".$self_ph->getDevChSeq       ." - ".$stg_obj->getDevChSeq                ."\n".
                          "  Sense            ".$self_ph->getSense          ." - ".$stg_obj->getSense                   ."\n".
                          "  Sense-Gain       ".$self_ph->getSenseGain      ." - ".$stg_obj->getSenseGain               ."\n".
                          "  Sense-Shunt      ".$self_ph->getSenseShunt     ." - ".$stg_obj->getSenseShunt              ."\n".
                          "  AOut             ".$self_ph->getAOut           ." - ".$stg_obj->getAOut                    ."\n".
                          "  AOut-Gain        ".$self_ph->getAOutGain       ." - ".$stg_obj->getAOutGain                ."\n".
                          "  AOut-SwitchDelay ".$self_ph->getAOutSwitchDelay." - ".$stg_obj->getAOutSwitchDelay         ."\n".
                          "  IntervalMeas     ".$self_ph->getIntervalMeas   ." - ".$stg_obj->getIntervalMeas            ."\n".
                          "-----------------------------------------------------------------------------------------------\n"
                         );
            }
        }

        # add complete stage object to the adc
        push ( @{$self_ph->{stages}} ,$stg_obj );

    }

    return($self_ph);
}

########################################################################################################################
#
# getPush_FscSig return the FscSig push data for the adc object
#
# \param   [0]  Self object
#
########################################################################################################################
sub getPush_FscSig
{
    my $self_ph = $_[0];
    my @result_a = ();

    if ( 0 < $self_ph->getNumStages && defined($self_ph->getIntervalMeas()))
    {
        foreach my $stg_obj ($self_ph->getStages)
        {
            my $rba_IoSigFsc_Signal_ph;
            $rba_IoSigFsc_Signal_ph->{rba_IoSigFsc_Signal__KEY}{content}   = "SPS_".$stg_obj->getSpsName;
            $rba_IoSigFsc_Signal_ph->{FileRef}                             = 'rba_IoExtFscSps_Adc.pm';
            $rba_IoSigFsc_Signal_ph->{Module}                              = 'rba_IoExtFscSps';
            $rba_IoSigFsc_Signal_ph->{rba_IoSigFsc_SignalType}             = [ {content => "GetVar"  },] ;
            push (@result_a, $rba_IoSigFsc_Signal_ph);
        }
    }
    return(@result_a);
}

########################################################################################################################
#
# simple get methods
#
# \param   [0]  Self object
#
########################################################################################################################
sub getIdx            { return(         $_[0]->{Idx}              ); }
sub setIdx            {                 $_[0]->{Idx} = $_[1];        }

sub getSense          { return(         $_[0]->{Sense}            ); }
sub getSenseId        {
                        $_[0]->getSense() =~ m/VSENSE(\d+)/i;
                        return($1);
                      }

sub getSenseGain      { return(       $_[0]->{SenseGain}          ); }
sub getSenseShunt     { return(       $_[0]->{SenseShunt}         ); }
sub getAOut           { return(       $_[0]->{AOut}               ); }
sub getAOutGain       { return(       $_[0]->{AOutGain}           ); }
sub getAOutSwitchDelay{ return(       $_[0]->{AOutSwitchDelay}    ); }
sub getIntervalMeas   { return(       $_[0]->{IntervalMeas}       ); }

sub getDevChSeq       { return(         $_[0]->{DevChSeq}         ); }
sub getDevCh          { $_[0]->getDevChSeq  =~ m/(DEV\d+CH\d+)/;
                        return($1); 
                      }
sub getDev            { $_[0]->getDevChSeq  =~ m/DEV(\d+)/;
                        return($1); 
                      }
sub getCh             { $_[0]->getDevChSeq  =~ m/CH(\d+)/;
                        return($1); 
                      }
sub getSeq            { $_[0]->getDevChSeq  =~ m/SEQ(\d+)/;
                        return($1); 
                      }

sub getStages         { return(       @{$_[0]->{stages}}          ); }
sub getNumStages      { return(scalar(@{$_[0]->{stages}})         ); }

sub getStgNames       {
                          my @names_a;
                          foreach my $stg_obj ( @{$_[0]->{stages}} )
                          {
                              push  @names_a , $stg_obj->getStage ;
                          }
                          return(@names_a);
                      }

sub getNumGetVars     { return(scalar ( $_[0]->getStages)         ); }

sub getMaxGetVarIdx   { my $maxIdx = undef;
                        foreach my $obj_ph ( $_[0]->getStages )
                        {
                            if ( defined $obj_ph->getGetVarIdx )
                            {
                                if ( defined $maxIdx )
                                {
                                    if ( $maxIdx < $obj_ph->getGetVarIdx )
                                    {    $maxIdx = $obj_ph->getGetVarIdx; }
                                }
                                else
                                {
                                    $maxIdx = $obj_ph->getGetVarIdx;
                                }
                            }
                        }
                        return($maxIdx );
                      }

########################################################################################################################
{
  1;
}
