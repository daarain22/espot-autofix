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
package rba_IoExtFscSps_CfgSet;

use conf_process;
use strict;
use warnings;
use Data::Dumper;
use Storable qw(dclone);
use rba_IoExtFscSps_SigParameter;
use rba_IoExtFscSps_SigResource;
use rba_IoExtFscSps_SigDio;
use rba_IoExtFscSps_SigPwm;
use rba_IoExtFscSps_Stage;
use rba_IoExtFscSps_Device;
use rba_IoExtFscSps_Library qw(pushConf exitError getContainers getEcuContent getEcuValue getObj getObjList getKeyList checkUnique);

########################################################################################################################
# CONTENT of the CLASS
#
# METHIODS:
#
#   new                - constructor
#   forwardConfigData  - forward data to other modules
#
# Local functions
#   _getActiveSigNames
########################################################################################################################


########################################################################################################################
#
# Constructor
#
# Initialise a new post build data set and parse ecuc values.
#
# \param   [0]          Self object
#          [ecuc]       Ecuc values perl hash coming from BCT for one post build set
#          [pbId]       The over all post build id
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
    unless( exists($PARA_h{datPtr}) ){ exitError("rba_IoExtFscSps_CfgSet::new Parameter 'datPtr' must be given"); }
    unless( exists($PARA_h{dirPtr}) ){ exitError("rba_IoExtFscSps_CfgSet::new Parameter 'dirPtr' must be given"); }
    unless( exists($PARA_h{diaPtr}) ){ exitError("rba_IoExtFscSps_CfgSet::new Parameter 'diaPtr' must be given"); }
    unless( exists($PARA_h{genPtr}) ){ exitError("rba_IoExtFscSps_CfgSet::new Parameter 'genPtr' must be given"); }

    $self_ph->{dirPtr} = $PARA_h{dirPtr};
    $self_ph->{genPtr} = $PARA_h{genPtr};

    #---------------------------------------------------------------------------------------------------------------------
    # Setup config set name and configuration source
    $self_ph->{Name}     = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_ConfigSet__KEY');
    $self_ph->{Module}   = getEcuValue  ($PARA_h{datPtr}, 'Module',                "DUMMY");
    $self_ph->{FileRef}  = getEcuValue  ($PARA_h{datPtr}, 'FileRef',               "DUMMY");

    $self_ph->{Ext}      = $self_ph->{Name};
    $self_ph->{Ext}      =~ s~rba_IoExtFscSps_ConfigSet~~
         || exitError( "rba_IoExtFscSps_CfgSet::new - wrong syntax for postbuild name        \n".
                       "---------------------------------------------------------------------\n".
                       " wrong           : ".  $self_ph->{Name} .                           "\n".
                       " allowed syntax  : rba_IoExtFscSps_ConfigSet_..                      \n".
                       "---------------------------------------------------------------------\n".
                       "Module  : ".$self_ph->{Module}.                                     "\n".
                       "FileRef : ".$self_ph->{FileRef}.                                    "\n"
                     );

    #---------------------------------------------------------------------------------------------------------------------
    # Collect configuration of the Signal resources form HWConf
    $self_ph->{SigResources} = []; # start with empty array
    foreach my $HWConf_ph ( getContainers($PARA_h{datPtr}, 'rba_IoExtFscSps_HwConf', 0) )
    {
        foreach my $HWSigConf_ph ( getContainers($HWConf_ph, 'rba_IoExtFscSps_HwConfSignal', 0) )
        {
            push ( @{$self_ph->{SigResources}}, rba_IoExtFscSps_SigResource->new ( HwPtr  => $HWConf_ph ,
                                                                                   datPtr => $HWSigConf_ph ) );
        }
    }
    checkUnique ( "SpsName", $self_ph->{SigResources} );     # be sure that each configured Signal name is unique

    #---------------------------------------------------------------------------------------------------------------------
    # Collect configuration of the Signal Parameters from Signal
    $self_ph->{SigParameters} = []; # start with empty array
    foreach my $Signal_ph ( getContainers($PARA_h{datPtr}, 'rba_IoExtFscSps_Signal', 0) )  # rba_IoExtFscSps_Signal__KEY e.g SPS0
    {
        push ( @{$self_ph->{SigParameters}}, rba_IoExtFscSps_SigParameter->new( datPtr => $Signal_ph ) );
    }
    checkUnique ( "SpsName" , $self_ph->{SigParameters} );  # be sure that each configured Signal name is unique

    #---------------------------------------------------------------------------------------------------------------------
    # Collect configuration of the DIO information
    $self_ph->{SigDios}= []; # start with empty array

    if ( $self_ph->getDioApi eq "STD_ON" )
    {
        foreach my $dioConf_ph ( getContainers($PARA_h{datPtr}, 'rba_IoExtFscSps_SignalDio', 0) )
        {
            push( @{$self_ph->{SigDios}}, rba_IoExtFscSps_SigDio->new( datPtr => $dioConf_ph ) );
        }
        checkUnique ( "SpsName" , $self_ph->{SigDios} );        # be sure that each configured Signal name is unique
    }
    #---------------------------------------------------------------------------------------------------------------------
    # Collect configuration of the PWM information
    $self_ph->{SigPwms} = []; # start with empty array
    if ( $self_ph->getPwmApi eq "STD_ON" )
    {
        foreach my $pwmConf_ph ( getContainers($PARA_h{datPtr}, 'rba_IoExtFscSps_SignalPwm', 0) )
        {
            push( @{$self_ph->{SigPwms}}, rba_IoExtFscSps_SigPwm->new( datPtr => $pwmConf_ph ) );
        }
        checkUnique ( "SpsName" , $self_ph->{SigPwms} );        # be sure that each configured Signal name is unique
    }

    #---------------------------------------------------------------------------------------------------------------------
    # create the active signals (also named as SpsName, Stages) out of the HW-PARAMETER-DIO-PWM
    $self_ph->{Stages} = []; # start with empty array
    foreach my $sigName_s ( $self_ph->_getActiveSigNames() )  # identify active signals ( res & par & ( dio | pwm ) )
    {
        # create a new stage obj for a active signal
        my $sig_obj = rba_IoExtFscSps_Stage->new( ResPtr => getObj( $self_ph->{SigResources}  , "SpsName" , $sigName_s ,"rba_IoExtFscSpS_CfgSet::new get SigResources  Object with SpsName=".$sigName_s."\n"),
                                                  ParPtr => getObj( $self_ph->{SigParameters} , "SpsName" , $sigName_s ,"rba_IoExtFscSpS_CfgSet::new get SigParameters Object with SpsName=".$sigName_s."\n"),
                                                  DioPtr => getObj( $self_ph->{SigDios}       , "SpsName" , $sigName_s ,"rba_IoExtFscSpS_CfgSet::new get SigDios       Object with SpsName=".$sigName_s."\n"),
                                                  PwmPtr => getObj( $self_ph->{SigPwms}       , "SpsName" , $sigName_s ,"rba_IoExtFscSpS_CfgSet::new get SigPwms       Object with SpsName=".$sigName_s."\n"),
                                                  DiaPtr => $PARA_h{diaPtr}
                                                );
        # update absolute index in stage obj (index over all signals)
        $sig_obj->setIdx   ( $self_ph->getNumStages );

        # update relative index in stage obj ( index ov the signals of one device)
        $sig_obj->setIdxRel( $self_ph->getNumStages( seq => $sig_obj->getDevChSeq() ) );

        push ( @{$self_ph->{Stages}},$sig_obj);
    }

    checkUnique ( "SigName"     , $self_ph->{Stages} );
    checkUnique ( "CustSpecName", $self_ph->{Stages} );

    #---------------------------------------------------------------------------------------------------------------------
    # create all active sequencer (also named as devices) out of the active signals
    $self_ph->{Devices} = []; # start with empty array
    foreach my $devName_s ( getKeyList( $self_ph->{Stages} , "DevChSeq"  ) )  # create active Stages ( res & par & ( dio | pwm ) )
    {
        #                             DevChSeq->new
        my $dev_obj = rba_IoExtFscSps_Device->new( stageList => [ getObjList( $self_ph->{Stages} , "DevChSeq" , $devName_s ) ],
                                                   dirPtr    => $self_ph->getDirPtr()
                                                 );
        # update absolute index in stage obj (index over all signals)
        $dev_obj->setIdx ( $self_ph->getNumDevices );

        push ( @{$self_ph->{Devices}} , $dev_obj );
    }

    #---------------------------------------------------------------------------------------------------------------------
    # do some more plausibility checks on the active signals
    foreach my $eMGS_s ( getKeyList( $self_ph->{Stages} , "Dev"  ) )
    {
        # check if several stages on one physical emgs device are unique
        my @stage_list = getObjList( $self_ph->{Stages} , "Dev" , $eMGS_s );
        checkUnique ( "Stage" , \@stage_list , " check if stages are used unique on dev".$eMGS_s."chXseqX" );
    }

    #---------------------------------------------------------------------------------------------------------------------
    # check if AOut sharing is required
    # needed in case two DevChSeq in on chip use the same AOut unit
    foreach my $DevAOutName_s ( getKeyList( $self_ph->{Devices} , "DevAOut" ) )
    {
        my $numDevCh_s = scalar ( getObjList( $self_ph->{Devices} , "DevAOut" , $DevAOutName_s ) );

        # check if ther are 2 senses are using same OA
        if ( $numDevCh_s == 2)
        {
            # setup the cooperating sequencer vis-a-versa
            my ($dev1_obj,$dev2_obj) = getObjList( $self_ph->{Devices} , "DevAOut" , $DevAOutName_s );
            $dev1_obj->setAOutCoopDev($dev2_obj);
            $dev2_obj->setAOutCoopDev($dev1_obj);
        }
        # error if more then 2 sense want to share the OA
        elsif ( $numDevCh_s > 2)
        {
            exitError( "rba_IoExtFscSps_CfgSet::new - illegal Aout sharing                   \n".
                       "---------------------------------------------------------------------\n".
                       " more then two sequencer share the Aout unit                         \n".
                       "---------------------------------------------------------------------\n".
                       "Module  : ".$self_ph->{Module}.                                     "\n".
                       "FileRef : ".$self_ph->{FileRef}.                                    "\n"
                     );
        }
    }

    return($self_ph);
}

