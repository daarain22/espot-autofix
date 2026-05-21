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

package rba_IoExtFscSps_Device;

use conf_process;
use strict;
use warnings;
use Data::Dumper;
use rba_IoExtFscSps_Stage;
use rba_IoExtFscSps_Adc;
use rba_IoExtFscSps_Template;
use rba_IoExtFscSps_Library qw(exitError getObj getKeyList getObjList);

########################################################################################################################
# Methods available in object Device
#     new
#     getPush_Codes
#     getPush_Methods
#     getPush_Dram
#     getPush_CurrComp
#     getPush_Oa
#     getPush_Diag
#     getPush_Flags
#     getPush_Assosignals
#     getPush_FscSig
#     ++many simple methods
#
########################################################################################################################
# local functions
#     _renameJumpLabelsAndDefines
########################################################################################################################


########################################################################################################################
#
# Constructor
#
# Initialise a logical device.
# If ecuc values are provided as input the ecuc values are parsed.
# If only a devchseq string provided initialise a dummy logical device to fill up unused data in post build data sets.
#
#
# \param   [0]  Self object
#
#          Parameter set option 1 - Initialises from ecuc values:
#          [dirScript]           Directory with template files - needed for microcode generation
#          [extendedSignalInfo]  The ecuc values array provided via tag rba_IoExtFscSps_Signal (configured in this comp)
#          [hwConf]              One ecuc values hashref coming from tag rba_IoExtFscSps_HwConf (pushed by SigFsc)
#          [idxDevice]           ID of the device on which this stage is running
#
#          Parameter set option 2 - Only provide some dummy data to provide a dummy stage for an unused stage in a PB-Set
#          [devchseq]            Identifier string for this logical device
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
    unless(exists($PARA_h{stageList})) { exitError("rba_IoExtFscSps_Device::new Configuration 'stageList' must be given"); }
    unless(exists($PARA_h{dirPtr}))    { exitError("rba_IoExtFscSps_Device::new Configuration 'dirPtr' must be given");    }

    $self_ph->{dirPtr} = $PARA_h{dirPtr};
    #---------------------------------------------------------------------------------------------------------------------
    # setup device name

    foreach my $Stage_obj ( @{$PARA_h{stageList}} )
    {
        unless ( defined $self_ph->getDevChSeq )
        {
            # write the values
            $self_ph->{Name}         = $Stage_obj->getDevChSeq;
            $self_ph->{IntervalDiag} = $Stage_obj->getIntervalDiag;
        }
        else
        {
            # check the name
            if ($self_ph->getDevChSeq ne $Stage_obj->getDevChSeq)
            {
                exitError("rba_IoExtFscSps_Device::new given 'stageList' hold stages on different sequencer");
            }
            # check the diagnosis interval
            if ($self_ph->getIntervalDiag ne $Stage_obj->getIntervalDiag)
            {
                exitError("rba_IoExtFscSps_Device::new give 'stageList' does not always have the same diagnosis interval");
            }
        }

        # add complete stage object to the device
        push ( @{$self_ph->{Stages}} ,$Stage_obj );
    }

    #---------------------------------------------------------------------------------------------------------------------
    #check if there are linked signals on this sequencer/device
    #---------------------------------------------------------------------------------------------------------------------
    foreach my $Stage_obj ( $self_ph->getStages )
    {
        if ( "DUMMY" ne $Stage_obj->getLink )
        {
            my $linkStage_obj = getObj( [$self_ph->getStages],
                                        "SpsName",
                                        $Stage_obj->getLink,
                                        "\n".
                                        "---------------------------------------------------------------------\n".
                                        "rba_IoExtFscSps_Device::new - missing linked signal on this device   \n".
                                        "---------------------------------------------------------------------\n".
                                        "Sequencer: ".$Stage_obj->getDevChSeq.                               "\n".
                                        "Module   : ".$Stage_obj->getResModule.                              "\n".
                                        "FileRef  : ".$Stage_obj->getResFileRef.                             "\n"
                                      );

            if( defined $linkStage_obj )
            {
                #check if the linked stages are HS-LS combination
                if(  (  ($Stage_obj->getStage =~ m/LS/) && ($linkStage_obj->getStage =~ m/HS/) )
                   ||(  ($Stage_obj->getStage =~ m/HS/) && ($linkStage_obj->getStage =~ m/LS/) )
                  )
                {
                    # check if the linked signal hold a valid link back
                    if(  ( "DUMMY"                eq $linkStage_obj->getLink )
                       ||( $Stage_obj->getSpsName eq $linkStage_obj->getLink )
                      )
                    {
                        # link back from linked signal to the originator
                        $linkStage_obj->setLink( $Stage_obj->getSpsName );

                        # set pointer to object of linked signal and backwards
                        $Stage_obj->setLinkObj( $linkStage_obj );
                        $linkStage_obj->setLinkObj( $Stage_obj );
                    }
                    else
                    {
                        exitError( "rba_IoExtFscSps_Device::new - invalid linked signals                 \n".
                                   "---------------------------------------------------------------------\n".
                                   " Signal            : ".  $Stage_obj->getSpsName.                    "\n".
                                   "   - linked signal : ".  $Stage_obj->getLink.                       "\n".
                                   "---------------------------------------------------------------------\n".
                                   " there is a link to a third party signal.                            \n".
                                   " only HS-LS combination allowed (BAT - HS - LOAD - LS - GROUND )     \n".
                                   $Stage_obj->getSpsName.    " link to ".$linkStage_obj->getSpsName.   "\n".
                                   $linkStage_obj->getSpsName." link to ".$linkStage_obj->getLink.      "\n".
                                   "---------------------------------------------------------------------\n".
                                   "Sequencer: ".$Stage_obj->getDevChSeq.                               "\n".
                                   "---------------------------------------------------------------------\n".
                                   "Signal source                                                        \n".
                                   "Module   : ".$Stage_obj->getResModule.                              "\n".
                                   "FileRef  : ".$Stage_obj->getResFileRef.                             "\n".
                                   "---------------------------------------------------------------------\n".
                                   "Linked Signal source                                                 \n".
                                   "Module   : ".$linkStage_obj->getResModule.                          "\n".
                                   "FileRef  : ".$linkStage_obj->getResFileRef.                         "\n"
                                 )
                    }
                }
                else
                {
                    exitError( "rba_IoExtFscSps_Device::new - invalid linked signals                 \n".
                               "---------------------------------------------------------------------\n".
                               " Signal            : ".  $Stage_obj->getSpsName.                    "\n".
                               "   - linked signal : ".  $Stage_obj->getLink.                       "\n".
                               "---------------------------------------------------------------------\n".
                               " only HS-LS combination allowed (BAT - HS - LOAD - LS - GROUND )     \n".
                               $Stage_obj->getSpsName.     " is ".$Stage_obj->getStage.             "\n".
                               $linkStage_obj->getSpsName. " is ".$linkStage_obj->getStage.         "\n".
                               "---------------------------------------------------------------------\n".
                               "Sequencer: ".$Stage_obj->getDevChSeq.                               "\n".
                               "Module   : ".$Stage_obj->getResModule.                              "\n".
                               "FileRef  : ".$Stage_obj->getResFileRef.                             "\n"
                             )
                }
            }
            else
            {
                exitError( "rba_IoExtFscSps_Device::new - linked Signal not available            \n".
                           "---------------------------------------------------------------------\n".
                           " Signal            : ".  $Stage_obj->getSpsName.                    "\n".
                           "   - linked signal : ".  $Stage_obj->getLink.                       "\n".
                           "---------------------------------------------------------------------\n".
                           " please configured this signal that it can be used as linked signal  \n".
                           " or                                                                  \n".
                           " check if this signal is on the same sequencer/device                \n".
                           "---------------------------------------------------------------------\n".
                           "Sequencer: ".$Stage_obj->getDevChSeq.                               "\n".
                           "Module   : ".$Stage_obj->getResModule.                              "\n".
                           "FileRef  : ".$Stage_obj->getResFileRef.                             "\n"
                         )
            }
        }
    }

    #---------------------------------------------------------------------------------------------------------------------
    # Check priority of the PWM signals
    #---------------------------------------------------------------------------------------------------------------------
    if ( $self_ph->getNumPwms == scalar $self_ph->getPwmPRIODUMMYs)
    {
        # if all PWM have no explicit prioritisation we do this internal

        # 1. replace PRIODUMMY by PRIOHIGH for start pin driven PWM
        #                      or PRIOLOW  for all other
        foreach my $Stage_obj ( $self_ph->getPwms )
        {
            if($Stage_obj->getPin =~ m/Start/i)
            {
                $Stage_obj->setType( substr($Stage_obj->getType,0,3)."_PRIOHIGH" );
            }
            else
            {
                $Stage_obj->setType( substr($Stage_obj->getType,0,3)."_PRIOLOW" );
            }
        }

        # 2. force the first one of the sorted list to PRIOHIGH
        my $Prio_s = "PRIOHIGH";
        foreach my $Stage_obj ( sort {   $b->getInitPeriod <=> $a->getInitPeriod
                                      or $a->getPin        cmp $b->getPin        } $self_ph->getPwmPRIOHIGHs )
        {
            # only the lowest duty and lowest Start-pin remain in PWM_PRIOHIGH
            $Stage_obj->setType( substr($Stage_obj->getType,0,3)."_".$Prio_s );

            # convert all other start-pin driven PWM to PWM_PRIOLOW
            $Prio_s = "PRIOLOW";
        }
    }
    else
    {
        # minimum one signal has a configured priority therefore all PRIODUMMY adapted to default PRIOLOW
        foreach my $Stage_obj ($self_ph->getPwmPRIODUMMYs )
        {
            $Stage_obj->setType( substr($Stage_obj->getType,0,3)."_PRIOLOW" );
        }
    }

    #---------------------------------------------------------------------------------------------------------------------
    # looking for Current measurement stuff ( up to 1 is allowed per DevChSeq)
    #---------------------------------------------------------------------------------------------------------------------
    $self_ph->{Adcs} = [];
    foreach my $adcName_s ( getKeyList( $self_ph->{Stages} , "Sense" ) )
    {
        if ("DUMMY" ne $adcName_s)
        {
            my $adc_obj = rba_IoExtFscSps_Adc->new( stageList => [ getObjList( $self_ph->{Stages} , "Sense" , $adcName_s ) ],
                                                    dirPtr    => $self_ph->getDirPtr()
                                                  );
            $adc_obj->setIdx ( $self_ph->getNumAdcs );
            push ( @{$self_ph->{Adcs}} , $adc_obj );

            $self_ph->{Sense}    = $adc_obj->getSense;
            $self_ph->{AOut}     = $adc_obj->getAOut;
            $self_ph->{DevAOut}  = $adc_obj->getDev.$adc_obj->getAOut;
        }
    }

    return($self_ph);
}

