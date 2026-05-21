#! /usr/bin/perl -w
#
########################################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2015. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
########################################################################################################################
#

package rba_IoExtLib_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;

#######################################################################################################################
#
#  Definition of header and end string for generated files in case of disabled configuration
#
#######################################################################################################################


my $rba_IoExtLib_HeaderString_s =
"/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
*/\n";


#----------------------------------------------------------------------------------------------------------------------
# ForwardDevInfo: Pushes configuration data to other modules
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{
    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoExtLib');

    # Check if there are configuration values available
    if( defined $ecuc_ph->{rba_IoExtLib_ConfigSet} )
    {

        # Check if config-container contains mandatory items
        CheckContainer( $ecuc_ph );

        if ( 1 == conf_process::GetBoolean($ecuc_ph->{'rba_IoExtLib_General'}{'rba_IoExtLib_KeepAliveActive'}{content}))
        {
            my $isResetActivated_s = 1;
            if(exists $ecuc_ph->{'rba_IoExtLib_General'}{'rba_IoExtLib_KeepAliveGenerateReset'})
            {
                $isResetActivated_s = conf_process::GetBoolean($ecuc_ph->{'rba_IoExtLib_General'}{'rba_IoExtLib_KeepAliveGenerateReset'}{content});
            }
            if( 1 == $isResetActivated_s )
            {
                #Push to reset module
                conf_process::Push("rba_IoExtLib",["rba_Reset"],
                                   { rba_Reset__KEY   => {content => "rba_Reset"},
                                     rba_Reset_Config => {rba_Reset_Config__KEY => {content => "rba_Reset_Config"},
                                                          rba_Reset_ConfData    =>
                                                          [
                                                            ( {
                                                            rba_Reset_ConfData__KEY => {content => "RBA_RESET_RBA_IOEXTLIB_KEEPALIVE_DRV_ERROR_E"},
                                                            rba_Reset_DemVis        => {content => "RBA_RESET_DEM_2"                 },
                                                            rba_Reset_Desc          => {content => "restart after a KeepAlive drive error"},
                                                            rba_Reset_GrpId         => {content => "RBA_RESET_RBA_IOEXTLIB_KEEPALIVE_E"},
                                                            rba_Reset_HistBufVis    => {content => "true"                            },
                                                            rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"      },
                                                            } ),
                                                            ( {
                                                            rba_Reset_ConfData__KEY => {content => "RBA_RESET_RBA_IOEXTLIB_KEEPALIVE_INI_ERROR_E"},
                                                            rba_Reset_DemVis        => {content => "RBA_RESET_DEM_2"                 },
                                                            rba_Reset_Desc          => {content => "restart after a KeepAlive init error"},
                                                            rba_Reset_GrpId         => {content => "RBA_RESET_RBA_IOEXTLIB_KEEPALIVE_E"},
                                                            rba_Reset_HistBufVis    => {content => "true"                            },
                                                            rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"      },
                                                            } )
                                                          ]
                                                          },
                                   },
                                   "/RB/RBA/rba_Reset/EcucModuleDefs"
                                  );
            }

            #Push to NvM module
            conf_process::Push("rba_IoExtLib",["NvM"],
                               { NvM__KEY   => {content => "NvM"},
                                 NvMBlockDescriptor    => [( {NvMBlockDescriptor__KEY   => {content => "rba_IoExtLib_DrvBlk"},
                                                              NvMBlockCrcType           => {content => "NVM_CRC16"   },
                                                              NvMNvramDeviceId          => {content => "0"           },
                                                              NvMBlockJobPriority       => {content => "1"           },
                                                              NvMBlockManagementType    => {content => "NVM_BLOCK_NATIVE"},
                                                              NvMBlockUseCrc            => {content => "true"        },
                                                              NvMBlockUseSyncMechanism  => {content => "false"       },
                                                              NvMBlockWriteProt         => {content => "false"       },
                                                              NvMCalcRamBlockCrc        => {content => "false"       },
                                                              NvMMaxNumOfReadRetries    => {content => "0"           },
                                                              NvMMaxNumOfWriteRetries   => {content => "0"           },
                                                              NvMNvBlockLength          => {content => "4"           },
                                                              NvMNvBlockNum             => {content => "1"           },
                                                              NvMRbGenRteServicePort    => {content => "false"       },
                                                              NvMResistantToChangedSw   => {content => "false"       },
                                                              NvMRomBlockNum            => {content => "0"           },
                                                              NvMSelectBlockForReadAll  => {content => "false"        },
                                                              NvMSelectBlockForWriteAll => {content => "false"        },
                                                              NvMStaticBlockIDCheck     => {content => "false"       },
                                                              NvMWriteBlockOnce         => {content => "false"       },
                                                              NvMWriteVerification      => {content => "false"       },
                                                              NvMWriteVerificationDataSize  => {content => "0"       },
                                                              }
                                                          ),

                                                          ( {NvMBlockDescriptor__KEY    => {content => "rba_IoExtLib_IniBlk"},
                                                              NvMBlockCrcType           => {content => "NVM_CRC16"   },
                                                              NvMNvramDeviceId          => {content => "0"           },
                                                              NvMBlockJobPriority       => {content => "1"           },
                                                              NvMBlockManagementType    => {content => "NVM_BLOCK_NATIVE"},
                                                              NvMBlockUseCrc            => {content => "true"        },
                                                              NvMBlockUseSyncMechanism  => {content => "false"       },
                                                              NvMBlockWriteProt         => {content => "false"       },
                                                              NvMCalcRamBlockCrc        => {content => "false"       },
                                                              NvMMaxNumOfReadRetries    => {content => "0"           },
                                                              NvMMaxNumOfWriteRetries   => {content => "0"           },
                                                              NvMNvBlockLength          => {content => "4"           },
                                                              NvMNvBlockNum             => {content => "1"           },
                                                              NvMRbGenRteServicePort    => {content => "false"       },
                                                              NvMResistantToChangedSw   => {content => "false"       },
                                                              NvMRomBlockNum            => {content => "0"           },
                                                              NvMSelectBlockForReadAll  => {content => "false"        },
                                                              NvMSelectBlockForWriteAll => {content => "false"        },
                                                              NvMStaticBlockIDCheck     => {content => "false"       },
                                                              NvMWriteBlockOnce         => {content => "false"       },
                                                              NvMWriteVerification      => {content => "false"       },
                                                              NvMWriteVerificationDataSize  => {content => "0"       },
                                                              }
                                                                  )
                                                          ]
                               },
                               "/AUTOSAR_NvM/EcucModuleDefs"
                               );
        }


        #Push to Dem module
        # Check if Dem KeepAlive function callback should be forwarded
        if ( 1 == conf_process::GetBoolean($ecuc_ph->{'rba_IoExtLib_General'}{'rba_IoExtLib_DemCallbackForward'}{content}))
        {
          # Forward KeepAlive clallback function name to Dem
          conf_process::Push
          (
            'rba_IoExtLib',
             ['Dem'],
             {
               'Dem__KEY'      => {'content' => 'Dem'},
               'DemGeneral'    =>
               {
                 'DemGeneral__KEY' => {'content' => 'DemGeneral'},
                 'DemHeaderFileInclusion' => {'content' => 'rba_IoExtLib.h'},

                 'DemDataElementClass' =>
                 [(
                   {
                     'DemDataElementClass__KEY'=> {'content' => 'DemDataElementClass_rba_IoExtLib_Drv'},
                     'DemExternalCSDataElementClass' =>
                     {
                       'DemExternalCSDataElementClass__KEY' => {'content' => 'DemExternalCSDataElementClass_rba_IoExtLib_Drv'},
                       'DemDataElementDataSize' => {'content' => '4'},
                       'DemDataElementReadFnc' => {'content' => 'rba_IoExtLib_KeepAlive_ReadDem_Drv'},
                       'DemDataElementUsePort' => {'content' => 'false'}
                     }
                   }
                 ),
                 (
                   {
                     'DemDataElementClass__KEY'=> {'content' => 'DemDataElementClass_rba_IoExtLib_Ini'},
                     'DemExternalCSDataElementClass' =>
                     {
                       'DemExternalCSDataElementClass__KEY' => {'content' => 'DemExternalCSDataElementClass_rba_IoExtLib_Ini'},
                       'DemDataElementDataSize' => {'content' => '4'},
                       'DemDataElementReadFnc' => {'content' => 'rba_IoExtLib_KeepAlive_ReadDem_Ini'},
                       'DemDataElementUsePort' => {'content' => 'false'}
                     }
                   }
                 )]
               }
             },
             '/AUTOSAR_Dem/EcucModuleDefs'
          );
        }


        # Check if the dynamic creation of DemEvent RBA_IOEXTLIB_KEEPALIVE_INI is enabled
        if (exists($ecuc_ph->{'rba_IoExtLib_DemEventParameter'}) &&
            $ecuc_ph->{'rba_IoExtLib_DemEventParameter'}->{'rba_IoExtLib_DynCreate_RBA_IOEXTLIB_KEEPALIVE_INI'}->{'content'} eq 'Standard')
        {
            # Create a Dem event and push it to Dem
            conf_process::Push
            (
                'rba_IoExtLib',
                ['Dem'],
                {
                    'Dem__KEY'      => {'content' => 'Dem'},
                    'DemConfigSet'  =>
                    {
                        'DemConfigSet__KEY' => {'content' => 'DemConfigSet'},
                        'DemEventParameter' =>
                        {
                            'DemEventParameter__KEY' => {'content' => 'RBA_IOEXTLIB_KEEPALIVE_INI'},
                            'DemEventDescription'    => {'content' => 'KeepAlive error during initialisation phase at an external device'},
                            'DemEventKind'           => {'content' => 'DEM_EVENT_KIND_BSW'},
                            'DemEventClass'          =>
                            {
                                'DemEventClass__KEY'        => {'content' => 'DemEventClass'},
                                'DemEventOBDReadinessGroup' => {'content' => 'DEM_OBD_RDY_CMPRCMPT'},
                                'DemEventSignificance'      => {'content' => 'DEM_EVENT_SIGNIFICANCE_FAULT'},
                                'DemDebounceAlgorithmClass' =>
                                {
                                    'DemDebounceAlgorithmClass__KEY' => {'content' => 'DemDebounceAlgorithmClass'},
                                    'DemDebounceMonitorInternal' =>
                                    {
                                        'DemDebounceMonitorInternal__KEY' => {'content' => 'DemDebounceMonitorInternal'},
                                        'DemCallbackGetFDC' =>
                                        {
                                            'DemCallbackGetFDC__KEY' => {'content' => 'DemCallbackGetFDC'},
                                            'DemGeneralCallbackGetFDCFncUsed' =>  {'content' => 'true'}
                                        }
                                    }
                                }
                            },
                            'DemEventClassRB'        =>
                            {
                                'DemEventClassRB__KEY' => {'content' => 'DemEventClassRB'},
                                'DemShiftView'         => {'content' => 'rba_IoExtLib'}
                            },
                            'DemRbDoc'               =>
                            {
                                'DemRbDoc__KEY'            => {'content' => 'DemRbDoc'},
                                'DemRbDocFailedCriteria'   => {'content' => '<ADD-INFO-5><P><L-1 L="EN">When any peripheral monitoring function reports an error.</L-1></P></ADD-INFO-5>'},
                                'DemRbDocFailedDebouncing' => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},
                                'DemRbDocFaultReaction'    => {'content' => '<ADD-INFO-5><P><L-1 L="EN">ECU reset, if failure is detected the first time during a driving cycle.</L-1></P></ADD-INFO-5>'},
                                'DemRbDocPassedCriteria'   => {'content' => '<ADD-INFO-5><P><L-1 L="EN">When no peripheral monitoring function reports an error.</L-1></P></ADD-INFO-5>'},
                                'DemRbDocPassedDebouncing' => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},
                                'DemRbDocTestPrecondition' => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},
                                'DemRbFDoc' =>
                                {
                                    'DemRbFDoc__KEY'                               => {'content' => 'DemRbFDoc_rba_IoExtLib'},
                                    'DemRbFDocApplObdLaw'                          => {'content' => 'e13_CCR_P_1968_2'},
                                    'DemRbFDocApplObdLawSection'                   => {'content' => '(e)(15)'},
                                    'DemRbFDocFailedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">When any peripheral monitoring function reports an error.</L-5></VERBATIM></COND-INFO>?>'},
                                    'DemRbFDocFailedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                                    'DemRbFDocPassedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">When no peripheral monitoring function reports an error.</L-5></VERBATIM></COND-INFO>?>'},
                                    'DemRbFDocPassedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                                    'DemRbFDocMonitoredComponentOther'             => {'content' => 'Peripheral devices'},
                                    'DemRbFDocMonitoringDeactivation'              => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                                    'DemRbFDocMonitoringFrequency'                 => {'content' => 'once_per_driving_cycle'},
                                    'DemRbFDocMonitoringStrategyComprehensiveComp' => {'content' => 'Output_Functional'},
                                    'DemRbFDocMonitoringStrategyOther'             => {'content' => 'Comparing expected value with received value'},
                                    'DemRbFDocTestPrecondition'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                                    'DemRbFDocMonitoredComponent'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/other_component'},
                                    'DemRbFDocMonitoringStrategy'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/other_strategy'}
                                }
                            }
                        }
                    }
                },
                '/AUTOSAR_Dem/EcucModuleDefs'
            );

        }


        # Check if the dynamic creation of DemEvent RBA_IOEXTLIB_KEEPALIVE_DRV is enabled
        if (exists($ecuc_ph->{'rba_IoExtLib_DemEventParameter'}) &&
            $ecuc_ph->{'rba_IoExtLib_DemEventParameter'}->{'rba_IoExtLib_DynCreate_RBA_IOEXTLIB_KEEPALIVE_DRV'}->{'content'} eq 'Standard')
        {
            # Create a Dem event and push it to Dem
            conf_process::Push
            (
                'rba_IoExtLib',
                ['Dem'],
                {
                    'Dem__KEY'      => {'content' => 'Dem'},
                    'DemConfigSet'  =>
                    {
                        'DemConfigSet__KEY' => {'content' => 'DemConfigSet'},
                        'DemEventParameter' =>
                        {
                            'DemEventParameter__KEY' => {'content' => 'RBA_IOEXTLIB_KEEPALIVE_DRV'},
                            'DemEventDescription'    => {'content' => 'KeepAlive error during runtime at an external device'},
                            'DemEventKind'           => {'content' => 'DEM_EVENT_KIND_BSW'},
                            'DemEventClass'          =>
                            {
                                'DemEventClass__KEY'        => {'content' => 'DemEventClass'},
                                'DemEventOBDReadinessGroup' => {'content' => 'DEM_OBD_RDY_CMPRCMPT'},
                                'DemEventSignificance'      => {'content' => 'DEM_EVENT_SIGNIFICANCE_FAULT'},
                                'DemDebounceAlgorithmClass' =>
                                {
                                    'DemDebounceAlgorithmClass__KEY' => {'content' => 'DemDebounceAlgorithmClass'},
                                    'DemDebounceMonitorInternal' =>
                                    {
                                        'DemDebounceMonitorInternal__KEY' => {'content' => 'DemDebounceMonitorInternal'},
                                        'DemCallbackGetFDC' =>
                                        {
                                            'DemCallbackGetFDC__KEY' => {'content' => 'DemCallbackGetFDC'},
                                            'DemGeneralCallbackGetFDCFncUsed' =>  {'content' => 'true'}
                                        }
                                    }
                                }
                            },
                            'DemEventClassRB'        =>
                            {
                                'DemEventClassRB__KEY' => {'content' => 'DemEventClassRB'},
                                'DemShiftView'         => {'content' => 'rba_IoExtLib'}
                            },
                            'DemRbDoc'               =>
                            {
                                'DemRbDoc__KEY'            => {'content' => 'DemRbDoc'},
                                'DemRbDocFailedCriteria'   => {'content' => '<ADD-INFO-5><P><L-1 L="EN">When any peripheral monitoring function reports an error.</L-1></P></ADD-INFO-5>'},
                                'DemRbDocFailedDebouncing' => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},
                                'DemRbDocFaultReaction'    => {'content' => '<ADD-INFO-5><P><L-1 L="EN">ECU reset, if failure is detected the first time during a driving cycle.</L-1></P></ADD-INFO-5>'},
                                'DemRbDocPassedCriteria'   => {'content' => '<ADD-INFO-5><P><L-1 L="EN">When no peripheral monitoring function reports an error.</L-1></P></ADD-INFO-5>'},
                                'DemRbDocPassedDebouncing' => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},
                                'DemRbDocTestPrecondition' => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},
                                'DemRbFDoc' =>
                                {
                                    'DemRbFDoc__KEY'                               => {'content' => 'DemRbFDoc_rba_IoExtLib'},
                                    'DemRbFDocApplObdLaw'                          => {'content' => 'e13_CCR_P_1968_2'},
                                    'DemRbFDocApplObdLawSection'                   => {'content' => '(e)(15)'},
                                    'DemRbFDocFailedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">When any peripheral monitoring function reports an error.</L-5></VERBATIM></COND-INFO>?>'},
                                    'DemRbFDocFailedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                                    'DemRbFDocPassedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">When no peripheral monitoring function reports an error.</L-5></VERBATIM></COND-INFO>?>'},
                                    'DemRbFDocPassedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                                    'DemRbFDocMonitoredComponentOther'             => {'content' => 'Peripheral devices'},
                                    'DemRbFDocMonitoringDeactivation'              => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                                    'DemRbFDocMonitoringFrequency'                 => {'content' => 'continuous'},
                                    'DemRbFDocMonitoringStrategyComprehensiveComp' => {'content' => 'Output_Functional'},
                                    'DemRbFDocMonitoringStrategyOther'             => {'content' => 'Comparing expected value with received value'},
                                    'DemRbFDocTestPrecondition'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                                    'DemRbFDocMonitoredComponent'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/other_component'},
                                    'DemRbFDocMonitoringStrategy'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/other_strategy'}
                                }
                            }
                        }
                    }
                },
                '/AUTOSAR_Dem/EcucModuleDefs'
            );

        }

    }
}

