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

package rba_IoExtFscSps_Stage;

use conf_process;
use strict;
use warnings;
use Data::Dumper;
use rba_IoExtFscSps_SigParameter;
use rba_IoExtFscSps_SigDio;
use rba_IoExtFscSps_SigPwm;
use rba_IoExtFscSps_SigResource;
use rba_IoExtFscSps_Diag;
use Storable qw(dclone);
use rba_IoExtFscSps_Library qw(exitError getObj);

########################################################################################################################
#
# Constructor
#
# Initialise a active Signal
# bring the signal parts together
#
# \param   [0]  Self object
#          [ResPtr]     resource part of a signal
#          [ParPtr]     resource part of a signal
#          [DioPtr]     resource part of a signal
#          [PwmPtr]     resource part of a signal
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

    unless(exists($PARA_h{ResPtr})) { exitError("rba_IoExtFscSps_Stage::new Configuration 'ResPtr' must be given");    }
    unless(exists($PARA_h{ParPtr})) { exitError("rba_IoExtFscSps_Stage::new Configuration 'ParPtr' must be given");    }
    unless(exists($PARA_h{DioPtr})) { exitError("rba_IoExtFscSps_Stage::new Configuration 'DioPtr' must be given");    }
    unless(exists($PARA_h{PwmPtr})) { exitError("rba_IoExtFscSps_Stage::new Configuration 'PwmPtr' must be given");    }
    unless(exists($PARA_h{DiaPtr})) { exitError("rba_IoExtFscSps_Stage::new Configuration 'DiaPtr' must be given");    }

    #-------------------------------------------------------------------------------------------
    # combine all the configured data of the active stage
    $self_ph->{resObj} = $PARA_h{ResPtr};
    $self_ph->{parObj} = $PARA_h{ParPtr};
    if ( defined ($PARA_h{DioPtr}) )
    {
        $self_ph->{sigObj} = $PARA_h{DioPtr};
    }
    if ( defined $PARA_h{PwmPtr} )
    {
        $self_ph->{sigObj} = $PARA_h{PwmPtr};
    }

    #-------------------------------------------------------------------------------------------
    # add the configured diagnosis preset to the stage
    $self_ph->{diaObj} = getObj ( $PARA_h{DiaPtr} , "Name" , $self_ph->getDiag() , "rba_IoExtFscSps_Stage::addDiag get Diag Object" );

    if($self_ph->getIdleBiasPredriver eq 'disable')
    {
        exitError("Idle bias source must be enabled for predriver " . $self_ph->getStage());
    }

    # Check that length of testpulse and auto diagnosis disable window are equal
    # Attention: Test pulse length is in us but disable windows is in ns
    # check is only sensefull if testpulse value available - otherwise no testpulse will be done on this stage
    if(   ($self_ph->getDiagTestPulseDurActive ne "DUMMY" )
       && ($self_ph->getDiagTestPulseDurActive * 1000 != $self_ph->getAdDsblWin)
      )
    {
        exitError("rba_IoExtFscSps_Stage::new Inconstistent timing values for the test pulse                               \n".
                  "Testpulse timing and autodiagnosis timing must be configured similar                                    \n".
                  "-----------------------------------------------------------------------------------------------------   \n".
                  " Signame    : ".$self_ph->getSigName." --> Test pulse timing ".$self_ph->getDiagTestPulseDurActive." ms \n".
                  " Sigtype    : ".$self_ph->getType."                                                                     \n".
                  " SigCtrl    : ".$self_ph->getControl."                                                                  \n".
                  " Stage      : ".$self_ph->getStage."                                                                    \n".
                  " getDiaName : ".$self_ph->getDiaName." --> auto diag timing ".$self_ph->getAdDsblWin."ns                \n"
                  );
    }

    #-------------------------------------------------------------------------------------------
    # verify that all signals with PRIOHIGH have a configured start-pin
    # up to now only relevant for PWM signal but nevertheless checked in generic context
    if($self_ph->getPrio =~ m/PRIOHIGH/i )
    {
        if($self_ph->getPin !~ m/Start/i)
        {
            exitError( "rba_IoExtFscSps_Stage::new high prio signal need start-pin                                          \n".
                       "--------------------------------------------------------------------------------------------------- \n".
                       " Signal  : ".$self_ph->getSigName."                                                                 \n".
                       " SigType : ".$self_ph->getType."                                                                    \n".
                       " SigCtrl : ".$self_ph->getControl."                                                                 \n".
                       " Stage   : ".$self_ph->getStage."                                                                   \n".
                       " State   : ".$self_ph->getPin." <- missing start pin, configuration of rba_IoExtFscSps_HwConfSignalState needed \n".
                       " Priority: ".$self_ph->getPrio."                                                                    \n".
                       "--------------------------------------------------------------------------------------------------- \n".
                       " HINT: this is done on FscSig level by config rba_IoSigFsc_HwConfSignalState of this signal         \n"
                     );
        }
    }
    #-------------------------------------------------------------------------------------------
    # verify that PWM can only be driven by PWM and DIO by DIO/BIT
    # verify that a DIO/PWM driven stage hold a input pin config
    if($self_ph->getType =~ m/DIO/)
    {
        if($self_ph->getCtrlType eq "BIT" )
        {
            # force PIN to DUMMY - because sometimes is configured anyway
            $self_ph->setPin("DUMMY")
        }
        elsif($self_ph->getCtrlType eq "DIO" )
        {
            if(  $self_ph->getPin eq "DUMMY" )
            {
                exitError( "rba_IoExtFscSps_Stage::new missing config for input pin of DIO controlled DIO signal                \n".
                           "--------------------------------------------------------------------------------------------------- \n".
                           " Signal  : ".$self_ph->getSigName."                                                                 \n".
                           " SigType : ".$self_ph->getType."                                                                    \n".
                           " SigCtrl : ".$self_ph->getControl."                                                                 \n".
                           " Stage   : ".$self_ph->getStage."                                                                   \n".
                           " State   : ".$self_ph->getPin."   <- missing input pin, configuration of rba_IoExtFscSps_HwConfSignalState needed \n".
                           "--------------------------------------------------------------------------------------------------- \n".
                           " HINT: this is typically done on FscSig level by config rba_IoSigFsc_HwConfSignalState              \n".
                           "       of this signal                                                                               \n"
                         );
            }
        }
        else
        {
            exitError("unsupported control for DIO signal (BIT/DIO) :".$self_ph->getCtrlType." (rba_IoExtFscSps_Stage::new) \n");
        }
    }
    #-------------------------------------------------------------------------------------------
    # verify that PWM can only be driven by PWM
    # verify a input pin config
    elsif($self_ph->getType =~ m/PWM/ )
    {
        if($self_ph->getCtrlType =~ m/PWM/ )
        {
            if(  $self_ph->getPin eq "DUMMY" )
            {
                exitError( "rba_IoExtFscSps_Stage::new missing config for input pin of PWM controlled PWM Signal                \n".
                           "--------------------------------------------------------------------------------------------------- \n".
                           " Signal  : ".$self_ph->getSigName."                                                                 \n".
                           " SigType : ".$self_ph->getType."                                                                    \n".
                           " SigCtrl : ".$self_ph->getControl."                                                                 \n".
                           " Stage   : ".$self_ph->getStage."                                                                   \n".
                           " State   : ".$self_ph->getPin."   <- missing input pin, configuration of rba_IoExtFscSps_HwConfSignalState needed \n".
                           "--------------------------------------------------------------------------------------------------- \n".
                           " HINT: this is typically done on FscSig level by config rba_IoSigFsc_HwConfSignalState              \n".
                           "       of this signal                                                                               \n"
                         );
            }
        }
        else
        {
            exitError("rba_IoExtFscSps_Stage::new unsupported control for PWM signal (PWM) : ".$self_ph->getCtrlType." \n");
        }

        # preset the prio to the configured value
        #   if all stages of one device remain PWM_PRIODUMMY then one is forced to PWM_PRIOHIGH later on an all other PRIO_PRIOLOW
        $self_ph->setType( $self_ph->getType."_".$self_ph->getPrio )
    }
    else
    {
        exitError("rba_IoExtFscSps_Stage::new unsupported signaltype (DIO/PWM) :".$self_ph->getType."  \n");
    }

    return($self_ph);
}