########################################################################################################################
#
# forwardConfigData
#
# Forward all data for this post build set to other modules
#
# \param   [0]  Self object
#
########################################################################################################################
sub forwardConfigData
{
    my $self_ph = $_[0];

    my $pbName  = $self_ph->getName ;

    #-------------------------------------------------------------------------------------------
    # forward to mcuDio
    #-------------------------------------------------------------------------------------------
    my @mcuDioPushData_a;

    foreach my $stg_obj ( $self_ph->getStages() )
    {
        my $dataMcuDio_ph = $stg_obj->getPush_McuDio( );
        push ( @mcuDioPushData_a , $dataMcuDio_ph ) if ( defined $dataMcuDio_ph );
    }

    if(scalar @mcuDioPushData_a > 0 )
    {
        pushConf("rba_IoExtFscSps",["rba_IoMcuDio"],
            {
                rba_IoMcuDio__KEY      => {content => "rba_IoMcuDio"},
                FileRef                => "rba_IoExtFscSps_CfgSet.pm",
                Module                 => "rba_IoExtFscSps",
                rba_IoMcuDio_ConfigSet => { rba_IoMcuDio_ConfigSet__KEY => {content => "rba_IoMcuDio_ConfigSet".$self_ph->getExt()},
                                            rba_IoMcuDio_SignalDio      => [ @mcuDioPushData_a ]
                                          }
            },
            "/RB/RBA/rba_IoMcuDio/EcucModuleDefs",
            $self_ph->getDirDump
        );
    };

    #-------------------------------------------------------------------------------------------
    # forward to mcuPwm
    #-------------------------------------------------------------------------------------------
    my @mcuPwmPushData_a;

    foreach my $stg_obj ( $self_ph->getStages() )
    {
        my $dataMcuPwm_ph = $stg_obj->getPush_McuPwm();
        push ( @mcuPwmPushData_a , $dataMcuPwm_ph ) if ( defined $dataMcuPwm_ph );
    }

    if(scalar @mcuPwmPushData_a > 0 )
    {
        pushConf("rba_IoExtFscSps",["rba_IoMcuPwm"],
            {
                rba_IoMcuPwm__KEY      => {content => "rba_IoMcuPwm"},
                FileRef                => "rba_IoExtFscSps_CfgSet.pm",
                Module                 => "rba_IoExtFscSps",
                rba_IoMcuPwm_ConfigSet => { rba_IoMcuPwm_ConfigSet__KEY => {content => "rba_IoMcuPwm_ConfigSet".$self_ph->getExt() },
                                            rba_IoMcuPwm_SignalPwm =>  [@mcuPwmPushData_a]
                                          }
            },
            "/RB/RBA/rba_IoMcuPwm/EcucModuleDefs",
            $self_ph->getDirDump
        );
    };
    #-------------------------------------------------------------------------------------------
    # forward to FscSrv
    #-------------------------------------------------------------------------------------------
    my @FscSrvPushSeqData_a;

    my %seqUsage_h;
    foreach my $dev_obj ( $self_ph->getDevices() )
    {
        #accumulate the usage of the dev-ch-seq add a library ucode to each used channel
        $seqUsage_h{ $dev_obj->getDev() }{ $dev_obj->getCh() }{ $dev_obj->getSeq() }++;

        my @FscSrvPushCodeData_a;
        my @FscSrvDriverData_a;
        my @FscSrvFlagsData_a;
        my @FscSrvMethodData_a;
        my @FscSrvDramData_a;
        my @FscSrvCurrCompData_a;
        my @FscSrvOa_a;
        my @FscSrvDiag_a;

        #add collected Stages to the sequencer push data
        push ( @FscSrvPushCodeData_a , $dev_obj->getPush_Codes   );
        push ( @FscSrvDriverData_a   , $dev_obj->getPush_Driver  );
        push ( @FscSrvFlagsData_a    , $dev_obj->getPush_Flags   );
        push ( @FscSrvMethodData_a   , $dev_obj->getPush_Methods );
        push ( @FscSrvDramData_a     , $dev_obj->getPush_Dram    );
        push ( @FscSrvCurrCompData_a , $dev_obj->getPush_CurrComp);
        push ( @FscSrvOa_a           , $dev_obj->getPush_Oa      );
        push ( @FscSrvDiag_a         , $dev_obj->getPush_Diag    );

        my $rba_IoExtFscSrv_Seq_ph;

        $rba_IoExtFscSrv_Seq_ph->{FileRef}                   = 'rba_IoExtFscSps_CfgSet.pm';
        $rba_IoExtFscSrv_Seq_ph->{Module}                    = 'rba_IoExtFscSps';
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_Seq__KEY}{content}         = $dev_obj->getName   ;
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_RegControlSplit}{content}  = "enable"   ;
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_RegStatusReset}{content}   = "reset"   ;
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_DacOffCompPre}{content}    = 72;
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_Cnt3Pre}{content}          = 1;
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_Cnt4Pre}{content}          = 1;
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_SmartStart}{content}       = "disable" ;
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_Signal}    = [ $dev_obj->getPush_Assosignals  ] ;
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_Code}      = [ @FscSrvPushCodeData_a ] if (scalar @FscSrvPushCodeData_a > 0 );
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_Driver}    = [ @FscSrvDriverData_a   ] if (scalar @FscSrvDriverData_a   > 0 );
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_Flag}      = [ @FscSrvFlagsData_a    ] if (scalar @FscSrvFlagsData_a    > 0 );
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_Method}    = [ @FscSrvMethodData_a   ] if (scalar @FscSrvMethodData_a   > 0 );
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_DramBlock} = [ @FscSrvDramData_a     ] if (scalar @FscSrvDramData_a     > 0 );
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_CurrComp}  = [ @FscSrvCurrCompData_a ] if (scalar @FscSrvCurrCompData_a > 0 );
        $rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_Oa}        = [ @FscSrvOa_a           ] if (scalar @FscSrvOa_a           > 0 );
        push(@{$rba_IoExtFscSrv_Seq_ph->{rba_IoExtFscSrv_Driver}}, @FscSrvDiag_a)        if (scalar @FscSrvDiag_a         > 0 );

        push (@FscSrvPushSeqData_a, $rba_IoExtFscSrv_Seq_ph);
    }

    # Push static code only once to safe CRAM
    my $libCode_s = conf_process::GetFileContent('rba_IoExtFscSps', $self_ph->getDirScript . 'rba_IoExtFscSps_UcLibrary.ct');

    foreach my $dev_s ( sort keys %seqUsage_h )
    {
        foreach my $ch_s ( sort keys %{$seqUsage_h{$dev_s}} )
        {
            my $libUCode_s = undef;
            my $var_ph =
            {
                FSCSPS_SEQ0 => 'DISABLE',
                FSCSPS_SEQ1 => 'DISABLE'
            };
            my $seq_s;

            foreach my $seqNbr_s ( sort keys %{$seqUsage_h{$dev_s}{$ch_s}} )
            {
                $var_ph->{ 'FSCSPS_SEQ' . $seqNbr_s } = 'ENABLE';
                $seq_s = $seqNbr_s;
            }

            rba_IoExtFscSrv_Library::SelectVariant(
                \$libCode_s,
                \$libUCode_s,
                $var_ph,
                "Trying to process channel static code for rba_IoExtFscSps"
            );

            push( @FscSrvPushSeqData_a,
                  {
                      rba_IoExtFscSrv_Seq__KEY => { content => "DEV".$dev_s."CH".$ch_s."SEQ".$seq_s },
                      rba_IoExtFscSrv_Code     =>
                      {
                          rba_IoExtFscSrv_Code__KEY  => { content => 'LIB'                                                           },
                          rba_IoExtFscSrv_CodeString => { content => $libUCode_s                                                     },
                          rba_IoExtFscSrv_CodeDesc   => { content => 'Static code usable for up to 2 SPS sequencers on same channel' },
                          FileRef                    => 'rba_IoExtFscSps_CfgSet.pm',
                          Module                     => 'rba_IoExtFscSps'
                      }
                  }
                );
        }
    }

    if(scalar @FscSrvPushSeqData_a > 0 )
    {
        pushConf('rba_IoExtFscSps',['rba_IoExtFscSrv'],
            {
              rba_IoExtFscSrv__KEY       => {content => 'rba_IoExtFscSrv'},
              FileRef                    => "rba_IoExtFscSps_CfgSet.pm",
              Module                     => "rba_IoExtFscSps",
              rba_IoExtFscSrv_ConfigSet  => [{ FileRef                        => "rba_IoExtFscSps_CfgSet.pm",
                                               rba_IoExtFscSrv_ConfigSet__KEY => { content => "rba_IoExtFscSrv_ConfigSet".$self_ph->getExt() },
                                               rba_IoExtFscSrv_Seq            => [ @FscSrvPushSeqData_a ],
                                            }],
            },
            "/RB/RBA/rba_IoExtFscSrv/EcucModuleDefs",
            $self_ph->getDirDump
        );
    }
    #-------------------------------------------------------------------------------------------
    # forward to FscSig
    #-------------------------------------------------------------------------------------------
    my @FscSigPushData_a;
    foreach my $dev_obj ( $self_ph->getDevices() )
    {
        push ( @FscSigPushData_a , $dev_obj->getPush_FscSig );
    }

    if(scalar @FscSigPushData_a > 0 )
    {
        pushConf("rba_IoExtFscSps",["rba_IoSigFsc"],
            { rba_IoSigFsc__KEY   => {content => "rba_IoSigFsc"},
              FileRef             => "rba_IoExtFscSps_CfgSet.pm",
              Module              => "rba_IoExtFscSps",
              rba_IoSigFsc_Subcmp => { rba_IoSigFsc_Subcmp__KEY  => { content => "rba_IoExtFscSps"},
                                       FileRef                   => "rba_IoExtFscSps_CfgSet.pm",
                                       Module                    => "rba_IoExtFscSps",
                                       rba_IoSigFsc_Signal       => [ @FscSigPushData_a ]
                                     },
            },
            "/RB/RBA/rba_IoSigFsc/EcucModuleDefs",
            $self_ph->getDirDump
        );
    }

}

