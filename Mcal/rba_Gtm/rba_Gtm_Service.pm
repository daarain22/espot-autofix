#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#
####################################################################################################
# Script used to generate configuration files for CORE HWE DMA module:
# - rba_Gtm_Service_PBcfg.h
# - rba_Gtm_Service_PBcfg.c
# - rba_Gtm_Service_Report.txt
#
#
# The script checks if the configuration is vaid and generates necessary runtime data structures
#
#
# Author: CDG-SMT/ESA1 - Geß
####################################################################################################
package rba_Gtm_Service;
require Exporter;

use conf_process;
use POSIX "fmod";
use strict;
use warnings;
use Data::Dumper;
use Getopt::Long;

sub Service_Forward
{
  my $path_csources_s = $_[1][0];
  my $path_headers_s  = $_[1][1];
  my $path_scripts_s  = $_[2];
  my $path_Reports_s  = $_[1][5];

  my $xGtm_ph;
  my %xConfig_h;          # main input hash
  my %xPinIntrLut_h;
  my %xSyncPwmLut_h;
  my %xDioFastOffLut_h;
  my @xPbVars;
  my %locGtm_ch;

  # require Lib
  require "$path_scripts_s/rba_Gtm_Lib.pm";

  # Get the ECUC values for this module
  $xGtm_ph = conf_process::Pop("rba_Gtm");

  # read configuration data, build up main hash
  %xConfig_h = Service_Read($xGtm_ph,
                            \%xPinIntrLut_h,
                            \%xSyncPwmLut_h,
                            \%xDioFastOffLut_h);

  # generate special report file containing the main hash
  conf_process::GenerateFile($path_Reports_s."rba_Gtm_Service.txt",
                             "\n%xDioFastOffLut_h:\n" . Dumper( \%xDioFastOffLut_h ) .
                             "\n%xPinIntrLut_h:\n" .    Dumper( \%xPinIntrLut_h ) .
                             "\n%xSyncPwmLut_h:\n" .    Dumper( \%xSyncPwmLut_h ) .
                             "\n%xConfig_h:\n" .        Dumper( \%xConfig_h ));

  # forward information to other modules
  Service_Communicate(\%xConfig_h,
                      \%xPinIntrLut_h,
                      \%xSyncPwmLut_h);

}