#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate
{

    #....................................................................................................................
    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoExtLib');
    my $cfg_init_ph = {};
    my $genfiles_ph = {};

    #....................................................................................................................
    # Get directories from BCT
    $cfg_init_ph->{PATH_PBCFG_C}   = $_[1][0];
    $cfg_init_ph->{PATH_CFG_H}     = $_[1][1];
    $cfg_init_ph->{PATH_PBCFG_H}   = $_[1][1];
    $cfg_init_ph->{PATH_TEST_H}    = $_[1][1];
    $cfg_init_ph->{PATH_REPORT}    = $_[1][6];
    $cfg_init_ph->{PATH_DUMPS}     = $_[1][7];
    $cfg_init_ph->{PATH_MYSELF}    = $_[2];

    #....................................................................................................................
    # Names, content and templates for files to generate
    $genfiles_ph->{CFG_H}   = {CONTENT => "", PATH => $cfg_init_ph->{PATH_CFG_H},   FILENAME => 'rba_IoExtLib_Cfg.h',
                               TEMPLATE => 'rba_IoExtLib_Cfg.ht'};
    $genfiles_ph->{PBCFG_H} = {CONTENT => "", PATH => $cfg_init_ph->{PATH_PBCFG_H}, FILENAME => 'rba_IoExtLib_PBcfg.h',
                               TEMPLATE => 'rba_IoExtLib_PBcfg.ht'};
    $genfiles_ph->{PBCFG_C} = {CONTENT => "", PATH => $cfg_init_ph->{PATH_PBCFG_C}, FILENAME => 'rba_IoExtLib_PBcfg.c',
                               TEMPLATE => 'rba_IoExtLib_PBcfg.ct'};
    $genfiles_ph->{TEST_H}  = {CONTENT => "", PATH => $cfg_init_ph->{PATH_TEST_H},  FILENAME => 'TestCd_rba_IoExtLib_Cfg.h',
                               TEMPLATE => ''};
    $genfiles_ph->{REPORT}  = {CONTENT => "", PATH => $cfg_init_ph->{PATH_REPORT},  FILENAME => 'rba_IoExtLib_Report.txt',
                               TEMPLATE => ''};

    #....................................................................................................................
    # Create initial log entry
    conf_process::Log("Starting action \"rba_IoExtLib_Generate\".");

    #....................................................................................................................
    # get list with unique config-sets
    my $ecucUniqueList_ph = conf_process::GetPbDataSetUniqueList( $ecuc_ph->{rba_IoExtLib_ConfigSet} );
    my $ecucReduced_ph    = ShrinkHash($ecuc_ph, "rba_IoExtLib_ConfigSet", $ecucUniqueList_ph );

    #....................................................................................................................
    # dump input hash and unique list of data config sets
    my $hashStr_s    = "# ". "-" x 100 ."\n" ;
    $hashStr_s      .= "\$configHash_h{\'" . 'rba_IoExtLib' ."\'} =\n";
    my $dump_s      .= Dumper( $ecuc_ph );
    $dump_s          =~ s/\$VAR\d+.* =.* \{/{/;
    $dump_s          =~ s/[ ]*\}\;/\}\;/;
    $hashStr_s      .= $dump_s;
    $hashStr_s      .= "\n\n";

    my $uniqueList_s = "# ". "-" x 100 ."\n" ;
    $uniqueList_s   .= Dumper( $ecucUniqueList_ph );
    $uniqueList_s    =~ s/\$VAR\d+/\$ecucUniqueList_ph/;
    $uniqueList_s    =~ s/[ ]*\}\;/\}\;/;
    $uniqueList_s   .= "\n\n";

    my $hashStrReduced_s    = "# ". "-" x 100 ."\n" ;
    $hashStrReduced_s      .= "\$reducedConfigHash_h{\'" . 'rba_IoExtLib' ."\'} =\n";
    my $dumpReduced_s      .= Dumper( $ecucReduced_ph );
    $dumpReduced_s          =~ s/\$VAR\d+.* =.* \{/{/;
    $dumpReduced_s          =~ s/[ ]*\}\;/\}\;/;
    $hashStrReduced_s      .= $dumpReduced_s;
    $hashStrReduced_s      .= "\n\n";

    conf_process::GenerateFile( $cfg_init_ph->{PATH_DUMPS}.'rba_IoExtLib_Input.txt',
                                $hashStr_s.$uniqueList_s.$hashStrReduced_s );

    #....................................................................................................................
    my $general_defines_s = "";

    # Check if there are configuration values available
    if(! defined $ecucReduced_ph->{rba_IoExtLib_ConfigSet})
    {

          # Include protection for H-Files
        my $emptyPbCfgH_s    = $rba_IoExtLib_HeaderString_s;
        $emptyPbCfgH_s   .= "#ifndef RBA_IOEXTLIB_PBCFG_H\n";
        $emptyPbCfgH_s   .= "#define RBA_IOEXTLIB_PBCFG_H\n\n";
        $emptyPbCfgH_s   .= "\n\n/* rba_IoExtLib inactive */\n\n";
        $emptyPbCfgH_s   .= "#endif\n";

        my $emptyCfgH_s    = $rba_IoExtLib_HeaderString_s;
        $emptyCfgH_s   .= "#ifndef RBA_IOEXTLIB_CFG_H\n";
        $emptyCfgH_s   .= "#define RBA_IOEXTLIB_CFG_H\n\n";
        $emptyCfgH_s   .= "\n\n/* rba_IoExtLib inactive */\n\n";
        $emptyCfgH_s   .= "#endif\n";

        my $emptyTestCdCfgH_s  = $rba_IoExtLib_HeaderString_s;
        $emptyTestCdCfgH_s     .= "#ifndef TESTCD_RBA_IOEXTLIB_CFG_H\n";
        $emptyTestCdCfgH_s     .= "#define TESTCD_RBA_IOEXTLIB_CFG_H\n\n";
        $emptyTestCdCfgH_s     .= "\n\n/* rba_IoExtLib inactive */\n\n";
        $emptyTestCdCfgH_s     .= "#endif\n";

        # No configset available -> set module to inactive
        $genfiles_ph->{REPORT}{CONTENT} .= "rba_IoExtLib deactivated\n";
        $genfiles_ph->{PBCFG_C}{CONTENT} = "\n\n/* rba_IoExtLib inactive */\n";
        $genfiles_ph->{CFG_H}{CONTENT}   = $emptyCfgH_s;
        $genfiles_ph->{PBCFG_H}{CONTENT} = $emptyPbCfgH_s;
        $genfiles_ph->{TEST_H}{CONTENT}  = $emptyTestCdCfgH_s;

        # Generate files
        foreach my $fileType_s (keys %$genfiles_ph)
        {
            conf_process::GenerateFile($genfiles_ph->{$fileType_s}{PATH}.$genfiles_ph->{$fileType_s}{FILENAME},
                                       $genfiles_ph->{$fileType_s}{CONTENT});
        }
    }
    else
    {
        CheckContainer($ecucReduced_ph);

        # Load the template files
        foreach my $fileType_s (keys %$genfiles_ph)
        {
            if($genfiles_ph->{$fileType_s}{TEMPLATE} ne '')
            {
              $genfiles_ph->{REPORT}{CONTENT} .= "Loaded template file \"$genfiles_ph->{$fileType_s}{TEMPLATE}\".\n";
              $genfiles_ph->{$fileType_s}{CONTENT} = conf_process::GetFileContent('rba_IoExtLib',
                                                   $cfg_init_ph->{PATH_MYSELF} . $genfiles_ph->{$fileType_s}{TEMPLATE});
            }
        }

        $genfiles_ph->{REPORT}{CONTENT} .= "\n";

        # Generate define for DEV_ERROR_DETECT
        if ( 1 == conf_process::GetBoolean($ecucReduced_ph->{'rba_IoExtLib_General'}{'rba_IoExtLib_DevErrorDetect'}{content}))
        {
            $genfiles_ph->{REPORT}{CONTENT} .= "Development error detection is switched ON.\n";
            $general_defines_s .= sprintf("#define %-50s %s\n",'RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT','STD_ON');
        }
        else
        {
            $genfiles_ph->{REPORT}{CONTENT} .= "Development error detection is switched OFF.\n";
            $general_defines_s .= sprintf("#define %-50s %s\n",'RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT','STD_OFF');
        }

        # Generate define for VERSION_INFO_API
        if ( 1 == conf_process::GetBoolean($ecucReduced_ph->{'rba_IoExtLib_General'}{'rba_IoExtLib_VersionInfoApi'}{content}))
        {
            $genfiles_ph->{REPORT}{CONTENT} .= "Version info API is switched ON.\n";
            $general_defines_s .= sprintf("#define %-50s %s\n",'RBA_IOEXTLIB_CFG_VERSION_INFO_API','STD_ON');
        }
        else
        {
            $genfiles_ph->{REPORT}{CONTENT} .= "Version info API is switched OFF.\n";
            $general_defines_s .= sprintf("#define %-50s %s\n",'RBA_IOEXTLIB_CFG_VERSION_INFO_API','STD_OFF');
        }

        $genfiles_ph->{REPORT}{CONTENT} .= "\n";


        #---------------------------------------------------------------------------------------------------------------
        # PB generation for EcuM
        #---------------------------------------------------------------------------------------------------------------

        my $ConfigSetsEcuMc_s = "";
        my $ConfigSetEnum_s = "";
        my $ConfigSetsEcuMh_s = "typedef enum\n{\n";
        my $ConfigSetCounter_s = 0;

        foreach my $configs_ph (sort { $a->{rba_IoExtLib_ConfigSet__KEY}{content} cmp $b->{rba_IoExtLib_ConfigSet__KEY}{content} } @{$ecucReduced_ph->{'rba_IoExtLib_ConfigSet'}})
        {
            my $configSetName_s = $configs_ph->{'rba_IoExtLib_ConfigSet__KEY'}{content};

            if ($ConfigSetCounter_s != 0)
            {
                $ConfigSetsEcuMh_s .= ",\n";
            }

            $ConfigSetsEcuMc_s .= "const rba_IoExtLib_ConfigType $configSetName_s = $configSetName_s" . "_en;\n";
            $ConfigSetsEcuMh_s .= "    $configSetName_s" . "_en = $ConfigSetCounter_s";
            $ConfigSetEnum_s .= "extern const rba_IoExtLib_ConfigType $configSetName_s;\n";

            $ConfigSetCounter_s++;
        }

        $ConfigSetsEcuMh_s .= "\n} rba_IoExtLib_ConfigType;\n\n";

        $ConfigSetsEcuMh_s .= sprintf("#define %-50s %s\n",'RBA_IOEXTLIB_CONFIGSETS',"$ConfigSetCounter_s");

        #---------------------------------------------------------------------------------------------------------------
        # Postbuild selection index according to AUTOSAR V 4.2.1
        #---------------------------------------------------------------------------------------------------------------
        my $cfgIdxMappingARComp_s;
        if(1 == $ConfigSetCounter_s)
        {
            my $configSetName_s =  @{$ecuc_ph->{'rba_IoExtLib_ConfigSet'}}[0]->{'rba_IoExtLib_ConfigSet__KEY'}{content};

            $cfgIdxMappingARComp_s .= sprintf( "#define %-70s %s\n", "rba_IoExtLib_Config", $configSetName_s);
        }
        else
        {
            foreach my $configs_ph (sort { $a->{rba_IoExtLib_ConfigSet__KEY}{content} cmp
                     $b->{rba_IoExtLib_ConfigSet__KEY}{content} } @{$ecuc_ph->{'rba_IoExtLib_ConfigSet'}})
            {
                my $configSetName_s = $configs_ph->{'rba_IoExtLib_ConfigSet__KEY'}{content};
                my $configSetNameExt_s = GetPostBuildConfigNameExt($configSetName_s);

                $cfgIdxMappingARComp_s .= sprintf( "#define %-70s %s\n", "rba_IoExtLib_Config".$configSetNameExt_s, $configSetName_s);
            }
        }


        #---------------------------------------------------------------------------------------------------------------
        # Generate index-mapping for identical config-sets
        #---------------------------------------------------------------------------------------------------------------
        my $indexMappingReport_s = "";
        $indexMappingReport_s .= "#" x 100 ."\n" ;
        $indexMappingReport_s .= "#    mapping for identical config-sets\n" ;
        $indexMappingReport_s .= "#" x 100 ."\n" ;
        $indexMappingReport_s .= "\n" ;

        my $cfgSetIndexMapping_s  = '';
        foreach my $nameConfigSet_s ( sort( keys( %{$ecucUniqueList_ph}) ) )
        {
            foreach my $currSubSet_s ( sort( @{$ecucUniqueList_ph ->{$nameConfigSet_s}} ) )
            {
                $cfgSetIndexMapping_s .= sprintf( "#define %-70s %s\n", ${currSubSet_s}, $nameConfigSet_s );
                $indexMappingReport_s .= ${currSubSet_s}."\n" ;
            }
            $indexMappingReport_s .= '---> mapped to '.$nameConfigSet_s."\n\n" ;
        }
        if( length( $cfgSetIndexMapping_s ) == 0 )
        {
            $cfgSetIndexMapping_s  = "/* --> no identical config-sets */\n";
            $indexMappingReport_s .= $cfgSetIndexMapping_s;
        }
        $indexMappingReport_s .= "\n\n" ;
        $genfiles_ph->{REPORT}{CONTENT} .= $indexMappingReport_s;

        #---------------------------------------------------------------------------------------------------------------
        # Process KeepAlive and Timer
        #---------------------------------------------------------------------------------------------------------------

        # Call ProcessKeepAlive Function
        require $cfg_init_ph->{PATH_MYSELF} . "rba_IoExtLib_KeepAlive.pm";
        rba_IoExtLib_KeepAlive::ProcessKeepAlive($genfiles_ph, $ecucReduced_ph);

        # Call ProcessTimer Function
        require $cfg_init_ph->{PATH_MYSELF} . "rba_IoExtLib_Timer.pm";
        rba_IoExtLib_Timer::ProcessTimer($genfiles_ph, $ecucReduced_ph);


        #---------------------------------------------------------------------------------------------------------------
        # Process TestedFlags
        #---------------------------------------------------------------------------------------------------------------

        # Call TestedFlags Function
        require $cfg_init_ph->{PATH_MYSELF} . "rba_IoExtLib_TestedFlags.pm";
        rba_IoExtLib_TestedFlags::ProcessTestedFlags( $genfiles_ph, $ecucReduced_ph );


        #---------------------------------------------------------------------------------------------------------------
        # General stuff
        #---------------------------------------------------------------------------------------------------------------

        # Replace placeholders with content
        $genfiles_ph->{CFG_H}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_GENERAL_DEFINES\/>/$general_defines_s/g;
        $genfiles_ph->{PBCFG_H}{CONTENT} =~ s/<\/RBA_IOEXTLIB_GENERAL_DEFINES\/>/$general_defines_s/g;
        $genfiles_ph->{PBCFG_H}{CONTENT} =~ s/<\/RBA_IOEXTLIB_GENERAL_CONFIGSETS\/>/$ConfigSetEnum_s/g;
        $genfiles_ph->{PBCFG_H}{CONTENT} =~ s/<\/RBA_IOEXTLIB_INDEX_MAP_FOR_IDENTICAL_CFGS\/>\n/$cfgSetIndexMapping_s/g;
        $genfiles_ph->{PBCFG_H}{CONTENT} =~ s/<\/RBA_IOEXTLIB_INDEX_MAP_AR421_CFGS\/>\n/$cfgIdxMappingARComp_s/g;

        $genfiles_ph->{PBCFG_C}{CONTENT} =~ s/<\/RBA_IOEXTLIB_ECUMCONFIG\/>/$ConfigSetsEcuMc_s/g;
        $genfiles_ph->{PBCFG_H}{CONTENT} =~ s/<\/RBA_IOEXTLIB_PBCONFIGHEADER\/>/$ConfigSetsEcuMh_s/g;

        # Generate files
        foreach my $fileType_s (keys %$genfiles_ph)
        {
            conf_process::GenerateFile($genfiles_ph->{$fileType_s}{PATH}.$genfiles_ph->{$fileType_s}{FILENAME},
                                       $genfiles_ph->{$fileType_s}{CONTENT});
        }

        conf_process::Log('File generation finished.');
    }
}