########################################################################################################################
#
# getPush_McuDio
#
# \param   [0]  Self object
#
########################################################################################################################
sub getPush_McuDio
{
    my $self_ph    = $_[0];
    my $cfgName_s  = $_[1];
    my $dataMcuDio_ph = undef;

    if (  ( $self_ph->getType    =~ m/DIO/)
        &&( $self_ph->getControl ne "BIT" )
       )
    {
        # The FSC shall be low active
        # This means we need to invert the init values for McuDio
        my $initState_s = 'Idle';
        if($self_ph->getInitState =~ m/idle/i) { $initState_s = 'Active'; }

        $dataMcuDio_ph =
        {
            # mandatory parameter
            rba_IoMcuDio_SignalDio__KEY      =>  { content => $self_ph->getSigName },
            rba_IoMcuDio_Connector           => [{ content => $self_ph->getControl }],
            rba_IoMcuDio_Direction           =>  { content => 'Output'             },
            rba_IoMcuDio_DirectionChangeable =>  { content => 'false'              },
            rba_IoMcuDio_InitState           =>  { content => $initState_s         }
            #optional parameter which are not forwarded
           #rba_IoMcuDio_InitStrategy
           #rba_IoMcuDio_CustSpecName
           #rba_IoMcuDio_DiagTestPulseDurActive
           #rba_IoMcuDio_DiagTestPulseDurIdle
        };
        # optional parameter which are forwarded
        $dataMcuDio_ph->{rba_IoMcuDio_CustSpecName}{content} = $self_ph->getCustSpecName  if ( "DUMMY" ne $self_ph->getCustSpecName );
    }

    return($dataMcuDio_ph);
}
########################################################################################################################
#
# getPush_McuPwm
#
# \param   [0]  Self object
#
########################################################################################################################
sub getPush_McuPwm
{
    my $self_ph    = $_[0];
    my $cfgName_s  = $_[1];
    my $dataMcuPwm_ph = undef;

    if (  ( $self_ph->getType    =~ m/PWM/)
        &&( $self_ph->getControl ne "SPI" )
       )
    {
        $dataMcuPwm_ph =
        {
          # mandatory parameter
            rba_IoMcuPwm_SignalPwm__KEY      =>  { content => $self_ph->getSigName      },
            rba_IoMcuPwm_ChannelClass        =>  { content => "PWM_VARIABLE_PERIOD"     },
            rba_IoMcuPwm_Connector           => [{ content => $self_ph->getControl      }],
            rba_IoMcuPwm_IdleState           =>  { content => $self_ph->getIdleStateINV }, # invertion needed because the stage need 1 to switch off
            rba_IoMcuPwm_InitPeriod          =>  { content => $self_ph->getInitPeriod   },
            rba_IoMcuPwm_InitDutyCycle       =>  { content => $self_ph->getInitDutyCycle},
            rba_IoMcuPwm_Polarity            =>  { content => $self_ph->getPolarityINV  }  # invertion needed because the stage need 0 to switch on
            #optional parameter which are not forwarded
           #rba_IoMcuPwm_ClockBase
           #rba_IoMcuPwm_DiagTestPulseDurActive
           #rba_IoMcuPwm_DiagTestPulseDurIdle
           #rba_IoMcuPwm_InitStrategy
           #rba_IoMcuPwm_MaxPeriod
           #rba_IoMcuPwm_MinPeriod
           #rba_IoMcuPwm_Notification
        };
        # optional parameter which are forwarded
        $dataMcuPwm_ph->{rba_IoMcuPwm_CustSpecName}{content} = $self_ph->getCustSpecName  if ( "DUMMY" ne $self_ph->getCustSpecName );
    }

    return($dataMcuPwm_ph);
}