########################################################################################################################
#
# _getActiveSigNames
#
# return list active Stages create active Stages
#  - each lists must hold unique SpsNames
#
# \param   [0]  Self object
#          [1]  SpsName => $sigName_s
########################################################################################################################
sub _getActiveSigNames
{
    my $self_ph = shift(@_);
    my %count;
    my @Names_a;

    #-------------------------------------------------------------------------------------------
    # - each array hold only unique SpsNames
    # therefore the minimum count is 1 the maximum count is 15
    # some counts results into an inactive signal
    # some counts results into an error
    # hopefully the most results into an active signal

    foreach my $obj_ph ( @{$self_ph->{SigResources}}  ) { $count{ $obj_ph->getSpsName() } += 1; }
    foreach my $obj_ph ( @{$self_ph->{SigParameters}} ) { $count{ $obj_ph->getSpsName() } += 2; }
    foreach my $obj_ph ( @{$self_ph->{SigDios}}       ) { $count{ $obj_ph->getSpsName() } += 4; }
    foreach my $obj_ph ( @{$self_ph->{SigPwms}}       ) { $count{ $obj_ph->getSpsName() } += 8; }

    my $reportinfo = "Overview of all Signal stups (".$self_ph->getName.")\n".Dumper(\%count);

    foreach my $name_s (sort keys %count)
    {
        #---------------------------------------------------------------------------------------
        # OK ( active DIO signal   )    ( active PWM Signal     )
        if ( ($count{$name_s} == 7 ) || ( $count{$name_s} == 11 ) )
        {
            push ( @Names_a , $name_s );
        }

        #---------------------------------------------------------------------------------------
        # ERROR - DIO and PWM use same signal name
        elsif ($count{$name_s} >= 12 )
        {
            exitError("rba_IoExtFscCfgSet::getActiveSigNames : DIO and PWM use same signal name\n".
                      " Signal Name: ".$name_s." -> info_level=".$count{$name_s}."             \n".
                      "                                                                        \n".
                      " -> DIO and PWM must have unique signal names                           \n".
                      "                                                                        \n".
                      " info_level 12 : also no hw config and no parameter available           \n".
                      " info_level 13 : also no sig parameter avaliable                        \n".
                      " info_level 14 : also no hw conf available                              \n".
                      " info_level 15 : DIO and PWM use same signal name                       \n".
                      " -----------------------------------------------------------------------\n".
                      $reportinfo
                     );
        }

        #---------------------------------------------------------------------------------------
        # ERROR incomplete PWM signal
        elsif ($count{$name_s} >= 8 )
        {
            exitError("rba_IoExtFscCfgSet::getActiveSigNames : PWM incomplete                  \n".
                      " Signal Name: ".$name_s." info_level=".$count{$name_s}."                \n".
                      "                                                                        \n".
                      " info_level 8  : also no hw config and no parameter available           \n".
                      " info_level 9  : also no sig parameter avaliable                        \n".
                      " info_level 10 : also no hw conf avaliable                              \n".
                      # info_level 11 -> is the correct PWM
                      " -----------------------------------------------------------------------\n".
                      $reportinfo
                     );
        }

        #---------------------------------------------------------------------------------------
        # ERROR incomplete DIO signal
        elsif ($count{$name_s} >= 4 )
        {
            exitError("rba_IoExtFscCfgSet::getActiveSigNames : DIO incomplete                  \n".
                      " Signal Name: ".$name_s." info_level=".$count{$name_s}."                \n".
                      "                                                                        \n".
                      " info_level 4  : also no hw config and no parameter available           \n".
                      " info_level 5  : also no sig parameter avaliable                        \n".
                      " info_level 6  : also no hw conf avaliable                              \n".
                      # info_level 7  -> is the correct DIO
                      " -----------------------------------------------------------------------\n".
                      $reportinfo
                     );
        }
        elsif ($count{$name_s} == 1 )
        {
            exitError("rba_IoExtFscCfgSet::getActiveSigNames : lonely config of SigResources   \n".
                      "                                                                        \n".
                      " Signal Name: ".$name_s." info_level=".$count{$name_s}."                \n".
                      " -----------------------------------------------------------------------\n".
                      $reportinfo
                     );
        }
        elsif ($count{$name_s} == 2 )
        {
            exitError("rba_IoExtFscCfgSet::getActiveSigNames : lonely config of SigParameters  \n".
                      "                                                                        \n".
                      " Signal Name: ".$name_s." info_level=".$count{$name_s}."                \n".
                      " -----------------------------------------------------------------------\n".
                      $reportinfo
                     );
        }
        else
        {
            # nothing to do : it is only a hw configuration without a signal configuration
            # info_level 3  -> no DIO/PWM / probably later used for stand alone current measurement
        }
    }

    return (@Names_a);
}