# Service_Read creates %xConfig_h, %xDioFastOffLut_h, %xSyncPwmLut_h and %xPinIntrLut_h
sub Service_Read
{
  my $xEcuc_ph          = $_[0];
  my $xPinIntrLut_ph    = $_[1];
  my $xSyncPwmLut_ph    = $_[2];
  my $xDioFastOffLut_ph = $_[3];
  my %xResult_h;
  my $rba_GtmConfig_ph = undef;

  # get pointer to post build configuration
  $rba_GtmConfig_ph     = $xEcuc_ph->{'rba_Gtm_Config'};

  # Loop over all available PostBuild configurations
  foreach my $outerKey_s (@{$rba_GtmConfig_ph})
  {
    my $xPbVar_s          = $outerKey_s->{'rba_Gtm_Config__KEY'}{'content'};
    my $xConfig_Module_s  = $outerKey_s->{'Module'};
    my $xConfig_FileRef_s = $outerKey_s->{'FileRef'};

    conf_process::Log("Pbs variant name: $xPbVar_s");

    ##############################
    #           PinIntr          #
    ##############################
    # Loop over all available PinIntr configuration sets
    foreach my $key_s (@{$outerKey_s->{'rba_Gtm_Z_Services'}->{rba_Gtm_PinInt}})
    {
      # read configuration data and remove whitespaces where not needed
      my $xShortName_s = rba_Gtm_Lib::RmWs($key_s->{'rba_Gtm_PinInt__KEY'}{'content'});
      my $xModRef_s    = $key_s->{'Module'};
      my $xFileRef_s   = $key_s->{'FileRef'};
      my $xModule_s    = rba_Gtm_Lib::RmWs($key_s->{'rba_Gtm_PinInt_1_Module'}{'content'});
      my $xChannel_s   = rba_Gtm_Lib::RmWs($key_s->{'rba_Gtm_PinInt_2_Channel'}{'content'});
      my $xInpConn_s   = rba_Gtm_Lib::RmWs($key_s->{'rba_Gtm_PinInt_3_InpConn'}{'content'});
      my $xTrg_s       = $key_s->{'rba_Gtm_PinInt_4_Trg'}{'content'};
      my $xFleRe_s     = "1 us";
      my $xFleFe_s     = "1 us";
      my $xIsr_s       = rba_Gtm_Lib::RmWs($key_s->{'rba_Gtm_PinInt_7_Isr'}{'content'});
      my $xHeader_s    = "none";
      my $xStatus_s    = "clean";

      # read optional parameter
      if (exists($key_s->{'rba_Gtm_PinInt_5_FltRe'}{'content'}))
      {
        $xFleRe_s = rba_Gtm_Lib::RmWs($key_s->{'rba_Gtm_PinInt_5_FltRe'}{'content'});
      }
      if (exists($key_s->{'rba_Gtm_PinInt_6_FltFe'}{'content'}))
      {
        $xFleFe_s = rba_Gtm_Lib::RmWs($key_s->{'rba_Gtm_PinInt_6_FltFe'}{'content'});
      }
      if (exists($key_s->{'rba_Gtm_PinInt_8_IsrHeader'}{'content'}))
      {
        $xHeader_s = rba_Gtm_Lib::RmWs($key_s->{'rba_Gtm_PinInt_8_IsrHeader'}{'content'});
      }
      $xResult_h{Pb}{$xPbVar_s}{PinIntr}{$xShortName_s}{Module}  = $xModule_s;
      $xResult_h{Pb}{$xPbVar_s}{PinIntr}{$xShortName_s}{Channel} = $xChannel_s;
      $xResult_h{Pb}{$xPbVar_s}{PinIntr}{$xShortName_s}{Input}   = $xInpConn_s;
      $xResult_h{Pb}{$xPbVar_s}{PinIntr}{$xShortName_s}{Trg}     = lc($xTrg_s);
      $xResult_h{Pb}{$xPbVar_s}{PinIntr}{$xShortName_s}{FleRe}   = $xFleRe_s;
      $xResult_h{Pb}{$xPbVar_s}{PinIntr}{$xShortName_s}{FleFe}   = $xFleFe_s;
      $xResult_h{Pb}{$xPbVar_s}{PinIntr}{$xShortName_s}{Isr}     = $xIsr_s;
      $xResult_h{Pb}{$xPbVar_s}{PinIntr}{$xShortName_s}{Header}  = $xHeader_s;
      $xResult_h{Pb}{$xPbVar_s}{PinIntr}{$xShortName_s}{Status}  = $xStatus_s;
      # fill PinIntr Pb look-up table
      $$xPinIntrLut_ph{$xShortName_s}{$xPbVar_s} = $xModule_s."_".$xChannel_s;
    }
    ##############################
    #           SyncPwm          #
    ##############################
    # Loop over all available SyncPwm configuration sets
    foreach my $key_s (@{$outerKey_s->{'rba_Gtm_Z_Services'}->{rba_Gtm_SyncPwm}})
    {
      # read configuration data and remove whitespaces where not needed
      my $xShortName_s = rba_Gtm_Lib::RmWs($key_s->{rba_Gtm_SyncPwm__KEY}{content});
      my $xModRef_s    = $key_s->{Module};
      my $xFileRef_s   = $key_s->{FileRef};
      my $xInpConn_s   = rba_Gtm_Lib::RmWs($key_s->{rba_Gtm_SyncPwm_1_InpConn}{content});
      my $numTim_s     = $key_s->{rba_Gtm_SyncPwm_2_Tim}{content};
      my $numTimCh_s   = $key_s->{rba_Gtm_SyncPwm_3_TimCh}{content};
      my $xSyncEdge_s  = $key_s->{rba_Gtm_SyncPwm_4_SyncEdge}{content};
      my $swtFilter_s  = 0;
      my $xIsr_s       = "NULL_PTR";
      my $xHeader_s    = "none";
      my $xPolarity_s;
      my $numAtom_s;
      my $numAtomCh_s;
      my $xStatus_s    = "clean";
      $$xSyncPwmLut_ph{In}{$xShortName_s}{numOutGroupMax} = 0 unless (defined $$xSyncPwmLut_ph{In}{$xShortName_s}{numOutGroupMax});

      # read optional configuration parameters
      if (exists($key_s->{rba_Gtm_SyncPwm_5_Isr}{content}))
      {
        $xIsr_s = rba_Gtm_Lib::RmWs($key_s->{rba_Gtm_SyncPwm_5_Isr}{content});
      }
      if (exists($key_s->{'rba_Gtm_SyncPwm_6_IsrHeader'}{'content'}))
      {
        $xHeader_s = rba_Gtm_Lib::RmWs($key_s->{'rba_Gtm_SyncPwm_6_IsrHeader'}{'content'});
      }
      if (exists($key_s->{rba_Gtm_SyncPwm_7_InputFilter}{content}))
      {
        $swtFilter_s = conf_process::GetBoolean($key_s->{rba_Gtm_SyncPwm_7_InputFilter}{content});
      }

      # loop through all configured output groups
      foreach my $xOutKey_s (@{$key_s->{rba_Gtm_SyncPwm_Out}})
      {
        my @xOutput_s  = ();
        my $xAtomKey_s = rba_Gtm_Lib::RmWs($xOutKey_s->{rba_Gtm_SyncPwm_Out__KEY}{content});
        my $xCallBack_s = "none";
        my $xCBHeader_s = "none";
        my $xSpan_s     = 1;
        $xPolarity_s   = $xOutKey_s->{rba_Gtm_SyncPwm_5_Polarity}{content};
        $numAtom_s     = $xOutKey_s->{rba_Gtm_SyncPwm_6_Atom}{content};
        $numAtomCh_s   = $xOutKey_s->{rba_Gtm_SyncPwm_7_AtomCh}{content};
        # initialise output ISR marker with FALSE
        $$xSyncPwmLut_ph{Out}{$xAtomKey_s}{IsrRqed} = "FALSE";
        # add to look-up table
        $$xSyncPwmLut_ph{Out}{$xAtomKey_s}{Timer}{$xPbVar_s} = "${numAtom_s}_${numAtomCh_s}";
        $$xSyncPwmLut_ph{Out}{$xAtomKey_s}{Group}            = $xShortName_s;
        # check if an output span is configured
        if ( exists($xOutKey_s->{'rba_Gtm_SyncPwm_4_Span'}) )
        {
          $xSpan_s = $xOutKey_s->{rba_Gtm_SyncPwm_4_Span}{content};
        }
        # check if an output connection is configured
        if ( exists($xOutKey_s->{'rba_Gtm_SyncPwm_8_OutConn'}) )
        {
          # loop through all configured output connections
          foreach my $xKey1_s (@{$xOutKey_s->{'rba_Gtm_SyncPwm_8_OutConn'}})
          {
            my $xConn_s    = rba_Gtm_Lib::RmWs($xKey1_s->{content});
            my $xFileRef_s = $xKey1_s->{FileRef};
            # discard other than Port or direct Msc connections because connections are normally pushed directly to Atom request
            # a power stage connection is only pushed for docu means
            if ( $xConn_s =~ m/PORT|MSC|ADC/ )
            {
              # divide $xConn_s
#              $xConn_s =~ m/PORT_(\w+)_0?(\d+)/;
              # add to local array
              push (@xOutput_s, {Conn    => $xConn_s,
                                 FileRef => $xFileRef_s,
#                                 PortKey => "${xAtomKey_s}_P$1_$2"
                                }
                   );
            }
#            elsif ( $xConn_s =~ m/MSC|ADC/ )
#            {
#              # add to local array
#              push (@xOutput_s, {Conn    => $xConn_s,
#                                 FileRef => $xFileRef_s,
#                                 PortKey => "none"});
#            }
            else
            {
              # do nothing for other connections
            }
          }
        }
        # check if a call-back is configured
        if ( exists($xOutKey_s->{'rba_Gtm_SyncPwm_9_Isr'}) )
        {
          # read call-back function name
          $xCallBack_s = $xOutKey_s->{rba_Gtm_SyncPwm_9_Isr}{content};
          # check if a header is given
          if ( exists($xOutKey_s->{'rba_Gtm_SyncPwm_9a_IsrHeader'}) )
          {
            $xCBHeader_s = $xOutKey_s->{'rba_Gtm_SyncPwm_9a_IsrHeader'}{content};
          }
          else
          {
            conf_process::Exit("----------------------------------------------------\n" .
                               " Error in GTM - SyncPwm configuration \n" .
                               " Missing call-back header in SyncPwm group $xShortName_s. \n" .
                               " Output ID $xOutKey_s \n" .
                               " ISR name $xCallBack_s \n" .
                               "---------------------------------------------------- \n\n");
          }
          # create $xSyncPwmLut_ph entry
          $$xSyncPwmLut_ph{Out}{$xAtomKey_s}{Isr}{$xPbVar_s} = $xCallBack_s;
          # set ISR marker to TRUE because at least one call-back is given
          $$xSyncPwmLut_ph{Out}{$xAtomKey_s}{IsrRqed} = "TRUE";
        }
        else
        {
          # indicate no call-back is configured
          $$xSyncPwmLut_ph{Out}{$xAtomKey_s}{Isr}{$xPbVar_s} = "NULL_PTR";
        }
        $xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{Out}{$xAtomKey_s}{CallBack}       = $xCallBack_s;
        $xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{Out}{$xAtomKey_s}{CallBackHeader} = $xCBHeader_s;
        $xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{Out}{$xAtomKey_s}{Atom}      = $numAtom_s;
        $xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{Out}{$xAtomKey_s}{AtomCh}    = $numAtomCh_s;
        $xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{Out}{$xAtomKey_s}{Polarity}  = $xPolarity_s;
        $xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{Out}{$xAtomKey_s}{Span}      = $xSpan_s;
        @{$xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{Out}{$xAtomKey_s}{Output}} = @xOutput_s;
      }
      # determine maximum number of output groups per input group (across all Pb variants of current input group)
      if (scalar keys %{$xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{Out}}
         > $$xSyncPwmLut_ph{In}{$xShortName_s}{numOutGroupMax} )
      {
        $$xSyncPwmLut_ph{In}{$xShortName_s}{numOutGroupMax} = scalar keys %{$xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{Out}};
      }

      # push to global hash
      $xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{InpConn}   = $xInpConn_s;
      $xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{Tim}       = $numTim_s;
      $xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{TimCh}     = $numTimCh_s;
      $xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{SyncEdge}  = $xSyncEdge_s;
      $xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{InpFltr}   = $swtFilter_s;
      $xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{Isr}       = $xIsr_s;
      $xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{Header}    = $xHeader_s;
      $xResult_h{Pb}{$xPbVar_s}{SyncPwm}{$xShortName_s}{Status}    = $xStatus_s;
      # fill SyncPwm Pb look-up table
      $$xSyncPwmLut_ph{In}{$xShortName_s}{Timer}{$xPbVar_s} = "${numTim_s}_${numTimCh_s}";
    }

    ##############################
    #         DioFastOff         #
    ##############################
    # Loop over all available DioFastOff configuration sets
    foreach my $key_s (@{$outerKey_s->{'rba_Gtm_Z_Services'}->{rba_Gtm_DioFastOff}})
    {
      # read configuration data
      my $xShortName_s = $key_s->{rba_Gtm_DioFastOff__KEY}{content};
      my $xModRef_s    = $key_s->{Module};
      my $xFileRef_s   = $key_s->{FileRef};
      my $xOutPort_s   = $key_s->{rba_Gtm_DioFastOff_1_OutPort}{content};
      my $xOutInv_s    = 0;
      my $xOutInit_s   = "Idle";
      my $xTrgPort_s   = $key_s->{rba_Gtm_DioFastOff_4_TriggerPort}{content};
      my $xTrgMode_s   = $key_s->{rba_Gtm_DioFastOff_5_TriggerMode}{content};
      my $xTrgFltr_s   = 0;
      my $xFmDelay_s   = 0;
      my $xStatus_s    = "clean";

      # allow optional DIO prefix, replace by 'PORT'
      $xOutPort_s =~ s/DIO/PORT/;

      # read optional configuration parameter rba_Gtm_DioFastOff_2_OutInvert
      if (exists($key_s->{rba_Gtm_DioFastOff_2_OutInvert}{content}))
      {
        $xOutInv_s = conf_process::GetBoolean($key_s->{rba_Gtm_DioFastOff_2_OutInvert}{content});
      }

      # read optional configuration parameter rba_Gtm_DioFastOff_3_OutInit
      if (exists($key_s->{rba_Gtm_DioFastOff_3_OutInit}{content}))
      {
        $xOutInit_s = $key_s->{rba_Gtm_DioFastOff_3_OutInit}{content};
      }

      # read optional configuration parameter rba_Gtm_DioFastOff_6_TriggerFilter
      if (exists($key_s->{rba_Gtm_DioFastOff_6_TriggerFilter}{content}))
      {
        $xTrgFltr_s = $key_s->{rba_Gtm_DioFastOff_6_TriggerFilter}{content};
      }

      # read optional configuration parameter rba_Gtm_DioFastOff_7_TriggerFilter only in 'follower' mode
      # caution: a delay of '0' is used to indicate 'shunt' mode in MCS code
      if ($xTrgMode_s eq "Follower")
      {
        if (exists($key_s->{rba_Gtm_DioFastOff_7_FmDelay}{content}))
        {
          $xFmDelay_s = $key_s->{rba_Gtm_DioFastOff_7_FmDelay}{content};
          $xFmDelay_s = int((($xFmDelay_s * 5) + 1) / 2);                     # convert to 400 ns TBU0 timebase
          # dispatch error message if the delay is zero in follower mode
          if ($xFmDelay_s == 0)
          {
            conf_process::Exit("----------------------------------------------------\n" .
                               " Error in GTM - DioFastOff configuration \n" .
                               " Wrong delay configuration in 'follower' mode. \n" .
                               " Output ID:                     $xShortName_s \n" .
                               " current 'Follower mode delay': $xFmDelay_s \n" .
                               "---------------------------------------------------- \n\n");
          }
        }
      }

      # push to global hash
      $xResult_h{Pb}{$xPbVar_s}{DioFastOff}{$xShortName_s}{OutPort} = $xOutPort_s;
      $xResult_h{Pb}{$xPbVar_s}{DioFastOff}{$xShortName_s}{OutInv}  = $xOutInv_s;
      $xResult_h{Pb}{$xPbVar_s}{DioFastOff}{$xShortName_s}{OutInit} = $xOutInit_s;
      $xResult_h{Pb}{$xPbVar_s}{DioFastOff}{$xShortName_s}{TrgPort} = $xTrgPort_s;
      $xResult_h{Pb}{$xPbVar_s}{DioFastOff}{$xShortName_s}{TrgMode} = $xTrgMode_s;
      $xResult_h{Pb}{$xPbVar_s}{DioFastOff}{$xShortName_s}{TrgFltr} = $xTrgFltr_s;
      $xResult_h{Pb}{$xPbVar_s}{DioFastOff}{$xShortName_s}{FmDelay} = $xFmDelay_s;
      # fill DioFastOff Pb look-up table
      $$xDioFastOffLut_ph{$xShortName_s}{$xPbVar_s} = "ok";
    }
  }
  return %xResult_h;
}