########################################################################################################################
#
# getPush_Methods
#
# get push data for METHODS - up to now only the test pulse method is her
#
# \param   [0]  self
# \param   [1]  array of signal objects which belong together
#
########################################################################################################################
sub getPush_Methods
{
    my $self_ph  = $_[0];

    my @method_a;
    my $type_s = ucfirst(lc(substr($self_ph->getType,0,3)));
    #--------------------------------------------------------------------
    # collect methods which are always once per stage  WRTSTREQ
    my $rba_IoExtFscSrv_Method_WRTSTREQ_ph;
    #
    $rba_IoExtFscSrv_Method_WRTSTREQ_ph->{rba_IoExtFscSrv_Method__KEY}{content}   = 'FscSps_WrTstReq_'.(lc $self_ph->getDevChSeq).'_'.(lc $self_ph->getStage);
    $rba_IoExtFscSrv_Method_WRTSTREQ_ph->{FileRef}                                = 'rba_IoExtFscSps_Stage.pm';
    $rba_IoExtFscSrv_Method_WRTSTREQ_ph->{Module}                                 = 'rba_IoExtFscSps';
    $rba_IoExtFscSrv_Method_WRTSTREQ_ph->{rba_IoExtFscSrv_MethodDesc}{content}    = 'Set testpulse request for'.$self_ph->getSpsName;
    $rba_IoExtFscSrv_Method_WRTSTREQ_ph->{rba_IoExtFscSrv_MethodDir}{content}     = 'write';
    $rba_IoExtFscSrv_Method_WRTSTREQ_ph->{rba_IoExtFscSrv_MethodNbr}{content}     = 1;
    $rba_IoExtFscSrv_Method_WRTSTREQ_ph->{rba_IoExtFscSrv_MethodBufName}{content} = 'rba_IoExtFscSps_'.$type_s.'_ast[rba_IoExtFscSpsConf_rba_IoExtFscSps_Signal'.$type_s.'_'.$self_ph->getSigName.'].stTstReq_u16';
    $rba_IoExtFscSrv_Method_WRTSTREQ_ph->{rba_IoExtFscSrv_MethodBufFile}{content} = 'rba_IoExtFscSps.h';

    push ( @method_a , $rba_IoExtFscSrv_Method_WRTSTREQ_ph);

    return ( @method_a );
}