#**********************************************************************************************************************
# Helper methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
#
#  Function  ShrinkHash
#  This function Shrink a config hash.
#  The input parameter config hash is shrinked to necessary data sets only
#  Identical data sets are deleted and a list of data set names with same content is generated as return value
#
#  Function is a reuse without any modification from rba_IoExtCj135_Library.pm
#  (SHA1: 9da92db4546b7d4bea58190fc0f9b4c54fa9a642)
#
# Parameters:
# $_[0]: config hash reference (used as modified return value also)
# $_[1]: config set name
# $_[2]: unique Data set names List
#
# return value: shrinked config hash
#
#----------------------------------------------------------------------------------------------------------------------

sub ShrinkHash
{
  my $ecuc_s        = $_[0];  # config hash reference
  my $configSet_s   = $_[1];  # config set name
  my $uniqueList_s  = $_[2];  # sub set list
  my $retVal_s      = ();
  my $ecucMerged_s  = ();     # merged config hash (return value)

  # pre-fill hash with global values like the General-Section
  foreach my $currentConfigHash_s (keys %{$ecuc_s})
  {
    # check if current config hash key is a global key
    if($currentConfigHash_s ne $configSet_s)
    {
      if(ref $ecuc_s->{$currentConfigHash_s} eq 'HASH')
      {
        # add this global key to the merged hash copy
        $ecucMerged_s->{$currentConfigHash_s} = \%{$ecuc_s->{$currentConfigHash_s}};
      }
      else
      {
        # if ref is no HASH than it has to be an ARRAY
        # add this global key to the merged hash copy
        $ecucMerged_s->{$currentConfigHash_s} = \@{$ecuc_s->{$currentConfigHash_s}};
      }
    }
  }

  # loop over config set and copy the hash values based on merged data set naming list
  foreach my $currentConfigSet_s (@{$ecuc_s->{$configSet_s}})
  {
    # check if data set name is in merged list
    if(exists($uniqueList_s->{$currentConfigSet_s->{$configSet_s."__KEY"}{content}}))
    {
      # push data set to new Perl hash reference
      push(@{$ecucMerged_s->{$configSet_s}},$currentConfigSet_s);
    }
  }
  return $ecucMerged_s;
}