sub Service_Communicate
{
  my $ptrInp_ph      = $_[0];          # pointer to %xConfig_h
  my $xPinIntrLut_ph = $_[1];          # pointer to %xPinIntrLut_h
  my $xSyncPwmLut_ph = $_[2];          # pointer to %xSyncPwmLut_h
  my @xConfig_a   = ();

  # loop through all Pb variants
  foreach my $PbVar_s (keys %{$ptrInp_ph->{Pb}})
  {
    my @xBrcCntnr_a    = ();
    my @xTimCntnr_a    = ();
    my @xAtomCntnr_a   = ();
    my @xMcsChCntnr_a  = ();
    my @xMcsFctCntnr_a = ();
    ##############################
    #           PinIntr          #
    ##############################
    {
      # inner loop through all configured PinInts in current Pb variant
      foreach my $xPinIntr_s (keys %{$ptrInp_ph->{Pb}{$PbVar_s}{PinIntr}})
      {
        my %xTimCntnr_h = ();
        my $regCtrl_s   = 0x0;
        # get reference for comfortable access
        my $PinIntrRef_s = $ptrInp_ph->{Pb}{$PbVar_s}{PinIntr}{$xPinIntr_s};
        # skip channel processing in case of errors
        next if ($PinIntrRef_s->{Status} ne "clean");
        # get values
        $regCtrl_s = 0x00002005 if ($PinIntrRef_s->{Trg} eq "rising");
        $regCtrl_s = 0x00000005 if ($PinIntrRef_s->{Trg} eq "falling");
        $regCtrl_s = 0x00004005 if ($PinIntrRef_s->{Trg} eq "both");
        # fill TIM container
        $xTimCntnr_h{rba_Gtm_Tim__KEY}{content}      = $xPinIntr_s;
        $xTimCntnr_h{rba_Gtm_Tim_2_Module}{content}  = $PinIntrRef_s->{Module};
        $xTimCntnr_h{rba_Gtm_Tim_3_Channel}{content} = $PinIntrRef_s->{Channel};
        $xTimCntnr_h{rba_Gtm_Tim_4_Ctrl}{content}    = $regCtrl_s;
        $xTimCntnr_h{rba_Gtm_Tim_5_InpConn}{content} = $PinIntrRef_s->{Input};
        $xTimCntnr_h{rba_Gtm_Tim_9_Irq}{content}     = $PinIntrRef_s->{Isr};
        # push TIM request container into rba_Gtm_Tim array
        push (@xTimCntnr_a, {%xTimCntnr_h});
      }
    }
    ##############################
    #           SyncPwm          #
    ##############################
    {
      # inner loop through all configured SyncPwm groups in current Pb variant
      foreach my $xSyncPwm_s (keys %{$ptrInp_ph->{Pb}{$PbVar_s}{SyncPwm}})
      {
        my %xTimCntnr_h  = ();
        my %xBrcCntnr_h  = ();
        my @xBrcOut_a    = ();
        # get reference for comfortable access
        my $SyncPwmRef_s = $ptrInp_ph->{Pb}{$PbVar_s}{SyncPwm}{$xSyncPwm_s};
        # first configure TIM
        $xTimCntnr_h{rba_Gtm_Tim__KEY}{content}      = $xSyncPwm_s;
        $xTimCntnr_h{rba_Gtm_Tim_2_Module}{content}  = $SyncPwmRef_s->{Tim};
        $xTimCntnr_h{rba_Gtm_Tim_3_Channel}{content} = $SyncPwmRef_s->{TimCh};
        $xTimCntnr_h{rba_Gtm_Tim_4_Ctrl}{content}    = 0x0C04;
        $xTimCntnr_h{rba_Gtm_Tim_5_InpConn}{content} = $SyncPwmRef_s->{InpConn};
        $xTimCntnr_h{rba_Gtm_Tim_7_FltRe}{content}   = 80;                        # 2us filter time
        $xTimCntnr_h{rba_Gtm_Tim_8_FltFe}{content}   = 80;                        # 2us filter time
        $xTimCntnr_h{rba_Gtm_Tim_9_Irq}{content}     = "${xSyncPwm_s}_Irq";
        push (@xTimCntnr_a, {%xTimCntnr_h});
        # configure ATOM outputs and their attached MCS channels
        foreach my $xSig_s (keys %{$SyncPwmRef_s->{Out}})
        {
          my %xAtomCntnr_h = ();
          my %xMcsChCntnr_h = ();
          my @xOutput_a = ();
          my $xregCtrl_s = 0x2002;                 # CLK2 (for SOMP), SOMP
          my $numSpanInit = ($SyncPwmRef_s->{Out}{$xSig_s}{Span} << 24) | ($SyncPwmRef_s->{Out}{$xSig_s}{Span} - 1);
          # adjust SL bit according to configured polarity
          $xregCtrl_s = 0x2802 if ($SyncPwmRef_s->{Out}{$xSig_s}{Polarity} eq "high");
          # ATOM container
          $xAtomCntnr_h{rba_Gtm_Tom__KEY}{content}       = $xSig_s;
          $xAtomCntnr_h{rba_Gtm_Tom_2_Module}{content}   = $SyncPwmRef_s->{Out}{$xSig_s}{Atom};
          $xAtomCntnr_h{rba_Gtm_Tom_3_Channel}{content}  = $SyncPwmRef_s->{Out}{$xSig_s}{AtomCh};
          $xAtomCntnr_h{rba_Gtm_Tom_4a_Ctrl}{content}    = $xregCtrl_s;
          $xAtomCntnr_h{rba_Gtm_Tom_4b_Cn0}{content}     = 0x0;
          $xAtomCntnr_h{rba_Gtm_Tom_4c_Cm0}{content}     = 0xFFFF;
          $xAtomCntnr_h{rba_Gtm_Tom_4d_Sr0}{content}     = 0xFFFF;
          $xAtomCntnr_h{rba_Gtm_Tom_4e_Cm1}{content}     = 0x0;
          $xAtomCntnr_h{rba_Gtm_Tom_4f_Sr1}{content}     = 0x0;
          # loop through all configured output connections
          foreach my $xKey_s (@{$SyncPwmRef_s->{Out}{$xSig_s}{Output}})
          {
            my $xConn_s    = $xKey_s->{Conn};
            my $xFileRef_s = $xKey_s->{FileRef};
            # add to local array
            push (@xOutput_a, {content => $xConn_s, FileRef => $xFileRef_s});
          }
          @{$xAtomCntnr_h{rba_Gtm_Tom_5_OutpConn}}       = @xOutput_a;
          # push ATOM request container into rba_Gtm_Atom array
          push (@xAtomCntnr_a, {%xAtomCntnr_h});
          # configure MCS channels, one for each output group
          $xMcsChCntnr_h{rba_Gtm_Mcs_ChanReq__KEY}{content}   = $xSig_s;
#          $xMcsChCntnr_h{rba_Gtm_Mcs_1_Module}{content}      = <done by project integrator>;
#          $xMcsChCntnr_h{rba_Gtm_Mcs_2_Channel}{content}     = <done by project integrator>;
          $xMcsChCntnr_h{rba_Gtm_Mcs_3_Function}{content}     = 'SyncPwmMcs';
          @{$xMcsChCntnr_h{rba_Gtm_Mcs_4_VarDef}[0]}{content} = 'tiDlyTicks = 25';
          @{$xMcsChCntnr_h{rba_Gtm_Mcs_4_VarDef}[1]}{content} = 'tiPlsTicks = 1500';
          @{$xMcsChCntnr_h{rba_Gtm_Mcs_4_VarDef}[2]}{content} = "adrAruAtomWrite = ARU_ATOM_WRITE_".$xSig_s;
          @{$xMcsChCntnr_h{rba_Gtm_Mcs_4_VarDef}[3]}{content} = "adrAruAtomRead = ARU_ATOM_READ_".$xSig_s;
          @{$xMcsChCntnr_h{rba_Gtm_Mcs_4_VarDef}[4]}{content} = "adrAruTim = ARU_TIM_READ_".$xSyncPwm_s;
          @{$xMcsChCntnr_h{rba_Gtm_Mcs_4_VarDef}[5]}{content} = "numSpan = ".$numSpanInit;
          push (@xMcsChCntnr_a, {%xMcsChCntnr_h});
          # one BRC output for each SyncPwm output group
          push (@xBrcOut_a, {content => $xSig_s});

        }
        # configure BRC channel
        $xBrcCntnr_h{rba_Gtm_Brc__KEY}{content}   = "${xSyncPwm_s}Brc";
        $xBrcCntnr_h{rba_Gtm_Brc_1_Src}{content}  = "TIM_$xSyncPwm_s";
        $xBrcCntnr_h{rba_Gtm_Brc_2_Mode}{content} = "MTM";
        @{$xBrcCntnr_h{rba_Gtm_Brc_3_OutId}} = @xBrcOut_a;
        push (@xBrcCntnr_a, {%xBrcCntnr_h});
      }
      # ad a function declaration if at least one SyncPwm is configured
      if (scalar keys %{$ptrInp_ph->{Pb}{$PbVar_s}{SyncPwm}} > 0)
      {
        my %xMcsFctCntnr_h = ();
        $xMcsFctCntnr_h{rba_Gtm_Mcs_FuncDecl__KEY}        = 'SyncPwmMcs';
        $xMcsFctCntnr_h{rba_Gtm_Mcs_1_Inst}               = 'yes';
        $xMcsFctCntnr_h{rba_Gtm_Mcs_2_BasePtr}            = 'r5';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[0]}{content} = 'tiDlyTicks';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[1]}{content} = 'tiPlsTicks';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[2]}{content} = 'stChTim';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[3]}{content} = 'adrAruAtomWrite';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[4]}{content} = 'adrAruAtomRead';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[5]}{content} = 'adrAruTim';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[6]}{content} = 'cntInv';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[7]}{content} = 'numSpan';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[8]}{content} = 'tiLtcyTicks';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[9]}{content} = 'stAcb';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[10]}{content} = 'swtMode';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[11]}{content} = 'cntZero';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[12]}{content} = 'cntPls';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[13]}{content} = 'cntTo1';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[14]}{content} = 'cntTo2';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[15]}{content} = 'cntLoop';
        $xMcsFctCntnr_h{rba_Gtm_Mcs_9_SrcPath}            = 'rba_Gtm_SyncPwm.mcs';
        push (@xMcsFctCntnr_a, {%xMcsFctCntnr_h});
      }
    }

    ##############################
    #         DioFastOff         #
    ##############################
    {
      # inner loop through all configured DioFastOff groups in current Pb variant
      foreach my $xDioFastOff_s (keys %{$ptrInp_ph->{Pb}{$PbVar_s}{DioFastOff}})
      {
        my %xTimCntnr_h  = ();
        # get reference for comfortable access
        my $DioFastOffRef_s = $ptrInp_ph->{Pb}{$PbVar_s}{DioFastOff}{$xDioFastOff_s};
        # configure TIM
        {
          my $xTrgFltr_s = $DioFastOffRef_s->{TrgFltr};
          my $xTimCtrl_s = 0x514025;          # TIM_EN      = 1
                                              # TIM_MODE    = 010b (input event mode)
                                              # ARU_EN      = 1
                                              # ISL         = 1    (both edges are active)
                                              # FLT_EN      = 1
                                              # FLT_CNT_FRQ = 00b  (80MHz clocking)
                                              # FLT_MODE_RE = 1    (individual de-glitch mode)
                                              # FLT_CTR_RE  = 0    (up/down counter mode)
                                              # FLT_MODE_FE = 1    (individual de-glitch mode)
                                              # FLT_CTR_RE  = 0    (up/down counter mode)
                                              # CLK_SEL     = 000b (CLK0 = 80MHz)
          # the minimum filter time in 2 us (worst case ARU round trip time) due to GTM-IP-172
          $xTrgFltr_s = 2 if ($xTrgFltr_s <= 2);
          # convert filter time [us] into CLK0 ticks [25ns]
          $xTrgFltr_s *= 40;
          # first configure TIM
          $xTimCntnr_h{rba_Gtm_Tim__KEY}{content}      = "Feedback_".$xDioFastOff_s;
#         $xTimCntnr_h{rba_Gtm_Tim_2_Module}{content}  = <done by project integrator>;
#         $xTimCntnr_h{rba_Gtm_Tim_3_Channel}{content} = <done by project integrator>;
          $xTimCntnr_h{rba_Gtm_Tim_4_Ctrl}{content}    = $xTimCtrl_s;
          $xTimCntnr_h{rba_Gtm_Tim_7_FltRe}{content}   = $xTrgFltr_s;
          $xTimCntnr_h{rba_Gtm_Tim_8_FltFe}{content}   = 80;                  # always 2 us filter time, no delay required
          $xTimCntnr_h{rba_Gtm_Tim_5_InpConn}{content} = $DioFastOffRef_s->{TrgPort};
          push (@xTimCntnr_a, {%xTimCntnr_h});
        }
        # configure ATOM
        {
          my %xAtomCntnr_h = ();
          my $xOutPort_s      = $DioFastOffRef_s->{OutPort};
          my $xregCtrl_s = 0x0008;                 # ARU_EN = 1, MODE = 00b (SOMI)
          # adjust SL bit according to configured polarity
          $xregCtrl_s = 0x0808 if ($DioFastOffRef_s->{OutInv} == 1);
          # ATOM container
          $xAtomCntnr_h{rba_Gtm_Tom__KEY}{content}       = "Output_".$xDioFastOff_s;
#         $xAtomCntnr_h{rba_Gtm_Tom_2_Module}{content}   = <done by project integrator>;
#         $xAtomCntnr_h{rba_Gtm_Tom_3_Channel}{content}  = <done by project integrator>;
          $xAtomCntnr_h{rba_Gtm_Tom_4a_Ctrl}{content}    = $xregCtrl_s;
          $xAtomCntnr_h{rba_Gtm_Tom_4b_Cn0}{content}     = 0x0;
          $xAtomCntnr_h{rba_Gtm_Tom_4c_Cm0}{content}     = 0x0;
          $xAtomCntnr_h{rba_Gtm_Tom_4d_Sr0}{content}     = 0x0;
          $xAtomCntnr_h{rba_Gtm_Tom_4e_Cm1}{content}     = 0x0;
          $xAtomCntnr_h{rba_Gtm_Tom_4f_Sr1}{content}     = 0x0;
          @{$xAtomCntnr_h{rba_Gtm_Tom_5_OutpConn}}       = {content => $xOutPort_s, FileRef => 'rba_Gtm_Service.pm'};
          # push ATOM request container into rba_Gtm_Atom array
          push (@xAtomCntnr_a, {%xAtomCntnr_h});
        }
        # configure MCS channel
        {
          my %xMcsChCntnr_h = ();
          my $stOutSoll_s   = 0;                                          # initial out level in non-inversion mode
          # make adjustments depending on configuration
          $stOutSoll_s = 1 if ($DioFastOffRef_s->{OutInit} eq 'Active');  # consider inversion for out init value
          $xMcsChCntnr_h{rba_Gtm_Mcs_ChanReq__KEY}{content}   = "DioFastOff_".$xDioFastOff_s;
#         $xMcsChCntnr_h{rba_Gtm_Mcs_1_Module}{content}       = <done by project integrator>;
#         $xMcsChCntnr_h{rba_Gtm_Mcs_2_Channel}{content}      = <done by project integrator>;
          $xMcsChCntnr_h{rba_Gtm_Mcs_3_Function}{content}     = 'DioFastOff';
          @{$xMcsChCntnr_h{rba_Gtm_Mcs_4_VarDef}[0]}{content} = "adrReadTim   = ARU_TIM_READ_Feedback_".$xDioFastOff_s;
          @{$xMcsChCntnr_h{rba_Gtm_Mcs_4_VarDef}[1]}{content} = "adrWriteAtom = ARU_ATOM_WRITE_Output_".$xDioFastOff_s;
          @{$xMcsChCntnr_h{rba_Gtm_Mcs_4_VarDef}[2]}{content} = "tiDlyTicks = ".$DioFastOffRef_s->{FmDelay};
          @{$xMcsChCntnr_h{rba_Gtm_Mcs_4_VarDef}[3]}{content} = "stOutSoll = $stOutSoll_s";
          push (@xMcsChCntnr_a, {%xMcsChCntnr_h});
        }
      }
      # ad a function declaration if at least one DioFastOff is configured
      if (scalar keys %{$ptrInp_ph->{Pb}{$PbVar_s}{DioFastOff}} > 0)
      {
        my %xMcsFctCntnr_h = ();
        $xMcsFctCntnr_h{rba_Gtm_Mcs_FuncDecl__KEY}        = 'DioFastOff';
        $xMcsFctCntnr_h{rba_Gtm_Mcs_1_Inst}               = 'yes';
        $xMcsFctCntnr_h{rba_Gtm_Mcs_2_BasePtr}            = 'r5';
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[0]}{content} = 'adrReadTim';        # ARU read address of TIM
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[1]}{content} = 'stFastOff';         # feed-back info
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[2]}{content} = 'adrWriteAtom';      # ARU write address of ATOM
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[3]}{content} = 'stOutSoll';         # desired output level in normal mode
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[4]}{content} = 'tiDlyTicks';        # delay in 'follower-mode'
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[5]}{content} = 'stTim';             # TIM input lewvel
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[6]}{content} = 'swtTimInit';         # initial TIM event?
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[7]}{content} = 'cntMain';          # supervising counters
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[8]}{content} = 'cntScanTim';       # supervising counters
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[9]}{content} = 'tiTimGpr0';        # supervising timestasmp
        @{$xMcsFctCntnr_h{rba_Gtm_Mcs_3_Var}[10]}{content} = 'tiFastOff';        # supervising timestasmp