########################################################################################################################
#
# getPush_CurrComp
#
# Get push data for Current comparators
#
# \param   [0]  self
#
########################################################################################################################
sub getPush_CurrComp
{
    my $self_ph         = $_[0];
    my $dataCurrComp_ph = undef;

    if(  ('DUMMY' ne $self_ph->getSenseGain())
       &&('DUMMY' ne $self_ph->getSense())
       &&('DUMMY' ne $self_ph->getAOut())
      )
    {
        my ($gain1_s, $gain2_s) = $self_ph->getSenseGain() =~ m/(\d+?)(\d{3})$/;
        $gain2_s =~ s/0*$//; # Remote trailing zeros
        $dataCurrComp_ph =
        {
            rba_IoExtFscSrv_CurrComp__KEY      => { content => 'Dac' . $self_ph->getSenseId()   },
            rba_IoExtFscSrv_CurrCompGain       => { content => "a_".$gain1_s."_".$gain2_s       },
            rba_IoExtFscSrv_CurrCompResistance => { content => $self_ph->getSenseShunt()        }
        };
    }

    return($dataCurrComp_ph);
}

########################################################################################################################
#
# getPush_Flag
#
# Get push data for Flags
#
# \param   [0]  self
#
########################################################################################################################
sub getPush_Flags
{
    my $self_ph         = $_[0];
    my @result_a        = ();

    # check if there is a pin used for stage control
    if( $self_ph->getPin() ne "DUMMY" )
    {
        # PWM_PRIOHIGH use START-pin therefore prepare flags for interrupt mode
        if ( "PWM_PRIOHIGH" eq $self_ph->getType )
        {
            @result_a =
            (
                {
                    # flag bit is used as start flag
                    FileRef                      => 'rba_IoExtFscSps_Stage.pm',
                    Module                       => 'rba_IoExtFscSps',
                    rba_IoExtFscSrv_Flag__KEY    => { content => $self_ph->getSpsName() },
                    rba_IoExtFscSrv_FlagName     => { content => $self_ph->getPin()     },
                    rba_IoExtFscSrv_FlagPolarity => { content => 'no'                   },
                    rba_IoExtFscSrv_FlagType     => { content => 'flagbit'              },
                    rba_IoExtFscSrv_FlagState    => { content => 'active'               },
                    rba_IoExtFscSrv_FlagDesc     => { content => $self_ph->getType.' - flagbit '.$self_ph->getPin}
                },
                {
                    # flag pin is used as startpin
                    FileRef                      => 'rba_IoExtFscSps_Stage.pm',
                    Module                       => 'rba_IoExtFscSps',
                    rba_IoExtFscSrv_Flag__KEY    => { content => $self_ph->getSpsName().'_pin' },
                    rba_IoExtFscSrv_FlagName     => { content => $self_ph->getPin()     },
                    rba_IoExtFscSrv_FlagPolarity => { content => 'no'                   },
                    rba_IoExtFscSrv_FlagType     => { content => 'flagpin'              },
                    rba_IoExtFscSrv_FlagState    => { content => 'active'               },
                    rba_IoExtFscSrv_FlagDesc     => { content => $self_ph->getType.' - flagpin '.$self_ph->getPin}
                }
            );
        }

        # PWM_PRIOLOW and DIO which are not bit controlled use pin therefore prepare input flag
        if (   ( "PWM_PRIOLOW" eq $self_ph->getType )
            ||(( "DIO"      eq $self_ph->getType ) && ("BIT" ne $self_ph->getCtrlType))
           )
        {
            @result_a =
            (
                {
                    # INPUT FLAG detected
                    FileRef                      => 'rba_IoExtFscSps_Stage.pm',
                    Module                       => 'rba_IoExtFscSps',
                    rba_IoExtFscSrv_Flag__KEY    => { content => $self_ph->getSpsName() },
                    rba_IoExtFscSrv_FlagName     => { content => $self_ph->getPin()     },
                    rba_IoExtFscSrv_FlagPolarity => { content => 'no'                   },
                    rba_IoExtFscSrv_FlagType     => { content => 'input'                },
                    rba_IoExtFscSrv_FlagDesc     => { content => $self_ph->getType.' - flaginput '.$self_ph->getPin}
                }
            );
        }
    }

    return(@result_a);
}

########################################################################################################################
#
# getPush_Oa
#
# Get push data for OA Pins / the circuit behind the OAs
#
# \param   [0]  self
#
########################################################################################################################
sub getPush_Oa
{
    my $self_ph   = $_[0];
    my $dataOa_ph = undef; # OA configuration data

    if(  ('DUMMY' ne $self_ph->getSenseGain())
       &&('DUMMY' ne $self_ph->getSense())
       &&('DUMMY' ne $self_ph->getAOut())
      )
    {
        my $oaGain_s = $self_ph->getAOutGain;
        my $first_s  = int($oaGain_s / 1000);
        my $second_s = $oaGain_s % 1000;
        $second_s =~ s/0*$//;
        if($second_s eq "") { $second_s = 0; }
        my $oaGainEnum_s = 'e_' . $first_s . '_' . $second_s;

        if( defined( $self_ph->getIntervalMeas ) )
        {
            # In the beginning the OA is set to high impedance
            # This is important because two sequencers might be sharing one OA
            # In this case the OA multiplexer is switched to the appropriate sequencer before it used
            $dataOa_ph =
            {
                rba_IoExtFscSrv_Oa__KEY  => { content => $self_ph->getAOut()                },
                rba_IoExtFscSrv_OaGain   => { content => $oaGainEnum_s                      },
                rba_IoExtFscSrv_OaSource => { content => 'HighImp'                          },
                rba_IoExtFscSrv_OaPair   =>
                [
                    {
                        rba_IoExtFscSrv_OaPair__KEY  => { content => 'V' . $self_ph->getSenseId()       },
                        rba_IoExtFscSrv_OaPairGain   => { content => $oaGainEnum_s                      },
                        rba_IoExtFscSrv_OaPairSource => { content => 'OA_Cur' . $self_ph->getSenseId()  }
                    }
                ]
            };
        }
        else
        {
            # Add a fixed OA connection
            $dataOa_ph =
            {
                rba_IoExtFscSrv_Oa__KEY  => { content => $self_ph->getAOut()                },
                rba_IoExtFscSrv_OaGain   => { content => $oaGainEnum_s                      },
                rba_IoExtFscSrv_OaSource => { content => 'OA_Cur' . $self_ph->getSenseId()  }
            };
        }
    }

    return($dataOa_ph);
}