#----------------------------------------------------------------------------------------------------------------------
# CheckContainer: Check if container are present
#----------------------------------------------------------------------------------------------------------------------
sub CheckContainer
{
    my $ecuc_ph = $_[0];

    # Check if container exists
    if(!(exists $ecuc_ph->{'rba_IoExtLib_General'}))
    {
        conf_process::Exit( "# ERROR (rba_IoExtLib_Generate)                           \n". ### error
                            "#                                                         \n". ### error
                            "# ARXML Container 'rba_IoExtLib\_General' missing         \n" ### error
                           );
    }

    # Check if ARXML parameter rba_IoExtLib_DevErrorDetect is present
    if(!(exists $ecuc_ph->{'rba_IoExtLib_General'}{'rba_IoExtLib_DevErrorDetect'}))
    {
        conf_process::Exit( "# ERROR (rba_IoExtLib_Generate)                           \n". ### error
                            "#                                                         \n". ### error
                            "# ARXML Parameter 'rba_IoExtLib\_DevErrorDetect' missing  \n" ### error
                           );
    }

    # Check if ARXML parameter rba_IoExtLib_KeepAliveActive is present
    if(!(exists $ecuc_ph->{'rba_IoExtLib_General'}{'rba_IoExtLib_KeepAliveActive'}))
    {
        conf_process::Exit( "# ERROR (rba_IoExtLib_Generate)                           \n". ### error
                            "#                                                         \n". ### error
                            "# ARXML Parameter 'rba_IoExtLib\_KeepAliveActive' missing \n" ### error
                           );
    }

    # Check if ARXML parameter rba_IoExtLib_VersionInfoApi is present
    if(!(exists $ecuc_ph->{'rba_IoExtLib_General'}{'rba_IoExtLib_VersionInfoApi'}))
    {
        conf_process::Exit( "# ERROR (rba_IoExtLib_Generate)                           \n". ### error
                            "#                                                         \n". ### error
                            "# ARXML Parameter 'rba_IoExtLib\_VersionInfoApi' missing  \n" ### error
                           );
    }

    # Check if container exists
    foreach my $configSet_s (@{$ecuc_ph->{'rba_IoExtLib_ConfigSet'}})
    {
        # Check if Timer container exists
        if(!(exists $configSet_s->{'rba_IoExtLib_Timer'}))
        {
            my $warning_s = "WARNING (rba_IoExtLib_Generate): No configuration for timer in configuration set";
            $warning_s .= " $configSet_s->{'rba_IoExtLib_ConfigSet__KEY'}{content} found. APIs are just dummys.";
            conf_process::Log("$warning_s");
        }

        # Check if KeepAlive container exists
        if(!(exists $configSet_s->{'rba_IoExtLib_KeepAlive'}))
        {
            my $warning_s = "WARNING (rba_IoExtLib_Generate): No configuration for KeepAlive in configuration set";
            $warning_s .= " $configSet_s->{'rba_IoExtLib_ConfigSet__KEY'}{content} found. APIs are just dummys.";
            conf_process::Log("$warning_s");
        }
    }
}

#######################################################################################################################
# GetPostBuildConfigNameExt: Extracts the extension name from the post build configuration set's name.
#
# Parameters:
# $_[0]: post build dataset name [IN]
#
# Example:
# Input:   "IoExtLib_Config_4cyl"
# Returns: "_4cyl"
#######################################################################################################################
sub GetPostBuildConfigNameExt
{

    my $CfgName_s     = $_[0];
    my $CfgNameExt_s  = "";

    if($CfgName_s =~ /^rba_IoExtLib_ConfigSet$/)
    {
      $CfgNameExt_s = "";
    }
    elsif ( $CfgName_s =~ /^rba_IoExtLib_ConfigSet(_.+)$/ )
    {
      $CfgNameExt_s = $1;
    }
    else
    {
      conf_process::Exit("# ERROR rba_IoExtLib : not a valid PostBuild configuration name\n".
                         "#                                                                   \n".
                         "# $CfgName_s is not a valid PostBuild configuration name!           \n".
                         "#                                                                   \n".
                         "# Valid names are: rba_IoExtLib_ConfigSet or                       \n".
                         "# rba_IoExtLib_ConfigSet_<PostbuildName>                           \n"
                         );
    }


  return $CfgNameExt_s;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------
{
    1;
}