#        $xMcsFctCntnr_h{rba_Gtm_Mcs_7_Macros}              = 'rba_Gtm_DioFastOff_Mcs.h';
        $xMcsFctCntnr_h{rba_Gtm_Mcs_9_SrcPath}             = 'rba_Gtm_DioFastOff.mcs';
        push (@xMcsFctCntnr_a, {%xMcsFctCntnr_h});
      }
    }
    # merge all configurations (PinIntr, SyncPwm & DioFastOff) of a single Pb variant
    my %xPbCntnr_h = ();
    $xPbCntnr_h{rba_Gtm_Config__KEY}{content} = $PbVar_s;
    # check if a BRC configuration is present in this Pb variant
    if (scalar @xBrcCntnr_a != 0)
    {
      # add all BRC containers to rba_Gtm_Brc array
      @{$xPbCntnr_h{rba_Gtm_Brc}} = @xBrcCntnr_a;
    }
    # check if a TIM configuration is present in this Pb variant
    if (scalar @xTimCntnr_a != 0)
    {
      # add all TIM containers to rba_Gtm_Tim array
      @{$xPbCntnr_h{rba_Gtm_Tim}} = @xTimCntnr_a;
    }
    # check if a ATOM configuration is present in this Pb variant
    if (scalar @xAtomCntnr_a != 0)
    {
      # add all ATOM containers to rba_Gtm_Atom array
      @{$xPbCntnr_h{rba_Gtm_Tom}} = @xAtomCntnr_a;
    }
    # check if a MCS channel configuration is present in this Pb variant
    if (scalar @xMcsChCntnr_a != 0)
    {
      # add all MCS channel requests to rba_Gtm_Mcs array
      @{$xPbCntnr_h{rba_Gtm_Mcs}{rba_Gtm_Mcs_ChanReq}}  = @xMcsChCntnr_a;
      @{$xPbCntnr_h{rba_Gtm_Mcs}{rba_Gtm_Mcs_FuncDecl}} = @xMcsFctCntnr_a;
      $xPbCntnr_h{rba_Gtm_Mcs}{rba_Gtm_Mcs__KEY}{content} = 'rba_Gtm_Mcs';
#print Dumper(\%xPbCntnr_h);
    }
    push (@xConfig_a, \%xPbCntnr_h);
  } # end through over Pb variants

  # dispatch push to rba_Gtm if something was configured
  if (scalar @xConfig_a != 0)
  {
    my %xGtm_h;
    @{$xGtm_h{rba_Gtm_Config}} = @xConfig_a;
    $xGtm_h{rba_Gtm__KEY}{content} = "rba_Gtm";
    conf_process::Push( "rba_Gtm",
                        ["rba_Gtm"],
                        \%xGtm_h,
                        '/RB/RBA/rba_Gtm/EcucModuleDefs'
                      );
  }
}