########################################################################################################################
#
# getPush_Diag
#
# Get push data predriver diagnosis
#
# \param   [0]  self
#
########################################################################################################################
sub getPush_Diag
{
    my $self_ph     = $_[0];
    my $dataDiag_ph = undef;

    $dataDiag_ph->{rba_IoExtFscSrv_Driver__KEY}{content}                            = uc($self_ph->getStage);
    $dataDiag_ph->{FileRef}                                                         = 'rba_IoExtFscSps_Stage.pm';
    $dataDiag_ph->{Module}                                                          = 'rba_IoExtFscSps';
    $dataDiag_ph->{rba_IoExtFscSrv_DriverDesc}{content}                             = "autodiag for ".$self_ph->getSpsName." [Filter:".$self_ph->getAdFilterLen."][Disable:".$self_ph->getAdDsblWin."]";
    $dataDiag_ph->{rba_IoExtFscSrv_DriverBias}{content}                             = $self_ph->getIdleBiasPredriver;
    $dataDiag_ph->{rba_IoExtFscSrv_DriverDiagDsblWin}{content}                      = $self_ph->getAdDsblWin;
    $dataDiag_ph->{rba_IoExtFscSrv_DriverDiagFilterLength}{content}                 = $self_ph->getAdFilterLen;
    $dataDiag_ph->{rba_IoExtFscSrv_DriverDiagFilterType}{content}                   = $self_ph->getAdFilterTyp;
    $dataDiag_ph->{rba_IoExtFscSrv_DriverDesc}{content}                            .= "[VdsTbl:0010]";
    $dataDiag_ph->{rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOffAT}{content}      = 'false';
    $dataDiag_ph->{rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOffBT}{content}      = 'false';
    $dataDiag_ph->{rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOnAT}{content}       = 'true';
    $dataDiag_ph->{rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOnBT}{content}       = 'false';
    $dataDiag_ph->{rba_IoExtFscSrv_DriverThresholdVds}{content}                     = 'e_'.$self_ph->getIdleThresVds_SCG;

    if($self_ph->getStage() =~ m/hs/i)
    {
        $dataDiag_ph->{rba_IoExtFscSrv_DriverDesc}{content}                        .= "[VsrcTbl:0000]";
        $dataDiag_ph->{rba_IoExtFscSrv_DriverDiagSetAdFdbkVsrcErrtabOffAT}{content} = 'false';
        $dataDiag_ph->{rba_IoExtFscSrv_DriverDiagSetAdFdbkVsrcErrtabOffBT}{content} = 'false';
        $dataDiag_ph->{rba_IoExtFscSrv_DriverDiagSetAdFdbkVsrcErrtabOnAT}{content}  = 'false';
        $dataDiag_ph->{rba_IoExtFscSrv_DriverDiagSetAdFdbkVsrcErrtabOnBT}{content}  = 'false';
        $dataDiag_ph->{rba_IoExtFscSrv_DriverThresholdVsrc}{content}                = 'e_'.$self_ph->getIdleThresVsrc_OL;
        $dataDiag_ph->{rba_IoExtFscSrv_DriverThresholdVds}{content}                 = 'e_'.$self_ph->getIdleThresVds_SCB;
        $dataDiag_ph->{rba_IoExtFscSrv_DriverVdsRef}{content}                       = $self_ph->getVdsRef_Srv;
    }

    return($dataDiag_ph);
}