########################################################################################################################
#
# simple get methods
#
# \param   [0]  Self object
#
########################################################################################################################
sub getIdx          { return(         $_[0]->{Idx}              ); }
sub setIdx          {                 $_[0]->{Idx} = $_[1];        }
sub getMaxDioIdx    { my $maxIdx = undef;
                      foreach my $obj_ph ( $_[0]->getDios )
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
sub getMaxPwmIdx    { my $maxIdx = undef;
                      foreach my $obj_ph ( $_[0]->getPwms )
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
sub getMaxStageIdx  { my $maxIdx = undef;
                      foreach my $obj_ph ( $_[0]->getStages )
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
sub getMaxAdcIdx  { my $maxIdx = undef;
                      foreach my $obj_ph ( $_[0]->getDevices )
                      {
                          if ( defined $obj_ph->getMaxAdcIdx )
                          {
                              if ( defined $maxIdx )
                              {
                                  if ( $maxIdx < $obj_ph->getMaxAdcIdx )
                                  {    $maxIdx = $obj_ph->getMaxAdcIdx; }
                              }
                              else
                              {
                                  $maxIdx = $obj_ph->getMaxAdcIdx;
                              }
                          }
                      }
                      return($maxIdx );
                    }
sub getMaxGetVarIdx { my $maxIdx = undef;
                      foreach my $obj_ph ( $_[0]->getDevices )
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
sub getMaxDeviceIdx { my $maxIdx = undef;
                      foreach my $obj_ph ( $_[0]->getDevices )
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
# always the active devices
sub getDevices      { return (        @{$_[0]->{Devices}}       ); }
sub getNumDevices   { return ( scalar ( $_[0]->getDevices )     ); }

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

#return only the active dios
sub getPwms         {
                        my @pwms_a = ();
                        # seperate loops to force the PWM-FAST at top of the array
                        foreach my $stg_obj ( $_[0]->getStages )
                        {
                            if ( $stg_obj->getType =~ m/PWM_PRIOHIGH/)
                            {
                                push ( @pwms_a , $stg_obj  );
                            }
                        }
                        foreach my $stg_obj ( $_[0]->getStages )
                        {
                            if ( $stg_obj->getType =~ m/PWM_PRIOLOW/)
                            {
                                push ( @pwms_a , $stg_obj  );
                            }
                        }
                        return( @pwms_a );
                    }
sub getNumPwms      { return(scalar( $_[0]->getPwms ) ); }

sub getNumAdcs      { my $num =  0;
                      foreach my $obj_ph ( $_[0]->getDevices )
                      {
                          if ( defined $obj_ph->getNumAdcs )
                          {
                              $num += $obj_ph->getNumAdcs;
                          }
                      }
                      return($num );
                    }

sub getNumGetVars   { my $num =  0;
                      foreach my $obj_ph ( $_[0]->getDevices )
                      {
                          if ( defined $obj_ph->getNumGetVars )
                          {
                              $num += $obj_ph->getNumGetVars;
                          }
                      }
                      return($num );
                    }

sub getRes          { return(       @{$_[0]->{SigResources}}    ); }
sub getNumRes       { return(scalar(@{$_[0]->{SigResources}})   ); }

sub getPar          { return(       @{$_[0]->{SigParameters}}   ); }
sub getNumPar       { return(scalar(@{$_[0]->{SigParameters}})  ); }

sub getStages       { return(       @{$_[0]->{Stages}}          ); }
sub getNumStages    {
                        my $self_ph = shift(@_);
                        my %PARA_h  = @_;

                        if ( exists($PARA_h{seq}))
                        {
                            # return number of signal with the specific value
                            return( scalar getObjList( $self_ph->{Stages} , "DevChSeq"  , $PARA_h{seq} ),  ,"get Stages  ObjectList with DevChSeq=".$PARA_h{seq}."\n" );
                        }
                        else
                        {
                            return( scalar(@{$self_ph->{Stages}}) );
                        }
                    }

sub getName         { return(         $_[0]->{Name}             ); }
sub getExt          { return(         $_[0]->{Ext}              ); }
sub getModule       { return(         $_[0]->{Module}           ); }
sub getFileRef      { return(         $_[0]->{FileRef}          ); }

sub getDirPtr       { return(         $_[0]->{dirPtr}           ); }
sub getDirScript    { return(         $_[0]->{dirPtr}{script}   ); }
sub getDirSource    { return(         $_[0]->{dirPtr}{source}   ); }
sub getDirHeader    { return(         $_[0]->{dirPtr}{header}   ); }
sub getDirDump      { return(         $_[0]->{dirPtr}{dump}     ); }

sub getGenPtr          { return (     $_[0]->{genPtr}                   ); }
sub getDevErrorDetect  { return (     $_[0]->{genPtr}->{DevErrorDetect} ); }
sub getVersionInfoApi  { return (     $_[0]->{genPtr}->{VersionInfoApi} ); }
sub getDiagApi         { return (     $_[0]->{genPtr}->{DiagApi}        ); }
sub getDioApi          { return (     $_[0]->{genPtr}->{DioApi}         ); }
sub getPwmApi          { return (     $_[0]->{genPtr}->{PwmApi}         ); }
########################################################################################################################
{
  1;
}