########################################################################################################################
#
# getPush_Codes
#
#  setup push data for the config container rba_IoExtFscSrv_Code
#
# \param   [0]  self
#
########################################################################################################################
sub getPush_Codes
{
    my $self_ph  = $_[0];

    my @ucodeparts_a =
    (
        {
            desc    => 'Startup and Mainloop to control the SPS signals',
            entry   => 'FscSps_Startup',
            tmpl    => 'rba_IoExtFscSps_UcMain.ct',
            type    => 'MAIN'
        },
        {
            desc    => 'Autodiagnosis Interrupt',
            entry   => 'FscSps_ISR_ADiag',
            tmpl    => 'rba_IoExtFscSps_UcDiag.ct',
            type    => 'DIAG'
        },
        {
            desc    => 'Clock Interrupt',
            entry   => 'FscSps_ISR_Error',
            tmpl    => 'rba_IoExtFscSps_UcError.ct',
            type    => 'ERROR'
        },
        {
            desc    => 'Software Interrupt',
            entry   => 'FscSps_ISR_SoftW',
            tmpl    => 'rba_IoExtFscSps_UcSw.ct',
            type    => 'SW',
            trigger => ['falling','rising']
        },
        {
            desc    => 'Microcode Defines',
            tmpl    => 'rba_IoExtFscSps_UcLeadIn.ct',
            type    => 'LEADIN'
        }
    );

    my @code_a;

    foreach my $codePiece_ph ( @ucodeparts_a )
    {
        my $tmpl_obj   = rba_IoExtFscSps_Template->new ( src_filename => $self_ph->getDirScript . $codePiece_ph->{tmpl},
                                                         dev_obj      => $self_ph
                                                       );

        my $rba_IoExtFscSrv_Code_ph;

        my $txt_s = $tmpl_obj->toTxt();
        if($codePiece_ph->{type} ne 'LEADIN')
        {
            $txt_s = $self_ph->_renameJumpLabelsAndDefines($txt_s);
        }

        $rba_IoExtFscSrv_Code_ph->{rba_IoExtFscSrv_Code__KEY}{content}  = $codePiece_ph->{type};
        $rba_IoExtFscSrv_Code_ph->{FileRef}                             = 'rba_IoExtFscSps_Device.pm';
        $rba_IoExtFscSrv_Code_ph->{Module}                              = 'rba_IoExtFscSps';
        $rba_IoExtFscSrv_Code_ph->{rba_IoExtFscSrv_CodeString}{content} = $txt_s;
        $rba_IoExtFscSrv_Code_ph->{rba_IoExtFscSrv_CodeEntry}{content}  = $codePiece_ph->{entry} . '_S' . $self_ph->getSeq() if (defined($codePiece_ph->{entry} ));
        $rba_IoExtFscSrv_Code_ph->{rba_IoExtFscSrv_CodeDesc}{content}   = $codePiece_ph->{desc}  if (defined($codePiece_ph->{desc}  ));

        if ( defined($codePiece_ph->{trigger}) )
        {
            my @triggerevent_a = ();
            foreach my $triggerevent_s ( @{$codePiece_ph->{trigger}})
            {
                push
                (
                    @triggerevent_a,
                    {
                        FileRef => 'rba_IoExtFscSps_Device.pm',
                        Module  => 'rba_IoExtFscSps',
                        content => $triggerevent_s
                    }
                );
            }
            $rba_IoExtFscSrv_Code_ph->{rba_IoExtFscSrv_CodeTriggerEvent} = [ @triggerevent_a ];
        }


        if($codePiece_ph->{type} eq 'LEADIN')
        {
            my $defines_pa = [];

            foreach my $stg_obj ($self_ph->getStages())
            {
                # Defines for VDS voltage threshold
                if($stg_obj->getStage() =~ m/ls/i)
                {
                    push ( @$defines_pa,
                           {
                               rba_IoExtFscSrv_CodeDefine__KEY  => { content => 'VTHRS_'.$stg_obj->getSpsName().'_VDS_OFF' },
                               rba_IoExtFscSrv_CodeDefineAction => { content => 'threshold_v_gen'                          },
                               rba_IoExtFscSrv_CodeDefineValue  => { content => $stg_obj->getIdleThresVds_SCG()            }
                           }
                         );

                    push( @$defines_pa,
                          {
                              rba_IoExtFscSrv_CodeDefine__KEY  => { content => 'VTHRS_'.$stg_obj->getSpsName().'_VDS_OL'  },
                              rba_IoExtFscSrv_CodeDefineAction => { content => 'threshold_v_gen'                          },
                              rba_IoExtFscSrv_CodeDefineValue  => { content => $stg_obj->getIdleThresVds_OL()             }
                          }
                        );

                    push( @$defines_pa,
                          {
                              rba_IoExtFscSrv_CodeDefine__KEY  => { content => 'VTHRS_'.$stg_obj->getSpsName().'_VDS_ON'  },
                              rba_IoExtFscSrv_CodeDefineAction => { content => 'threshold_v_gen'                          },
                              rba_IoExtFscSrv_CodeDefineValue  => { content => $stg_obj->getAdThresVds()                  }
                          }
                        );
                }
                else
                {
                    push( @$defines_pa,
                          {
                              rba_IoExtFscSrv_CodeDefine__KEY  => { content => 'VTHRS_'.$stg_obj->getSpsName().'_VDS_OFF' },
                              rba_IoExtFscSrv_CodeDefineAction => { content => 'threshold_v_gen'                          },
                              rba_IoExtFscSrv_CodeDefineValue  => { content => $stg_obj->getIdleThresVds_SCB()            }
                          }
                        );

                    push( @$defines_pa,
                          {
                              rba_IoExtFscSrv_CodeDefine__KEY  => { content => 'VTHRS_'.$stg_obj->getSpsName().'_VDS_ON'  },
                              rba_IoExtFscSrv_CodeDefineAction => { content => 'threshold_v_gen'                          },
                              rba_IoExtFscSrv_CodeDefineValue  => { content => $stg_obj->getAdThresVds()                  }
                          }
                        );
                }
            }

            # add code defines for the dactarget
            if( defined $self_ph->getSense() )
            {
                push( @$defines_pa,
                      {
                          rba_IoExtFscSrv_CodeDefine__KEY     => { content => 'SEQ'.$self_ph->getSeq.'_DAC'               },
                          rba_IoExtFscSrv_CodeDefineAction    => { content => 'dactarget'                                 },
                          rba_IoExtFscSrv_CodeDefineValue     => { content => 'ch'.$self_ph->getCh.'seq'.$self_ph->getSeq.'_vsense'.$self_ph->getSenseId }
                      }
                    );
            }

            $rba_IoExtFscSrv_Code_ph->{rba_IoExtFscSrv_CodeDefine} = $defines_pa;
        }

        push (@code_a, $rba_IoExtFscSrv_Code_ph);
    }

    return ( @code_a );
}
########################################################################################################################
#
# getPush_Methods
#
#  setup push data for the config container rba_IoExtFscSrv_Method
#
# \param   [0]  self
#
########################################################################################################################
sub getPush_Methods
{
    my $self_ph  = $_[0];

    my @method_a;

    #--------------------------------------------------------------------
    # collect methods which are always once per sequencer : RDSTATUS
    push( @method_a,
          {
              FileRef                       => 'rba_IoExtFscSps_Device.pm',
              Module                        => 'rba_IoExtFscSps',
              rba_IoExtFscSrv_Method__KEY   => { content => 'FscSps_RdStatus_'.lc $self_ph->getName                         },
              rba_IoExtFscSrv_MethodDesc    => { content => 'Read the status register'                                      },
              rba_IoExtFscSrv_MethodDir     => { content => 'read'                                                          },
              rba_IoExtFscSrv_MethodNbr     => { content => 1                                                               },
              rba_IoExtFscSrv_MethodBufName => { content => 'rba_IoExtFscSps_Dev_ast['.$self_ph->getIdx.'].buffStatReg_u16' },
              rba_IoExtFscSrv_MethodBufFile => { content => 'rba_IoExtFscSps.h'                                             }
          }
        );

    #--------------------------------------------------------------------
    # collect methods which are always once per sequencer : WRCTRL
    push( @method_a,
          {
              FileRef                       => 'rba_IoExtFscSps_Device.pm',
              Module                        => 'rba_IoExtFscSps',
              rba_IoExtFscSrv_Method__KEY   => { content => 'FscSps_WrCtrl_'.lc $self_ph->getName                           },
              rba_IoExtFscSrv_MethodDesc    => { content => 'Write to control register'                                     },
              rba_IoExtFscSrv_MethodDir     => { content => 'write'                                                         },
              rba_IoExtFscSrv_MethodNbr     => { content => 1                                                               },
              rba_IoExtFscSrv_MethodBufName => { content => 'rba_IoExtFscSps_Dev_ast['.$self_ph->getIdx.'].buffCtrlReg_u16' },
              rba_IoExtFscSrv_MethodBufFile => { content => 'rba_IoExtFscSps.h'                                             }
          }
        );

    #--------------------------------------------------------------------
    # collect methods which are depends on the Stages on this sequencer
    foreach my $stg_obj ( $self_ph->getStages )
    {
        my @stagemethod_a = $stg_obj->getPush_Methods;
        push (@method_a, @stagemethod_a ) if (scalar @stagemethod_a > 0 )
    }

    return ( @method_a );
}