########################################################################################################################
#
# getPush_Dram push the same dram layout for several stages independent of type
#
# Get push data for DRAM
#
# \param   [0]  self
#
########################################################################################################################
sub getPush_Dram
{
    my $self_ph = $_[0];
    my @dram_a  = ();

    my @vars_a = $self_ph->getDram();
    for(my $a = 0; $a < @vars_a; $a++)
    {
        push(
            @dram_a,
            {
                rba_IoExtFscSrv_DramBlock__KEY => { content => 'FscSps_' . $self_ph->getSpsName() },
                rba_IoExtFscSrv_DramBlockWord  =>
                {
                    rba_IoExtFscSrv_DramBlockWord__KEY      => { content => sprintf('o_%2d', $a)    },
                    rba_IoExtFscSrv_DramBlockWordClass      => { content => $vars_a[$a]->{CLASS}    },
                    rba_IoExtFscSrv_DramBlockWordConvMethod => { content => 'one2one'               },
                    rba_IoExtFscSrv_DramBlockWordIntVal     => { content => $vars_a[$a]->{VALUE}    },
                    rba_IoExtFscSrv_DramBlockWordName       => { content => $vars_a[$a]->{NAME}     },
                    rba_IoExtFscSrv_DramBlockWordPhyVal     => { content => $vars_a[$a]->{VALUE}    },
                    rba_IoExtFscSrv_DramBlockWordDesc       => { content => $vars_a[$a]->{DESC}     }
                }
            }
        );
    }

    if('DUMMY' ne $self_ph->getSense())
    {
        # Needed once for every Vsense
        push(
            @dram_a,
            {
                rba_IoExtFscSrv_DramBlock__KEY => {content => 'FscSps_Curr_' . $self_ph->getSenseId() },
                rba_IoExtFscSrv_DramBlockWord  =>
                [
                    {
                        rba_IoExtFscSrv_DramBlockWord__KEY      => { content => 'o_00'      },
                        rba_IoExtFscSrv_DramBlockWordClass      => { content => 'parameter' },
                        rba_IoExtFscSrv_DramBlockWordConvMethod => { content => 'one2one'   },
                        rba_IoExtFscSrv_DramBlockWordIntVal     => { content => 0           },
                        rba_IoExtFscSrv_DramBlockWordName       => { content => 'Current'   },
                        rba_IoExtFscSrv_DramBlockWordPhyVal     => { content => 0           },
                        rba_IoExtFscSrv_DramBlockWordDesc       => { content => 'Current'   }
                    }
                ]
            }
        );
    }

    return(@dram_a);
}

########################################################################################################################
#
# getDram
#
# Get all DRAM cells of one stage
#
# \param   [0]  self
#
########################################################################################################################
sub getDram
{
    my $self_ph = $_[0];

    my $cntmax_s = $self_ph->getIdleCntrErrValid_OL() << 8;
    if($self_ph->getStage() =~ m/hs/i) { $cntmax_s |= $self_ph->getIdleCntrErrValid_SCB(); }
    if($self_ph->getStage() =~ m/ls/i) { $cntmax_s |= $self_ph->getIdleCntrErrValid_SCG(); }

    # Convert test pulse lengths from us to ns then to ticks
    my $tstplson_s  = rba_IoExtFscSrv_Library::ns2Ticks( $self_ph->getDiagTestPulseDurActive() * 1000 );
    my $tstplsoff_s = rba_IoExtFscSrv_Library::ns2Ticks( $self_ph->getDiagTestPulseDurIdle()   * 1000 );

    my $diagIdleWait_s = 0xFFFF; # reset value for HS indication
    if($self_ph->getStage() =~ m/ls/i)
    {
        # real value for LS ( 0...0xFFFE )
        $diagIdleWait_s = rba_IoExtFscSrv_Library::ns2Ticks( $self_ph->getIdleThresVdsSettle() );
        # avoid usage of HS indication value
        if (0xFFFF <= $diagIdleWait_s)
        {
            $diagIdleWait_s = 0xFFFE;
        }
    }

    # prepare bitmask of own stage in highbyte
    my $mask_s = 0x100 << $self_ph->getIdxRel;

    # prepare bitmask of linked stage in lowbyte
    if ( defined ($self_ph->getLinkObj) )
    {
        $mask_s |= ( 1 << $self_ph->getLinkObj->getIdxRel) ;
    }

    #     1 = diag data
    #   | |             | CHECKPATTERN  |            PAYLOAD            |
    #   +-V-+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
    #   | 1 |   |   |   | 0 | 1 | 0 | 1 |OFF|FIN|OL |SCC|SCH|OL |SCC|SCH|
    #   #---+---+---+---#---+---+---+---#---+---+---+---#---+---+---+---#
    #   |   |<--stage-->|               |   |   |   error   |   tested  |
    #   |   |   index   |               |                               |
    my $diagVal_s = 0x8500 | ($self_ph->getIdxRel() << 12);
    my @vars_a =
    (
        { NAME => 'MSK'         , CLASS => 'constant' , VALUE => $mask_s         , DESC => 'bitmasks higbyte[own stage] lowbyte[linked stage]'},
        { NAME => 'DIAG'        , CLASS => 'parameter', VALUE => $diagVal_s      , DESC => 'diag value'                                       },
        { NAME => 'TYP_IDLEWAIT', CLASS => 'constant' , VALUE => $diagIdleWait_s , DESC => '0xFFFF=HS, other=LS and settling time VDS for LS' },
        { NAME => 'TSTPLSON'    , CLASS => 'constant' , VALUE => $tstplson_s     , DESC => 'timing of test pulse on'                          },
        { NAME => 'TSTPLSOFF'   , CLASS => 'constant' , VALUE => $tstplsoff_s    , DESC => 'timing of test pulse off'                         },
        { NAME => 'TSTPLSREQ'   , CLASS => 'parameter', VALUE => 0               , DESC => 'flag to indicate test pulse request (bit0)'       }
    );

    return(@vars_a);
}