sub Service_Generate
{
  my $path_csources_s = $_[1][0];
  my $path_headers_s  = $_[1][1];
  my $path_scripts_s  = $_[2];
  my $path_Reports_s  = $_[1][5];
  my %xPinIntrLut_h;
  my %xSyncPwmLut_h;
  my %xDioFastOffLut_h;
  my @xConfig_a   = ();
  my $xSyncPwmExt_s = "";
  # rba_Gtm_SyncPwm_Id_ten
  my $xPinIntrId_s    = "typedef enum\n{\n";
  my $xSyncPwmId_s    = "typedef enum\n{\n";
  my $xDioFastOffId_s = "typedef enum\n{\n";
  # Get the ECUC values for this module
  my $xGtm_ph = conf_process::Pop("rba_Gtm");
  # read configuration data, build up main hash
  my %xConfig_h = rba_Gtm_Service::Service_Read($xGtm_ph,
                                                \%xPinIntrLut_h,
                                                \%xSyncPwmLut_h,
                                                \%xDioFastOffLut_h);

  my $xDioFastOff_PBcfg_H_s = <<EOT;
#ifndef RBA_GTM_PBCFG_DIOFASTOFF_H
#define RBA_GTM_PBCFG_DIOFASTOFF_H

typedef struct
{
    rba_Gtm_TimId_ten  idTim_en;
    rba_Gtm_McsId_ten  idMcs_en;
    rba_Gtm_AtomId_ten idAtom_en;
} rba_Gtm_Prv_DioFastOff_tst;

</RBA_GTM_DIOFASTOFF_ID_TEN/>

#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
extern const rba_Gtm_Prv_DioFastOff_tst rba_Gtm_Prv_DioFastOff_acst[];
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"

#endif
EOT

  my $xDioFastOff_PBcfg_C_s = <<EOT;
#include "rba_Gtm.h"

#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
</RBA_GTM_DIOFASTOFF_ACST/>
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"

EOT

  # rba_Gtm_SyncPwm_OutId_ten
  my $xSyncPwmOutId_H_s = "// OutId used to access output look-up table\n" .
                            "typedef enum\n{\n";

  my $xPinIntr_PBcfg_H_s = <<EOT;
#ifndef RBA_GTM_PBCFG_PININTR_H
#define RBA_GTM_PBCFG_PININTR_H

/* PinIntr group structure */
typedef struct
{
    void (*adrIsr_pfct)(void);                    // pointer to configured call-back function
    rba_Gtm_TimId_ten         idxTim_en;          // TIM channel
} rba_Gtm_PinIntr_tst;

</RBA_GTM_PININT_ID_TEN/>

#define RBA_GTM_START_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"
</RBA_GTM_PININTR_ISR_EXT/>
#define RBA_GTM_STOP_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
extern void (* const rba_Gtm_PinIntr_acpfct[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_PININTR_E])(void);
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
#define RBA_GTM_START_SEC_CONST_ENUM
#include "rba_Gtm_MemMap.h"
extern rba_Gtm_TimId_ten const rba_Gtm_PinIntr_Lut_acen[RBA_GTM_NUM_PININTR_E];
#define RBA_GTM_STOP_SEC_CONST_ENUM
#include "rba_Gtm_MemMap.h"

#endif

EOT

  my $xPinIntr_PBcfg_C_s = <<EOT;
#include "rba_Gtm.h"
</RBA_GTM_PININTR_HEADER/>

#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
void (* const rba_Gtm_PinIntr_acpfct[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_PININTR_E])(void) =
{
</RBA_GTM_PININTR_ACEN/>
};
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CONST_ENUM
#include "rba_Gtm_MemMap.h"
rba_Gtm_TimId_ten const rba_Gtm_PinIntr_Lut_acen[RBA_GTM_NUM_PININTR_E] =
{
</RBA_GTM_PININTR_LUT_ACEN/>
};
#define RBA_GTM_STOP_SEC_CONST_ENUM
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"
</RBA_GTM_PININTR_ISR/>
#define RBA_GTM_STOP_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"

EOT

  my $xSyncPwm_Prv_H_s .= <<EOT;
#ifndef RBA_GTM_CFG_PRV_SYNCPWM_H
#define RBA_GTM_CFG_PRV_SYNCPWM_H

// TIM CTR register contents depending on filter configuration
// TIM_EN   = 0
// TIM_MODE = 010b (TIEM)
// ARU_EN   = 0
// TBU0_SEL = 0
// GPR0_SEL = 00b (TBU_TS0)
// GPR0_SEL = 01b (TBU_TS1)
// DSL      = 0   (falling edge)
#define RBA_GTM_SYNCPWM_PRV_NOTIMFLT_U32  0x000004A5
// additionally with enabled filter configuration
// FLT_EN      = 1
// FLT_CNT_FRQ = 00b (CMU_CLK0 is filter clock (25 ns))
// FLT_MODE_RE = 1   (rising edge input filter)
// FLT_MODE_FE = 1   (falling edge input filter)
// FLT_CTR_FE  = 0   (up/down counter)
#define RBA_GTM_SYNCPWM_PRV_TIMFLT_U32    0x005104A5

// TIM trigger edge
#define RBA_GTM_SYNCPWM_FALLING_INPUT_TRIG 0
#define RBA_GTM_SYNCPWM_RISING_INPUT_TRIG  1

/* ATOM output (runtime) structure,
   one instance of this structure for each (ATOM) output */
typedef struct
{
    rba_Gtm_SyncPwm_OutId_ten const idOut_cen;           // SyncPwm Out ID
    rba_Gtm_SyncPwm_Mode_ten*       swtModeCurr_pen;     // current mode of group (points to input structure)
    uint32                          tiDlyUs_u32;         // programmed delay [us]
    uint32                          tiPlsUs_u32;         // programmed pulse length [us]
    uint32                          tiPerUs_u32;         // programmed period length for async mode [us]
    rba_Gtm_SyncPwm_Mode_ten        stModeOut_en;        // current mode of this output
    rba_Gtm_SyncPwm_ChNotif_ten     stNotif_en;          // notification status
    Std_ReturnType                  stInit;              // initialisation status
} rba_Gtm_SyncPwm_Out_tst;

/* TIM input (runtime) structure
   one instance of this structure for each configured SyncPwm */
typedef struct
{
    rba_Gtm_SyncPwm_Mode_ten swtModeCurr_en;     // current group mode, SYNC or ASYNC
    uint32                   tiSyncIntUs_u32;    // event time in SYNCINT mode
    boolean                  swtIrq_b;           // TIM IRQ enabled?
} rba_Gtm_SyncPwm_In_tst;

/* SyncPwm group structure */
typedef struct
{
    uint32                          regTimCtrl_u32;     // TIM register content
    rba_Gtm_SyncPwm_In_tst*         dataTim_pst;        // pointer to group / input runtime structure
    rba_Gtm_SyncPwm_Out_tst* const* dataAtom_pacpst;    // pointer into array of attached Atoms
    void (*adrIsr_pfct)(void);                          // pointer to configured call-back function
    rba_Gtm_TimId_ten               idxTim_en;          // TIM channel
    boolean                         swtIrqInAsync_b;    // generate an interrupt in ASYNC mode?
    uint8                           stDsl_u8;           // synchronise on which edge?
    uint8                           numOuts_u8;         // number of attached Atoms
} rba_Gtm_SyncPwm_tst;

/* SyncPwm output look-up structure */
typedef struct
{
    rba_Gtm_SyncPwm_Out_tst* dataOut_pst;         // pointer to output runtime structure
    void (*adrIsr_pfct)(void);                    // pointer to configured output call-back function
    rba_Gtm_SyncPwm_Id_ten   idSyncPwm_en;        // SyncPwm group ID
    rba_Gtm_AtomId_ten       idAtom_en;           // output ATOM ID
    rba_Gtm_McsId_ten        idMcsChan_en;        // output MCS ID
    rba_Gtm_BrcOutId_ten     idBrcOut_en;         // BRC output channel symbolic name
    uint8                    stSl_u8;             // output polarity
    uint8                    numSpan_u8;          // tells how many input cycles an output cycle spans
} rba_Gtm_SyncPwm_Lut_tst;

#if (RBA_GTM_NUM_SYNCPWMS > 0)

#define RBA_GTM_START_SEC_VAR_INIT_32
#include "rba_Gtm_MemMap.h"
extern rba_Gtm_SyncPwm_Out_tst rba_Gtm_SyncPwm_Out_ast[RBA_GTM_NUM_SYNCPWMOUT_E];
</RBA_GTM_SYNCPWMOUT_ST/>
#define RBA_GTM_STOP_SEC_VAR_INIT_32
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"
</RBA_GTM_SYNCPWM_ISREXTERNALS/>
#define RBA_GTM_STOP_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
extern rba_Gtm_SyncPwm_tst     const rba_Gtm_SyncPwm_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_SYNCPWMS_E];
extern rba_Gtm_SyncPwm_Lut_tst const rba_Gtm_SyncPwm_Lut_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_SYNCPWMOUT_E];
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_VAR_CLEARED_32
#include "rba_Gtm_MemMap.h"
extern rba_Gtm_SyncPwmMcs_tst*       rba_Gtm_SyncPwm_McsStruct_apst[RBA_GTM_NUM_SYNCPWMOUT_E];
#define RBA_GTM_STOP_SEC_VAR_CLEARED_32
#include "rba_Gtm_MemMap.h"

// (RBA_GTM_NUM_SYNCPWMS > 0)
#endif

// RBA_GTM_CFG_PRV_SYNCPWM_H
#endif

EOT

  my $xSyncPwm_PBcfg_H_s .= <<EOT;
#ifndef RBA_GTM_PBCFG_SYNCPWM_H
#define RBA_GTM_PBCFG_SYNCPWM_H

typedef enum
{
    RBA_GTM_SYNCPWM_MODE_DSBL_E,
    RBA_GTM_SYNCPWM_MODE_ASYNC_E,
    RBA_GTM_SYNCPWM_MODE_SYNC_E,
    RBA_GTM_SYNCPWM_MODE_SYNCINT_E
} rba_Gtm_SyncPwm_Mode_ten;

// enums for function rba_Gtm_SyncPwm_EnblChNotif()
// do not change order of these enums as their values
// represent bitfield values of the IRQ_EN.IRQ_NOTIFY register
typedef enum
{
    rba_Gtm_SyncPwm_ChNotif_None_e = 0x0,
    rba_Gtm_SyncPwm_ChNotif_Prd_e  = 0x1,
    rba_Gtm_SyncPwm_ChNotif_Pls_e  = 0x2,
    rba_Gtm_SyncPwm_ChNotif_Both_e = 0x3
} rba_Gtm_SyncPwm_ChNotif_ten;

</RBA_GTM_SYNCPWM_ID_TEN/>

</RBA_GTM_SYNCPWM_OUTID_TEN/>

// RBA_GTM_PBCFG_SYNCPWM_H
#endif

EOT

  my $xSyncPwm_PBcfg_C_s .= <<EOT;
#include "rba_Gtm.h"
#include "rba_Gtm_Cfg_Prv.h"
#include "rba_Gtm_Cfg_Prv_SyncPwm.h"
// additional headers
</RBA_GTM_SYNCPWM_HEADER/>

#if (RBA_GTM_NUM_SYNCPWMS > 0)
/* list (array) of ATOM output channels attached to one TIM input */
#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
</RBA_GTM_SYNCPWM_OUT_ACPST/>
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_VAR_INIT_32
#include "rba_Gtm_MemMap.h"
/* runtime structure for each SyncPwm/TIM input */
</RBA_GTM_SYNCPWM_IN_ST/>