########################################################################################################################
#
# Get DRIVER push data
#
# \param   [0]  Self object
#
########################################################################################################################
sub getPush_Driver
{
    my $self_ph = $_[0];
    my @result_a;

    foreach my $stg_obj ( $self_ph->getStages )
    {
        my $rba_IoExtFscSrv_Driver_ph;

        $rba_IoExtFscSrv_Driver_ph->{rba_IoExtFscSrv_Driver__KEY}{content}            = uc $stg_obj->getStage();
        $rba_IoExtFscSrv_Driver_ph->{FileRef}                                         = 'rba_IoExtFscSps_CfgSet.pm';
        $rba_IoExtFscSrv_Driver_ph->{Module}                                          = 'rba_IoExtFscSps';
        $rba_IoExtFscSrv_Driver_ph->{rba_IoExtFscSrv_DriverRouting}{content}          = "sequencer";
        $rba_IoExtFscSrv_Driver_ph->{rba_IoExtFscSrv_DriverSlewFalling}{content}      = 'e_' . $stg_obj->getSlewrate * 1000;
        $rba_IoExtFscSrv_Driver_ph->{rba_IoExtFscSrv_DriverSlewRising}{content}       = 'e_' . $stg_obj->getSlewrate * 1000;
        $rba_IoExtFscSrv_Driver_ph->{rba_IoExtFscSrv_DriverDrvEnSensitivity}{content} = 'yes';

        push( @result_a,
              $rba_IoExtFscSrv_Driver_ph
            );

        if( defined( $stg_obj->getCurrSrc() ) )
        {
            my $currSrc_ph = dclone($rba_IoExtFscSrv_Driver_ph);
            $currSrc_ph->{rba_IoExtFscSrv_Driver__KEY}{content}         = uc $stg_obj->getCurrSrc();
            $currSrc_ph->{rba_IoExtFscSrv_DriverSlewFalling}{content}   = 'e_25000';
            $currSrc_ph->{rba_IoExtFscSrv_DriverSlewRising}{content}    = 'e_25000';
            $currSrc_ph->{rba_IoExtFscSrv_DriverBias}{content}          = $stg_obj->getIdleBiasCurrSrc();

            push( @result_a,
                  $currSrc_ph
                );
        }
    }
    return(@result_a);
}
########################################################################################################################
#
# Get DRAM push data
#
# \param   [0]  Self object
#
########################################################################################################################
sub getPush_Dram
{
    my $self_ph = $_[0];

    my @result_a = ();
    foreach my $stg_obj ( sort {$a->getSpsName cmp $b->getSpsName} $self_ph->getStages )
    {
        push(@result_a, $stg_obj->getPush_Dram) if ($stg_obj->getPush_Dram);
    }

    # add switching state
    push( @result_a,
          {
              rba_IoExtFscSrv_DramBlock__KEY => { content => 'FscSps_' . $self_ph->getDevChSeq },
              rba_IoExtFscSrv_DramBlockWord  =>
              {
                  rba_IoExtFscSrv_DramBlockWord__KEY      => { content => 'o_00'      },
                  rba_IoExtFscSrv_DramBlockWordClass      => { content => 'parameter' },
                  rba_IoExtFscSrv_DramBlockWordConvMethod => { content => 'one2one'   },
                  rba_IoExtFscSrv_DramBlockWordIntVal     => { content => 0           },
                  rba_IoExtFscSrv_DramBlockWordName       => { content => 'State'     },
                  rba_IoExtFscSrv_DramBlockWordPhyVal     => { content => 0           },
                  rba_IoExtFscSrv_DramBlockWordDesc       => { content => 'SwitchingState' }
              }
          }
        );
    # add lock state
    push( @result_a,
          {
              rba_IoExtFscSrv_DramBlock__KEY => { content => 'FscSps_' . $self_ph->getDevChSeq },
              rba_IoExtFscSrv_DramBlockWord  =>
              {
                  rba_IoExtFscSrv_DramBlockWord__KEY      => { content => 'o_01'      },
                  rba_IoExtFscSrv_DramBlockWordClass      => { content => 'parameter' },
                  rba_IoExtFscSrv_DramBlockWordConvMethod => { content => 'one2one'   },
                  rba_IoExtFscSrv_DramBlockWordIntVal     => { content => 0           },
                  rba_IoExtFscSrv_DramBlockWordName       => { content => 'Lock' },
                  rba_IoExtFscSrv_DramBlockWordPhyVal     => { content => 0           },
                  rba_IoExtFscSrv_DramBlockWordDesc       => { content => 'LockState' }
              }
          }
        );

    return(@result_a);
}