########################################################################################################################
#
# simple get methods
#
# \param   [0]  Self object
#
########################################################################################################################
sub getIdx                    { return( $_[0]->{Idx}                               ); }
sub setIdx                    {         $_[0]->{Idx} = $_[1];                         }

sub getGetVarIdx              { return( $_[0]->{GetVarIdx}                         ); }
sub setGetVarIdx              {         $_[0]->{GetVarIdx} = $_[1];                   }

sub getLinkObj                { return( $_[0]->{LinkObj}                           ); }
sub setLinkObj                {         $_[0]->{LinkObj} = $_[1];                     }

#---HWconf-----------------------------------------------------------------------------
sub getResModule              { return( $_[0]->{resObj}->getModule                 ); }
sub getResFileRef             { return( $_[0]->{resObj}->getFileRef                ); }
sub getSpsName                { return( $_[0]->{resObj}->getSpsName                ); }
sub getAOut                   { return( $_[0]->{resObj}->getAOut                   ); }
sub getStage                  { return( $_[0]->{resObj}->getStage                  ); }
sub getSense                  { return( $_[0]->{resObj}->getSense                  ); }
sub getPin                    { return( $_[0]->{resObj}->getPin                    ); }
sub setPin                    {         $_[0]->{resObj}->setPin($_[1]);               }
sub getDevChSeq               { return( $_[0]->{resObj}->getDevChSeq               ); }
sub getDevCh                  { $_[0]->getDevChSeq  =~ m/(DEV\d+CH\d+)/;
                                return($1);
                              }
sub getDev                    { $_[0]->getDevChSeq  =~ m/DEV(\d+)/;
                                return($1);
                              }
sub getCh                     { $_[0]->getDevChSeq  =~ m/CH(\d+)/;
                                return($1);
                              }
sub getSeq                    { $_[0]->getDevChSeq  =~ m/SEQ(\d+)/;
                                return($1);
                              }
sub getHwModule               { return( $_[0]->{resObj}->getHwModule               ); }
sub getHwFileRef              { return( $_[0]->{resObj}->getHwFileRef              ); }
sub getCurrSrc                { return( $_[0]->{resObj}->getCurrSrc                ); }
sub getLink                   { return( $_[0]->{resObj}->getLink                   ); }
sub setLink                   {         $_[0]->{resObj}->setLink($_[1] )            ; }

sub getSenseId                {
                                $_[0]->getSense() =~ m/VSENSE(\d+)/i;
                                return($1);
                              }
#---SIGNAL-----------------------------------------------------------------------------
sub getParModule              { return( $_[0]->{parObj}->getModule                 ); }
sub getParFileRef             { return( $_[0]->{parObj}->getFileRef                ); }
sub getControl                { return( $_[0]->{parObj}->getControl                ); }
sub getCtrlType               { return( $_[0]->{parObj}->getCtrlType               ); }
sub getDiag                   { return( $_[0]->{parObj}->getDiag                   ); }
sub getPrio                   { return( $_[0]->{parObj}->getPrio                   ); }
sub getSenseGain              { return( $_[0]->{parObj}->getSenseGain              ); }
sub getSenseShunt             { return( $_[0]->{parObj}->getSenseShunt             ); }

sub getParaCnt                { return( $_[0]->{parObj}->getParaCnt                ); }
sub getParaHshPtr             { return( $_[0]->{parObj}->getParaHshPtr             ); }

sub getIntervalDiag           { return( $_[0]->{parObj}->getIntervalDiag           ); }
sub getIntervalMeas           { return( $_[0]->{parObj}->getIntervalMeas           ); }
sub getAOutGain               { return( $_[0]->{parObj}->getAOutGain               ); }
sub getAOutSwitchDelay        { return( $_[0]->{parObj}->getAOutSwitchDelay        ); }
sub getSlewrate               { return( $_[0]->{parObj}->getSlewrate               ); }
#---DIO/PWM------------------------------------{parObj}----------------------------------------
sub getType                   { return( $_[0]->{sigObj}->getType                   ); }
sub setType                   {         $_[0]->{sigObj}->setType($_[1]);              }
sub getSigModule              { return( $_[0]->{sigObj}->getSigModule              ); }
sub getSigFileRef             { return( $_[0]->{sigObj}->getSigFileRef             ); }
sub getSigName                { return( $_[0]->{sigObj}->getSigName                ); }
sub getCustSpecName           { return( $_[0]->{sigObj}->getCustSpecName           ); }
sub getConnector              { return( $_[0]->{sigObj}->getConnector              ); }
sub getDiagTestPulseDurActive { return( $_[0]->{sigObj}->getDiagTestPulseDurActive ); }
sub getDiagTestPulseDurIdle   { return( $_[0]->{sigObj}->getDiagTestPulseDurIdle   ); }
sub getInitStrategy           { return( $_[0]->{sigObj}->getInitStrategy           ); }