/* runtime structure for each ATOM output channel */
rba_Gtm_SyncPwm_Out_tst rba_Gtm_SyncPwm_Out_ast[RBA_GTM_NUM_SYNCPWMOUT_E] =
{
</RBA_GTM_SYNCPWM_OUT_ST/>
};
#define RBA_GTM_STOP_SEC_VAR_INIT_32
#include "rba_Gtm_MemMap.h"

/* main SyncPwm configuration structure / constant table */
#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
rba_Gtm_SyncPwm_tst const rba_Gtm_SyncPwm_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_SYNCPWMS_E] =
{
</RBA_GTM_SYNCPWM_ACST/>
};

/* look-up table to connect output ID to SyncPwm ID, ATOM & MCS channel name */
rba_Gtm_SyncPwm_Lut_tst const rba_Gtm_SyncPwm_Lut_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_SYNCPWMOUT_E] =
{
</RBA_GTM_SYNCPWM_LUT_ACST/>
};
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"

/* pointers to MCS runtime variables of each configured output signal */
#define RBA_GTM_START_SEC_VAR_CLEARED_32
#include "rba_Gtm_MemMap.h"
rba_Gtm_SyncPwmMcs_tst* rba_Gtm_SyncPwm_McsStruct_apst[RBA_GTM_NUM_SYNCPWMOUT_E];
#define RBA_GTM_STOP_SEC_VAR_CLEARED_32
#include "rba_Gtm_MemMap.h"

// (RBA_GTM_NUM_SYNCPWMS > 0)
#endif

#define RBA_GTM_START_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"
</RBA_GTM_SYNCPWM_ISR/>

</RBA_GTM_SYNCPWMOUT_ISR/>
#define RBA_GTM_STOP_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"