########################################################################################################################
#
# Get current comparator push data
#
# \param   [0]  Self object
#
########################################################################################################################
sub getPush_CurrComp
{
    my $self_ph = $_[0];

    my @result_a = ();
    foreach my $stg_obj ( $self_ph->getStages )
    {
        push(@result_a, $stg_obj->getPush_CurrComp) if ($stg_obj->getPush_CurrComp);
    }

    return(@result_a);
}

########################################################################################################################
#
# Get push data for OAs
#
# \param   [0]  Self object
#
########################################################################################################################
sub getPush_Oa
{
    my $self_ph = $_[0];

    my @result_a = ();
    foreach my $stg_obj ( $self_ph->getStages )
    {
        push(@result_a, $stg_obj->getPush_Oa) if ($stg_obj->getPush_Oa);
    }

    return(@result_a);
}

########################################################################################################################
#
# Get push data for Diagnosis
#
# \param   [0]  Self object
#
########################################################################################################################
sub getPush_Diag
{
    my $self_ph = $_[0];

    my @result_a = ();
    foreach my $stg_obj ( $self_ph->getStages )
    {
        push(@result_a, $stg_obj->getPush_Diag) if ($stg_obj->getPush_Diag);
    }

    return(@result_a);
}

########################################################################################################################
#
# Get push data for Flags
#
# \param   [0]  Self object
#
########################################################################################################################
sub getPush_Flags
{
    my $self_ph = $_[0];

    my @result_a = ();
    foreach my $stg_obj ( $self_ph->getStages )
    {
        push(@result_a, $stg_obj->getPush_Flags) if ( $stg_obj->getPush_Flags );
    }

    # add AOUT sharing flag if needed
    if( defined $self_ph->getAOutCoopDev )
    {
        push( @result_a,
              {
                  # flag bit is used as start flag
                  FileRef                      => 'rba_IoExtFscSps_Device.pm',
                  Module                       => 'rba_IoExtFscSps',
                  rba_IoExtFscSrv_Flag__KEY    => { content => $self_ph->getAOut.$self_ph->getDevChSeq },
                  rba_IoExtFscSrv_FlagPolarity => { content => 'no'                   },
                  rba_IoExtFscSrv_FlagType     => { content => 'flagbit'              },
                  rba_IoExtFscSrv_FlagState    => { content => 'inactive'             },
                  rba_IoExtFscSrv_FlagDesc     => { content => $self_ph->getAOut." sharing on ".$self_ph->getDevCh}
              }
        );
    }

    return(@result_a);
}