sub getIdxRel                 { return( $_[0]->{idxRel}                            ); }
sub setIdxRel                 {         $_[0]->{idxRel} = $_[1];                      }
#---DIO--------------------------------------------------------------------------------
sub getInitState              { return( $_[0]->{sigObj}->getInitState              ); }
sub getDirection              { return( $_[0]->{sigObj}->getDirection              ); }
sub getDirectionChangeable    { return( $_[0]->{sigObj}->getDirectionChangeable    ); }
#---PWM--------------------------------------------------------------------------------
sub getIdleState              { return( $_[0]->{sigObj}->getIdleState              ); }
sub getIdleStateINV           {
                                my $retval_s = "PWM_LOW";
                                if( "PWM_LOW" eq $_[0]->{sigObj}->getIdleState )
                                {
                                    $retval_s = "PWM_HIGH";
                                }
                                return( $retval_s );
                              }
sub getInitDutyCycle          { return( $_[0]->{sigObj}->getInitDutyCycle          ); }
sub getInitPeriod             { return( $_[0]->{sigObj}->getInitPeriod             ); }
sub getNotification           { return( $_[0]->{sigObj}->getNotification           ); }
sub getPolarity               { return( $_[0]->{sigObj}->getPolarity               ); }
sub getPolarityINV            {
                                my $retval_s = "PWM_LOW";
                                if( "PWM_LOW" eq $_[0]->{sigObj}->getPolarity )
                                {
                                    $retval_s = "PWM_HIGH";
                                }
                                return( $retval_s );
                              }

#---DIAG-------------------------------------------------------------------------------
sub getDiaModule              { return( $_[0]->{diaObj}->getModule                 ); }
sub getDiaFileRef             { return( $_[0]->{diaObj}->getFileRef                ); }
sub getDiaName                { return( $_[0]->{diaObj}->getName                   ); }
sub getRefVolt                { return( $_[0]->{diaObj}->getRefVolt                ); }
sub getAdDsblWin              { return( $_[0]->{diaObj}->getAdDsblWin              ); }
sub getAdFilterLen            { return( $_[0]->{diaObj}->getAdFilterLen            ); }
sub getAdFilterTyp            { return( $_[0]->{diaObj}->getAdFilterTyp            ); }
sub getAdThresVds             { return( $_[0]->{diaObj}->getAdThresVds             ); }

sub getIdleBiasCurrSrc        { return( $_[0]->{diaObj}->getIdleBiasCurrSrc        ); }
sub getIdleBiasPredriver      { return( $_[0]->{diaObj}->getIdleBiasPredriver      ); }
sub getIdleCntrErrValid_OL    { return( $_[0]->{diaObj}->getIdleCntrErrValid_OL    ); }
sub getIdleCntrErrValid_SCB   { return( $_[0]->{diaObj}->getIdleCntrErrValid_SCB   ); }
sub getIdleCntrErrValid_SCG   { return( $_[0]->{diaObj}->getIdleCntrErrValid_SCG   ); }
sub getIdleThresVdsSettle     { return( $_[0]->{diaObj}->getIdleThresVdsSettle     ); }
sub getIdleThresVds_OL        { return( $_[0]->{diaObj}->getIdleThresVds_OL        ); }
sub getIdleThresVds_SCB       { return( $_[0]->{diaObj}->getIdleThresVds_SCB       ); }
sub getIdleThresVds_SCG       { return( $_[0]->{diaObj}->getIdleThresVds_SCG       ); }
sub getIdleThresVsrc_OL       { return( $_[0]->{diaObj}->getIdleThresVsrc_OL       ); }

sub getVdsRef_Srv
{
    if( $_[0]->getRefVolt eq 'VBoost'  ) { return('VBatt'); }
    if( $_[0]->getRefVolt eq 'VBatt'   ) { return('VBatt'); }
    if( $_[0]->getRefVolt eq 'Drain_HS') { return('HS');    }
    exitError("'" . $_[0]->getRefVolt . "' is not a valid Vds reference (getVdsRef_Srv) ");
}

sub getVdsRef_uC
{
    if( $_[0]->getRefVolt eq 'VBoost'  ) { return('boost');    }
    if( $_[0]->getRefVolt eq 'VBatt'   ) { return('bat');      }
    if( $_[0]->getRefVolt eq 'Drain_HS') { return('bat');      }
    exitError("'" . $_[0]->getRefVolt . "' is not a valid Vds reference (getVdsRef_uC) ");
}

########################################################################################################################
{
  1;
}