EOT

  my $xDioFastOffId_acst_s = "";                   # standard look-up table

  my $xSyncPwm_Out_apst_s = "";
  my $xSyncPwm_In_st_s    = "";                    # one structure for each configured group
  my $xSyncPwm_Out_st_s   = "";                    # one structure for each configured output
  my $xSyncPwm_acst_s     = "";
  my $xSyncPwm_Lut_acst_s = "";
  my $xSyncPwmIsrExt_s    = "// extern declarations for SyncPwm in & out ISR wrappers\n";
  my $xSyncPwmIsrCont_s   = "";                    # input ISR
  my $xSyncPwmOutIsr_s    = "";                    # output ISR
  my $xSyncPwmHeader_s    = "";

  my $xPinIntr_Lut_acen_s = "";
  my $xPinIntr_acen_s     = "";
  my $xPinIntrIsrExt_s    = "// extern declarations for PinIntr ISR routines and wrappers\n";
  my $xPinIntrIsrCont_s   = "";
  my $xPinIntrHeader_s    = "";

  # require Lib
  require "$path_scripts_s/rba_Gtm_Lib.pm";

  ##############################
  #           PinIntr          #
  ##############################
  {
    my $xPinIntrDef_s = "";

    foreach my $xPinIntr_s (sort {$a cmp $b} keys %xPinIntrLut_h)
    {
      # add to enum list
      $xPinIntrId_s  .= "    rba_Gtm_PinIntr_$xPinIntr_s,\n";
      $xPinIntrDef_s .= "#define RBA_GTM_PININTR_".uc($xPinIntr_s)." 42\n";
      # create ISR externals
      $xPinIntrIsrExt_s .= "extern void rba_Gtm_${xPinIntr_s}_ISR(void);\n";
      # create ISR containers
      $xPinIntrIsrCont_s .= "// ISR container for PinIntr $xPinIntr_s\n" .
                            "void rba_Gtm_${xPinIntr_s}_ISR(void)\n" .
                            "{\n" .
                            "    uint8 idxModule_qu8, idxChan_qu8;\n" .
                            "    Std_ReturnType stRet;\n" .
                            "    // get TIM indices for GTM access\n" .
                            "    stRet = rba_Gtm_GetTimIdx(rba_Gtm_Tim_$xPinIntr_s, &idxModule_qu8, &idxChan_qu8);\n" .
                            "    if ( stRet != E_NOT_OK )\n" .
                            "    {\n" .
                            "        // acknowledge IRQ, clear all bits (NEWVAL or TODET bit is set in IRQ_EN)\n" .
                            "        GTM.TIM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY = 0x3F;\n" .
                            "        // trigger call-back function, consider NULL_PTR\n" .
                            "        if (rba_Gtm_PinIntr_acpfct[rba_Gtm_idxPbVar][rba_Gtm_PinIntr_$xPinIntr_s] != NULL_PTR)\n" .
                            "        {\n" .
                            "            (void)(*rba_Gtm_PinIntr_acpfct[rba_Gtm_idxPbVar][rba_Gtm_PinIntr_$xPinIntr_s])();\n" .
                            "        }\n" .
                            "    }\n" .
                            "}\n";
      # fill look-up table
      $xPinIntr_Lut_acen_s .= "    rba_Gtm_Tim_$xPinIntr_s,    // rba_Gtm_PinIntr_$xPinIntr_s\n";
    }
    # finish rba_Gtm_PinIntr_Id_ten
    $xPinIntrId_s .= "    RBA_GTM_NUM_PININTR_E\n";
    $xPinIntrId_s .= "} rba_Gtm_PinIntr_Id_ten;\n\n";
    $xPinIntrId_s .= $xPinIntrDef_s;
  }


  ##############################
  #           SyncPwm          #
  ##############################
  # generate data outside post build loop, based on %xSyncPwmLut_h{In} and %xSyncPwmLut_h{Out}
  {
    my $xSyncPwmDef_s = "";
    my $xSyncPwmOutDef_s = "";
    foreach my $xSyncPwm_s (sort {$a cmp $b} keys %{$xSyncPwmLut_h{In}})
    {
      my $numMaxOut_s = $xSyncPwmLut_h{In}{$xSyncPwm_s}{numOutGroupMax};
      # add enum value of configured group
      $xSyncPwmId_s      .= "    rba_Gtm_SyncPwm_$xSyncPwm_s,\n";
      $xSyncPwmDef_s     .= "#define RBA_GTM_SYNCPWM_".uc($xSyncPwm_s)."_CONF\n";
      $xSyncPwmExt_s     .= "extern rba_Gtm_SyncPwm_In_tst rba_Gtm_SyncPwm_${xSyncPwm_s}_st;\n";
      $xSyncPwm_In_st_s  .= "rba_Gtm_SyncPwm_In_tst rba_Gtm_SyncPwm_${xSyncPwm_s}_st =\n{\n" .
                            "    RBA_GTM_SYNCPWM_MODE_DSBL_E,\n" .
                            "    10000,\n" .
                            "    FALSE\n};\n";
      # create $xSyncPwm_Out_apst_s
      $xSyncPwmExt_s       .= "extern rba_Gtm_SyncPwm_Out_tst* const rba_Gtm_SyncPwm_${xSyncPwm_s}_acpst[RBA_GTM_NUM_PB_VRNT_E][$numMaxOut_s];\n";
      $xSyncPwm_Out_apst_s .= "rba_Gtm_SyncPwm_Out_tst* const rba_Gtm_SyncPwm_${xSyncPwm_s}_acpst[RBA_GTM_NUM_PB_VRNT_E][$numMaxOut_s] =\n{\n";
      # now loop through all Pb variants to create apropriate array(s)
      foreach my $xPbVar_s (sort {$a cmp $b} keys %{$xConfig_h{Pb}})
      {
        my $cntLoop_s = 0;
        $xSyncPwm_Out_apst_s .= "    {\n";
        # now loop through all configured outputs of this group (in each Pb variant)
        foreach my $xSyncPwmOut_s (sort {$a cmp $b} keys %{$xConfig_h{Pb}{$xPbVar_s}{SyncPwm}{$xSyncPwm_s}{Out}})
        {
          $xSyncPwm_Out_apst_s .= " "x8 . "&rba_Gtm_SyncPwm_Out_ast[rba_Gtm_SyncPwmOut_$xSyncPwmOut_s],\n";
          $cntLoop_s++;
        }
        # check if table is already full
        while ($cntLoop_s < $numMaxOut_s)
        {
          $xSyncPwm_Out_apst_s .= " "x8 . "NULL_PTR,\n";
          $cntLoop_s++;
        }
        $xSyncPwm_Out_apst_s .= "    },\n";
      }
      $xSyncPwm_Out_apst_s .= "};\n";
      # create ISR wrapper externals
      $xSyncPwmIsrExt_s .= "extern void rba_Gtm_${xSyncPwm_s}_ISR(void);\n";
      # create ISR containers
      $xSyncPwmIsrCont_s .= "// ISR container for SyncPwm $xSyncPwm_s\n" .
                            "void rba_Gtm_${xSyncPwm_s}_ISR(void)\n" .
                            "{\n" .
                            "    uint8 idxModule_qu8, idxChan_qu8;\n" .
                            "    Std_ReturnType stRet;\n" .
                            "    // get TIM indices for GTM access\n" .
                            "    stRet = rba_Gtm_GetTimIdx(rba_Gtm_Tim_$xSyncPwm_s, &idxModule_qu8, &idxChan_qu8);\n" .
                            "    if ( stRet != E_NOT_OK )\n" .
                            "    {\n" .
                            "        // acknowledge IRQ, clear all bits (NEWVAL or TODET bit is set in IRQ_EN)\n" .
                            "        GTM.TIM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY = 0x3F;\n" .
                            "        // trigger call-back function, consider NULL_PTR\n" .
                            "        if (rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][rba_Gtm_SyncPwm_$xSyncPwm_s].adrIsr_pfct != NULL_PTR)\n" .
                            "        {\n" .
                            "            (void)(*rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][rba_Gtm_SyncPwm_$xSyncPwm_s].adrIsr_pfct)();\n" .
                            "        }\n" .
                            "    }\n" .
                            "}\n";
    }
    # finish rba_Gtm_SyncPwm_Id_ten
    $xSyncPwmId_s .= "    RBA_GTM_NUM_SYNCPWMS_E\n";
    $xSyncPwmId_s .= "} rba_Gtm_SyncPwm_Id_ten;\n\n";
    $xSyncPwmId_s .= $xSyncPwmDef_s;
    $xSyncPwmId_s .= "#define RBA_GTM_NUM_SYNCPWMS " . scalar keys (%{$xSyncPwmLut_h{In}}) . "\n\n";

    # generate output runtime structures
    foreach my $xOutId_s (sort {$a cmp $b} keys %{$xSyncPwmLut_h{Out}})
    {
      my $xSyncPwm_s = $xSyncPwmLut_h{Out}{$xOutId_s}{Group};
      # add enum value for output
      $xSyncPwmOutId_H_s .= "    rba_Gtm_SyncPwmOut_$xOutId_s,\n";
      $xSyncPwmOutDef_s  .= "#define RBA_GTM_SYNCPWMOUT_".uc($xOutId_s)."_CONF\n";
      # add extern declaration for output runtime structure
      $xSyncPwmExt_s .= "extern rba_Gtm_SyncPwm_Out_tst rba_Gtm_SyncPwmOut_${xOutId_s}_st;\n";
      $xSyncPwm_Out_st_s .= "// output $xOutId_s belonging to group $xSyncPwm_s\n";
#      $xSyncPwm_Out_st_s .= "rba_Gtm_SyncPwm_Out_tst rba_Gtm_SyncPwmOut_${xOutId_s}_st =\n{\n" .
      $xSyncPwm_Out_st_s .= "    {\n" .
                            "        rba_Gtm_SyncPwmOut_$xOutId_s,                      // SyncPwm Out ID\n" .
                            "        &rba_Gtm_SyncPwm_${xSyncPwm_s}_st.swtModeCurr_en,         // current mode of group (points to input structure)\n" .
                            "        0,                                            // programmed delay for ASYNC mode [us]\n" .
                            "        0,                                            // programmed pulse length [us]\n" .
                            "        0,                                            // programmed period length for ASYNC mode [us]\n" .
#                            "        0,                                            // SL bit setting (output polarity), copied during init from ATOM\n" .
                            "        RBA_GTM_SYNCPWM_MODE_DSBL_E,                  // current mode of this output\n" .
                            "        rba_Gtm_SyncPwm_ChNotif_None_e,               // active notification(s)\n" .
                            "        0xF,                                          // initialisation status, set to zero on success\n" .
                            "    },\n";
      # check if an output call-back is configured in at least one Pb variant of this output
      if ($xSyncPwmLut_h{Out}{$xOutId_s}{IsrRqed} eq "TRUE")
      {
        # create ISR wrapper externals
        $xSyncPwmIsrExt_s .= "extern void rba_Gtm_${xSyncPwm_s}_${xOutId_s}_ISR(void);\n";
        # create ISR containers
        $xSyncPwmOutIsr_s .= "// output ISR container for SyncPwm $xSyncPwm_s, output $xOutId_s\n" .
                             "void rba_Gtm_${xSyncPwm_s}_${xOutId_s}_ISR(void)\n" .
                             "{\n" .
                             "    uint8 idxModule_qu8, idxChan_qu8;\n" .
                             "    Std_ReturnType stRet;\n" .
                             "    rba_Gtm_SyncPwm_Out_tst* dataOut_pst;\n" .
                             "    // get ATOM indices for GTM access\n" .
                             "    stRet = rba_Gtm_GetAtomIdx(rba_Gtm_Atom_$xOutId_s, &idxModule_qu8, &idxChan_qu8);\n" .
                             "    if ( stRet != E_NOT_OK )\n" .
                             "    {\n" .
                             "        // get and check pointer to output runtime structure\n" .
                             "        dataOut_pst = rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][rba_Gtm_SyncPwmOut_$xOutId_s].dataOut_pst;\n" .
                             "        if (dataOut_pst != NULL_PTR)\n" .
                             "        {\n" .
                             "            // support ISR sharing: check if IRQ_NOTIFY is set (depending on selected trigger edge)\n" .
                             "            if ( (GTM.ATOM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY & (uint32)dataOut_pst->stNotif_en) != (uint32)rba_Gtm_SyncPwm_ChNotif_None_e )\n" .
                             "            {\n" .
                             "                // acknowledge IRQ (NEWVAL bit is set in IRQ_EN)\n" .
                             "                GTM.ATOM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY = 0x3;\n" .
                             "                // trigger call-back function, consider NULL_PTR\n" .
                             "                if (rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][rba_Gtm_SyncPwmOut_$xOutId_s].adrIsr_pfct != NULL_PTR)\n" .
                             "                {\n" .
                             "                    (void)(*rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][rba_Gtm_SyncPwmOut_$xOutId_s].adrIsr_pfct)();\n" .
                             "                }\n" .
                             "            }\n" .
                             "        }\n" .
                             "    }\n" .
                             "}\n";
      }
    }
    # finish rba_Gtm_SyncPwm_OutId_ten
    $xSyncPwmOutId_H_s .= "    RBA_GTM_NUM_SYNCPWMOUT_E\n";
    $xSyncPwmOutId_H_s .= "} rba_Gtm_SyncPwm_OutId_ten;\n\n";
    $xSyncPwmOutId_H_s .= $xSyncPwmOutDef_s;

  }

  ##############################
  #        DioFastOff          #
  ##############################
  {
    my $xDioFastOffDef_s = "";
    my @data_a;

    foreach my $xDioFastOff_s (sort {$a cmp $b} keys %xDioFastOffLut_h)
    {
      # add to enum list
      $xDioFastOffId_s  .= "    rba_Gtm_DioFastOff_$xDioFastOff_s,\n";
      $xDioFastOffDef_s .= "#define RBA_GTM_DIOFASTOFF_".uc($xDioFastOff_s)."_CONF\n";
      # fill look-up table
 #     $xPinIntr_Lut_acen_s .= "    rba_Gtm_Tim_$xPinIntr_s,    // rba_Gtm_PinIntr_$xPinIntr_s\n";
      push @data_a, ["rba_Gtm_Tim_Feedback_$xDioFastOff_s", "rba_Gtm_Mcs_DioFastOff_$xDioFastOff_s", "rba_Gtm_Atom_Output_$xDioFastOff_s"];
    }
    # finish rba_Gtm_PinIntr_Id_ten
    $xDioFastOffId_s .= "    RBA_GTM_NUM_DIOFASTOFF_E\n";
    $xDioFastOffId_s .= "} rba_Gtm_DioFastOff_Id_ten;\n\n";
    $xDioFastOffId_s .= $xDioFastOffDef_s;

    $xDioFastOffId_acst_s = conf_process::GetCTable(scalar @data_a,
                                                     "const rba_Gtm_Prv_DioFastOff_tst rba_Gtm_Prv_DioFastOff_acst",
                                                     ["TIM", "MSC", "ATOM"],
                                                     \@data_a);

  }


  # major loop through all Pb variants in %xConfig_h
  foreach my $xPbVar_s (sort {$a cmp $b} keys %{$xConfig_h{Pb}})
  {
    ##############################
    #           PinIntr          #
    ##############################
    # create look-up table
    $xPinIntr_acen_s     .= "    // $xPbVar_s\n    {\n";
    foreach my $xPinIntr_s (sort {$a cmp $b} keys %xPinIntrLut_h)
    {
      my $xIsr_s = $xConfig_h{Pb}{$xPbVar_s}{PinIntr}{$xPinIntr_s}{Isr};
      if (exists $xPinIntrLut_h{$xPinIntr_s}{$xPbVar_s})
      {
        $xPinIntr_acen_s  .= "        &$xIsr_s,\n";
        # add an include file if configured
        my $locHeader_s = $xConfig_h{Pb}{$xPbVar_s}{PinIntr}{$xPinIntr_s}{Header};
        #  check if there is a header configured
        if ( $locHeader_s ne "none" )
        {
          # add if not already present in $xSyncPwmHeader_s
          $xPinIntrHeader_s .= "#include \"" . $locHeader_s . "\"\n" if ($xPinIntrHeader_s !~ m/$locHeader_s/);
        }
        else
        {
          # create call-back external instead (check if it is not already present)
          $xPinIntrIsrExt_s .= "extern void $xIsr_s(void);\n" if ($xPinIntrIsrExt_s !~ m/extern\svoid\s$xIsr_s\(void\)/);
        }
      }
      else
      {
        $xPinIntr_acen_s     .= "        NULL_PTR,\n";
      }
    }
    $xPinIntr_acen_s     .= "    },\n";

    ##############################
    #           SyncPwm          #
    ##############################
    {
      my $cntGroups_s = 0;
      $xSyncPwm_acst_s     .= "    // $xPbVar_s\n";
      $xSyncPwm_acst_s     .= "    {\n";
      $xSyncPwm_Lut_acst_s .= "    // $xPbVar_s\n";
      $xSyncPwm_Lut_acst_s .= "    {\n";
      # inner loop through all configured groups in $xSyncPwmLut_h{In}
      foreach my $xSyncPwm_s (sort {$a cmp $b} keys %{$xSyncPwmLut_h{In}})
      {
        # check if this group is configured in current Pb variant
        if (exists($xSyncPwmLut_h{In}{$xSyncPwm_s}{Timer}{$xPbVar_s}))
        {
          my $numOut_s = scalar keys %{$xConfig_h{Pb}{$xPbVar_s}{SyncPwm}{$xSyncPwm_s}{Out}};
#          my $numOut_s = $xSyncPwmLut_h{In}{$xSyncPwm_s}{numOut};
          my $xIsr_s   = $xConfig_h{Pb}{$xPbVar_s}{SyncPwm}{$xSyncPwm_s}{Isr};
          my $stDsl_s  = $xConfig_h{Pb}{$xPbVar_s}{SyncPwm}{$xSyncPwm_s}{SyncEdge};
          $xIsr_s = "&$xIsr_s" if ($xIsr_s ne "NULL_PTR");
          $stDsl_s = "RBA_GTM_SYNCPWM_FALLING_INPUT_TRIG" if ($stDsl_s eq "falling");
          $stDsl_s = "RBA_GTM_SYNCPWM_RISING_INPUT_TRIG"  if ($stDsl_s eq "rising");
          # build c-table entry
          $xSyncPwm_acst_s .= " "x8 . "{\n";
          # check if TIM filter is configured
          if ($xConfig_h{Pb}{$xPbVar_s}{SyncPwm}{$xSyncPwm_s}{InpFltr} != 0)
          {
            $xSyncPwm_acst_s .= sprintf("%-12s%-60s// %s\n", " ",
                                                             "RBA_GTM_SYNCPWM_PRV_TIMFLT_U32,",
                                                             "TIM CTRL register content");
          }
          else
          {
            $xSyncPwm_acst_s .= sprintf("%-12s%-60s// %s\n", " ",
                                                             "RBA_GTM_SYNCPWM_PRV_NOTIMFLT_U32,",
                                                             "TIM CTRL register content");
          }
          # continue with other entries
          $xSyncPwm_acst_s .= sprintf("%-12s%-60s// %s\n", " ",
                                                           "&rba_Gtm_SyncPwm_${xSyncPwm_s}_st,",
                                                           "pointer to group / input runtime structure")
                            . sprintf("%-12s%-60s// %s\n", " ",
                                                           "&rba_Gtm_SyncPwm_${xSyncPwm_s}_acpst[${xPbVar_s}_E][0],",
                                                           "pointer to array of attached Atoms")
                            . sprintf("%-12s%-60s// %s\n", " ",
                                                           "$xIsr_s,",
                                                           "input notification function")
                            . sprintf("%-12s%-60s// %s\n", " ",
                                                           "rba_Gtm_Tim_${xSyncPwm_s},",
                                                           "TIM channel ID")
                            . sprintf("%-12s%-60s// %s\n", " ",
                                                           "FALSE,",
                                                           "interrupt in ASYNC mode")
                            . sprintf("%-12s%-60s// %s\n", " ",
                                                           "$stDsl_s,",
                                                           "TIM trigger edge")
                            . sprintf("%-12s%-60s// %s\n", " ",
                                                           "$numOut_s,",
                                                           "number of output channels");
          $xSyncPwm_acst_s .= " "x8 . "},\n";
          # add an include file if required and configured
          if ($xIsr_s !~ m/NULL_PTR/)
          {
            my $locHeader_s = $xConfig_h{Pb}{$xPbVar_s}{SyncPwm}{$xSyncPwm_s}{Header};
            #  check if there is a header configured
            if ( $locHeader_s ne "none" )
            {
              # add if not already present in $xSyncPwmHeader_s
              $xSyncPwmHeader_s .= "#include \"" . $locHeader_s . "\"\n" if ($xSyncPwmHeader_s !~ m/$locHeader_s/);
            }
            else
            {
              # create call-back external if required (i.e. if no header is given)
              $xSyncPwmIsrExt_s .= "extern void $xIsr_s(void);\n";
            }
          }
        }
        else
        {
          $xSyncPwm_acst_s .= " "x8 . "{ 0x0, NULL_PTR, NULL_PTR, NULL_PTR, RBA_GTM_NUM_TIMIDS_E, FALSE, 0, 0 },\n";
        }
      }
      # create rba_Gtm_SyncPwm_Lut_acst
      # loop through all configured outputs in $xSyncPwmLut_h{Out}
      foreach my $xOutId_s (sort {$a cmp $b} keys %{$xSyncPwmLut_h{Out}})
      {
        # check if this output is configured in current Pb variant
        if (exists($xSyncPwmLut_h{Out}{$xOutId_s}{Timer}{$xPbVar_s}))
        {
          # get group ID
          my $idGroup_s = $xSyncPwmLut_h{Out}{$xOutId_s}{Group};
          # get call-back notification name
          my $xIsr_s = $xSyncPwmLut_h{Out}{$xOutId_s}{Isr}{$xPbVar_s};
          #add '&' if notification is configured
          $xIsr_s = "&$xIsr_s" if ($xIsr_s ne "NULL_PTR");
          # get output polarity
          my $stSl_s = 0;
          $stSl_s = 1 if ($xConfig_h{Pb}{$xPbVar_s}{SyncPwm}{$idGroup_s}{Out}{$xOutId_s}{Polarity} eq "high");
          # read output span
          my $numSpan_s = $xConfig_h{Pb}{$xPbVar_s}{SyncPwm}{$idGroup_s}{Out}{$xOutId_s}{Span};
          # generate structure / array entry
          $xSyncPwm_Lut_acst_s .= " "x8 .  "// output: $xOutId_s (part of group: $idGroup_s)\n".
                                  " "x8 .  "{\n".
                                  " "x12 . "&rba_Gtm_SyncPwm_Out_ast[rba_Gtm_SyncPwmOut_$xOutId_s],     // pointer to output runtime structure\n" .
                                  " "x12 . "$xIsr_s,                                 // pointer to output call-back\n".
                                  " "x12 . "rba_Gtm_SyncPwm_$idGroup_s,                  // SyncPwm group ID\n".
                                  " "x12 . "rba_Gtm_Atom_$xOutId_s,                // output ATOM ID\n" .
                                  " "x12 . "rba_Gtm_Mcs_$xOutId_s,                // output MCS ID\n" .
                                  " "x12 . "rba_Gtm_BrcOut_$xOutId_s,               // BRC output channel symbolic name\n" .
                                  " "x12 . "$stSl_s,                                // output polarity (this is the active level)\n" .
                                  " "x12 . "$numSpan_s                                 // output signal span\n" .
                                  " "x8 .  "},\n";
          # add an include file if a notificationis configured
          if ($xIsr_s ne "NULL_PTR")
          {
            # get header and create #include if not already existing
            my $locHeader_s    = $xConfig_h{Pb}{$xPbVar_s}{SyncPwm}{$idGroup_s}{Out}{$xOutId_s}{CallBackHeader};
            $xSyncPwmHeader_s .= "#include \"" . $locHeader_s . "\"\n" if ($xSyncPwmHeader_s !~ m/$locHeader_s/);
          }
        }
        else
        {
          $xSyncPwm_Lut_acst_s .= " "x8 . "{ NULL_PTR, NULL_PTR, RBA_GTM_NUM_SYNCPWMS_E, RBA_GTM_NUM_ATOMIDS_E, RBA_GTM_NUM_MCSIDS_E, RBA_GTM_NUM_BRCOUTIDS_E, 0, 1 },\n";
        }
      }
      $xSyncPwm_acst_s     .= "    },\n";
      $xSyncPwm_Lut_acst_s .= "    },\n";
    }
  }

  # substitute placeholders in template
  $xPinIntr_PBcfg_H_s =~ s/<\/RBA_GTM_PININT_ID_TEN\/>/$xPinIntrId_s/;
  $xPinIntr_PBcfg_H_s =~ s/<\/RBA_GTM_PININTR_ISR_EXT\/>/$xPinIntrIsrExt_s/;
  $xPinIntr_PBcfg_C_s =~ s/<\/RBA_GTM_PININTR_HEADER\/>/$xPinIntrHeader_s/;
  $xPinIntr_PBcfg_C_s =~ s/<\/RBA_GTM_PININTR_ACEN\/>/$xPinIntr_acen_s/;
  $xPinIntr_PBcfg_C_s =~ s/<\/RBA_GTM_PININTR_LUT_ACEN\/>/$xPinIntr_Lut_acen_s/;
  $xPinIntr_PBcfg_C_s =~ s/<\/RBA_GTM_PININTR_ISR\/>/$xPinIntrIsrCont_s/;
  $xSyncPwm_PBcfg_H_s =~ s/<\/RBA_GTM_SYNCPWM_ID_TEN\/>/$xSyncPwmId_s/;
  $xSyncPwm_PBcfg_H_s =~ s/<\/RBA_GTM_SYNCPWM_OUTID_TEN\/>/$xSyncPwmOutId_H_s/;
  $xSyncPwm_Prv_H_s   =~ s/<\/RBA_GTM_SYNCPWMOUT_ST\/>/$xSyncPwmExt_s/;
  $xSyncPwm_Prv_H_s   =~ s/<\/RBA_GTM_SYNCPWM_ISREXTERNALS\/>/$xSyncPwmIsrExt_s/;
  $xSyncPwm_PBcfg_C_s =~ s/<\/RBA_GTM_SYNCPWM_HEADER\/>/$xSyncPwmHeader_s/;
  $xSyncPwm_PBcfg_C_s =~ s/<\/RBA_GTM_SYNCPWM_OUT_ACPST\/>/$xSyncPwm_Out_apst_s/;
  $xSyncPwm_PBcfg_C_s =~ s/<\/RBA_GTM_SYNCPWM_IN_ST\/>/$xSyncPwm_In_st_s/;
  $xSyncPwm_PBcfg_C_s =~ s/<\/RBA_GTM_SYNCPWM_OUT_ST\/>/$xSyncPwm_Out_st_s/;
  $xSyncPwm_PBcfg_C_s =~ s/<\/RBA_GTM_SYNCPWM_ACST\/>/$xSyncPwm_acst_s/;
  $xSyncPwm_PBcfg_C_s =~ s/<\/RBA_GTM_SYNCPWM_LUT_ACST\/>/$xSyncPwm_Lut_acst_s/;
  $xSyncPwm_PBcfg_C_s =~ s/<\/RBA_GTM_SYNCPWM_ISR\/>/$xSyncPwmIsrCont_s/;
  $xSyncPwm_PBcfg_C_s =~ s/<\/RBA_GTM_SYNCPWMOUT_ISR\/>/$xSyncPwmOutIsr_s/;

  $xDioFastOff_PBcfg_H_s =~ s/<\/RBA_GTM_DIOFASTOFF_ID_TEN\/>/$xDioFastOffId_s/;

  $xDioFastOff_PBcfg_C_s =~ s/<\/RBA_GTM_DIOFASTOFF_ACST\/>/$xDioFastOffId_acst_s/;

  # generate SyncPwm c and h files
  conf_process::GenerateFile($path_csources_s."rba_Gtm_PBcfg_PinIntr.h",   $xPinIntr_PBcfg_H_s);
  conf_process::GenerateFile($path_csources_s."rba_Gtm_PBcfg_PinIntr.c",   $xPinIntr_PBcfg_C_s);
  conf_process::GenerateFile($path_csources_s."rba_Gtm_PBcfg_SyncPwm.h",   $xSyncPwm_PBcfg_H_s);
  conf_process::GenerateFile($path_csources_s."rba_Gtm_Cfg_Prv_SyncPwm.h", $xSyncPwm_Prv_H_s);
  conf_process::GenerateFile($path_csources_s."rba_Gtm_PBcfg_SyncPwm.c",   $xSyncPwm_PBcfg_C_s);
  conf_process::GenerateFile($path_csources_s."rba_Gtm_PBcfg_DioFastOff.h",   $xDioFastOff_PBcfg_H_s);
  conf_process::GenerateFile($path_csources_s."rba_Gtm_PBcfg_DioFastOff.c",   $xDioFastOff_PBcfg_C_s);

}


####################################################################################################
# Anonymous function
####################################################################################################
{
  1;
}