########################################################################################################################
#
# Get associated signal of this device(sequencer)
#
# \param   [0]  Self object
#
########################################################################################################################
sub getPush_Assosignals
{
    my $self_ph = $_[0];

    my @result_a = ();
    foreach my $stg_obj ( $self_ph->getStages )
    {
        my $rba_IoExtFscSrv_Asso_ph;

        $rba_IoExtFscSrv_Asso_ph->{content} = $stg_obj->getSpsName();
        $rba_IoExtFscSrv_Asso_ph->{FileRef} = 'rba_IoExtFscSps_Device.pm';
        $rba_IoExtFscSrv_Asso_ph->{Module}  = 'rba_IoExtFscSps';

        push (@result_a, $rba_IoExtFscSrv_Asso_ph);
    }

    return(@result_a);
}

########################################################################################################################
#
# Get push data for FscSig
#     - up to now for each Adc a set of signals are pushed to acces the current via the GetVar Interface
#
# \param   [0]  Self object
#
########################################################################################################################
sub getPush_FscSig
{
    my $self_ph = $_[0];

    my @result_a = ();
    foreach my $adc_obj ( $self_ph->getAdcs )
    {
        push(@result_a, $adc_obj->getPush_FscSig) if ( 0 <$adc_obj->getNumStages);
    }

    return(@result_a);
}

####################################################################################################
#
# _renameJumpLabelsAndDefines
#
# Add a sequencer postfix to all jumps label and defines in the code
# This is necessary if two SPS sequencers are running on the same channel
#
# \param    [0] Self object
#           [1] Microcode
#
# \return   Changed microcode
#
####################################################################################################
sub _renameJumpLabelsAndDefines
{
    my $self_ph = $_[0];
    my $code_s  = $_[1];

    my @labels_a = ();
    # Loop through all lines of microcode
    foreach my $line_s (split(/\n/, $code_s))
    {
        # Add \n (needed for the following regular expression)
        $line_s .= "\n";

        # Remove comments:
        # \*    -> Comment starts with '*'
        # [^*]* -> Comment continues with any character except from '*'
        # [*\n] -> Comment ends with '*' or \n
        $line_s =~ s/\*[^*]*[*\n]//g;

        # Extract jump label
        # ^\s*      -> There may be white spaces in front of the jump label
        # [^\s*:]+  -> White space, '*' and ':' must not occur in the label name
        # :         -> Jump label is terminated by :
        if($line_s =~ /^\s*([^\s*:]+):/)
        {
            # Push label name to given array
            if($1 eq 'MACRO') { next; }
            push(@labels_a, $1);
        }

        if($line_s =~ m/#define\s+(\w+)/)
        {
            push(@labels_a, $1);
        }
    }

    foreach my $label_s (@labels_a)
    {
        # Add extension to label name
        my $newLabel_s = $label_s . '_S' . $self_ph->getSeq();

        # Replace the old label name with the new one
        # [\n\s*]         -> In front the label is delimited by \n, white space or '*'
        # ${label_s}      -> Old label name
        # [\n\s*:;]       -> At the end the label is delimited by \n, white space, '*', ':' or ';'
        #  {0,3}          -> Remove up to 3 spaces for the extension
        $code_s =~ s/([\n\s*])${label_s}([\n\s*:;]) {0,3}/$1${newLabel_s}$2/g;
    }

    return($code_s);
}

########################################################################################################################
#
# simple get methods
#
# \param   [0]  Self object
#
########################################################################################################################
sub getIdx          { return(         $_[0]->{Idx}                   ); }
sub setIdx          {                 $_[0]->{Idx} = $_[1];             }

sub getName         { return(         $_[0]->{Name}                  ); }
sub getDevChSeq     { return(         $_[0]->{Name}                  ); }
sub getDevCh        { $_[0]->getDevChSeq  =~ m/(DEV\d+CH\d+)/;
                      return($1);
                    }
sub getDev          { $_[0]->getDevChSeq  =~ m/DEV(\d+)/;
                      return($1);
                    }
sub getCh           { $_[0]->getDevChSeq  =~ m/CH(\d+)/;
                      return($1);
                    }
sub getSeq          { $_[0]->getDevChSeq  =~ m/SEQ(\d+)/;
                      return($1);
                    }

sub getIntervalDiag { return(         $_[0]->{IntervalDiag}          ); }
sub getStages       { return(       @{$_[0]->{Stages}}               ); }
sub getNumStages    { return(scalar(  $_[0]->getStages )             ); }

sub getCtrlIniVal   {   my $retval = 0;
                        foreach my $stg_obj ( $_[0]->getStages )
                        {
                            #collect the init value of the control register ( up to 8 stages are possible)
                            if ( "BIT" eq $stg_obj->getCtrlType )
                            {
                                if ( $stg_obj->getInitState =~ m/idle/i )
                                {
                                    $retval |= 1 << $stg_obj->getIdxRel;
                                }
                            }
                        }
                        return ($retval);
                    }
sub getDirScript    { return(         $_[0]->{dirPtr}{script}      ); }
sub getDirDump      { return(         $_[0]->{dirPtr}{dump}        ); }

sub getDirPtr       { return(         $_[0]->{dirPtr}              ); }
sub getAdcs         { return(       @{$_[0]->{Adcs}}               ); }
sub getNumAdcs      { return(scalar(@{$_[0]->{Adcs}})              ); }

sub getSense        { return(         $_[0]->{Sense}               ); }
sub getSenseId      { $_[0]->getSense  =~ m/VSENSE(\d+)/;
                      return($1);
                    }
sub getAOutCoopDev  { return(         $_[0]->{AOutCoopDev}         ); }
sub setAOutCoopDev  { return(         $_[0]->{AOutCoopDev} = $_[1] ); }
sub getDevAOut      { return(         $_[0]->{DevAOut}             ); }
sub getAOut         { $_[0]->getDevAOut  =~ m/(OA\d+)/;
                      return($1);
                    }
sub getNumGetVars   { my $num =  0;
                      foreach my $obj_ph ( $_[0]->getAdcs )
                      {
                          if ( defined $obj_ph->getNumGetVars )
                          {
                              $num += $obj_ph->getNumGetVars;
                          }
                      }
                      return($num );
                    }

sub getMaxAdcIdx    { my $maxIdx = undef;
                      foreach my $obj_ph ( $_[0]->getAdcs )
                      {
                          if ( defined $obj_ph->getIdx )
                          {
                              if ( defined $maxIdx )
                              {
                                  if ( $maxIdx < $obj_ph->getIdx )
                                  {    $maxIdx = $obj_ph->getIdx; }
                              }
                              else
                              {
                                  $maxIdx = $obj_ph->getIdx;
                              }
                          }
                      }
                      return($maxIdx );
                    }

sub getMaxGetVarIdx { my $maxIdx = undef;
                      foreach my $obj_ph ( $_[0]->getAdcs )
                      {
                          if ( defined $obj_ph->getMaxGetVarIdx )
                          {
                              if ( defined $maxIdx )
                              {
                                  if ( $maxIdx < $obj_ph->getMaxGetVarIdx )
                                  {    $maxIdx = $obj_ph->getMaxGetVarIdx; }
                              }
                              else
                              {
                                  $maxIdx = $obj_ph->getMaxGetVarIdx;
                              }
                          }
                      }
                      return($maxIdx );
                    }
# return only the active dios
sub getDios         {
                        my @dios_a = ();
                        foreach my $stg_obj ( $_[0]->getStages )
                        {
                            if ( $stg_obj->getType =~ m/DIO/ )
                            {
                                push ( @dios_a , $stg_obj  );
                            }
                        }
                        return( @dios_a );
                    }
sub getNumDios      { return(  scalar( $_[0]->getDios )  ); }

#return only the active pwms
sub getPwms         {
                        my @pwms_a = ();
                        # seperate loops to force the PWM-FAST at top pf the array
                        foreach my $stg_obj ( $_[0]->getStages )
                        {
                            if ( $stg_obj->getType =~ m/PWM/ )
                            {
                                push ( @pwms_a , $stg_obj  );
                            }
                        }
                        return( @pwms_a );
                    }
sub getNumPwms      { return(  scalar( $_[0]->getPwms )  ); }

#return only the active PWM_PRIOHIGHs
sub getPwmPRIOHIGHs     {
                        my @pwms_a = ();
                        foreach my $stg_obj ( $_[0]->getStages )
                        {
                            if ( $stg_obj->getType =~ m/PWM_PRIOHIGH/ )
                            {
                                push ( @pwms_a , $stg_obj  );
                            }
                        }
                        return( @pwms_a );
                    }
#return only the active PWM_PRIOLOWs
sub getPwmPRIOLOWs     {
                        my @pwms_a = ();
                        foreach my $stg_obj ( $_[0]->getStages )
                        {
                            if ( $stg_obj->getType =~ m/PWM_PRIOLOW/ )
                            {
                                push ( @pwms_a , $stg_obj  );
                            }
                        }
                        return( @pwms_a );
                    }
#return only the active PWM_PRIOLOWs
sub getPwmPRIODUMMYs    {
                        my @pwms_a = ();
                        foreach my $stg_obj ( $_[0]->getStages )
                        {
                            if ( $stg_obj->getType =~ m/PWM_PRIODUMMY/ )
                            {
                                push ( @pwms_a , $stg_obj  );
                            }
                        }
                        return( @pwms_a );
                    }

########################################################################################################################
{
  1;
}
