#!/tools/perl/5004/bin/perl  -w
#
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
#  C O R E
#
####################################################################################################



package dsmbas_xdi_process;
require Exporter;

@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);

use strict;

#global variables
my $gen_dumps_target;   # directory for dumps
my $errMsg_s = "";      # store all error messages and print them togehter at end of execution
my %XDI_h;              # hash for the DSM_XDI information
my %DSM_h;              # hash to push information to DSM-Module


################################################################################
# data for input checks

my %checkElementName_h = (
                          'DFC'   => {
                                      'PREFIX' => 'DFC_'
                                     },
                          'DFP'   => {
                                      'PREFIX' => 'DFP_'
                                     },
                          'DSQ'   => {
                                      'PREFIX' => 'DSQ_'
                                     },
                          'FID'   => {
                                      'PREFIX' => 'FI[D|d]_'
                                     },
                          'DTR'   => {
                                      'PREFIX' => 'DTR_'
                                     },
                          'DTRG'  => {
                                      'PREFIX' => 'DTRG_'
                                     }
                         );

my %checkSelection_h = (
                        'DSM_XDI_DFC_DEB_METHOD' =>
                        {
                                'TIME_IN_ROW'         => '',
                                'EVENT_IN_ROW'        => '',
                                'TIME_UP_DOWN'        => '',
                                'EVENT_UP_DOWN'       => '',
                                'TIME_UP_DOWN_SMALL'  => '',
                                'EVENT_UP_DOWN_SMALL' => '',
                                'TIME_IN_ROW_SMALL'   => '',
                                'EVENT_IN_ROW_SMALL'  => '',
                                'NO_DEBOUNCE'         => '',
                                'NATIVE'              => ''
                        },
                        'DSM_XDI_DFC_READY_GRP' =>
                        {
                                'Misf'       => '',
                                'FlSys'      => '',
                                'ComprCmpnt' => '',
                                'Cat'        => '',
                                'HtCat'      => '',
                                'EvpSys'     => '',
                                'SecAirSys'  => '',
                                'AC'         => '',
                                'O2Sens'     => '',
                                'O2SensHt'   => '',
                                'EGR'        => '',
                                'HCCat'      => '',
                                'NOxCat'     => '',
                                'BP'         => '',
                                'EGSens'     => '',
                                'PMFlt'      => '',
                                'None'       => '',
                                'FlSys_NonCont' => '' # this is not a readyness group but a valid value.
                        },
                        'DSM_XDI_FID_INHIBITED_BY_DFC_LIMIT' =>
                        {
                                'Def25_Deb0'             => '',# inhibit limit Def25_deb0 is disabled when DINH_DEF25DEB0DI_SC is enabled.This is handled in dsmbas_process.pm due to limitation of SysCo handling here.
                                'Def50_Deb0'             => '',
                                'Def100_Deb0'            => '',
                                'Def50_Deb100'           => '',
                                'Def100_Deb100'          => '',
                                'Tested'                 => '',
                                'NotTested'              => '',
                                'Def50_Deb100_Tst'       => '',
                                'Def100_Deb100_Tst'      => '',
                                'Def50_Deb100_Tst_Trip'  => '',
                                'Def100_Deb100_Tst_Trip' => '',
                                'Def50_Deb100_Trip' 	 => '',
                                'Def100_Deb100_Trip' 	 => '',
                                'Def50_Deb100_or_NTst'   => '',
                                'Def100_Deb100_or_NTst'  => '',
                                'Def50_Deb100_MILOn'     => '',
                        },
                        'DSM_XDI_FID_INHIBITED_BY_DFP_LIMIT' =>
                        {
                                'E_All_Existing_Types' => '',
                                'Emx'                  => '',
                                'Emn'                  => '',
                                'Emx|Emn'              => '',
                                'Esg'                  => '',
                                'Emx|Esg'              => '',
                                'Emn|Esg'              => '',
                                'Emx|Emn|Esg'          => '',
                                'Enp'                  => '',
                                'Emx|Enp'              => '',
                                'Emn|Enp'              => '',
                                'Emx|Emn|Enp'          => '',
                                'Esg|Enp'              => '',
                                'Emx|Esg|Enp'          => '',
                                'Emn|Esg|Enp'          => '',
                                'Emx|Emn|Esg|Enp'      => '',
                                'Z&(Emx)'              => '',
                                'Z&(Emn)'              => '',
                                'Z&(Emx|Emn)'          => '',
                                'Z&(Esg)'              => '',
                                'Z&(Emx|Esg)'          => '',
                                'Z&(Emn|Esg)'          => '',
                                'Z&(Emx|Emn|Esg)'      => '',
                                'Z&(Enp)'              => '',
                                'Z&(Emx|Enp)'          => '',
                                'Z&(Emn|Enp)'          => '',
                                'Z&(Emx|Emn|Enp)'      => '',
                                'Z&(Esg|Enp)'          => '',
                                'Z&(Emx|Esg|Enp)'      => '',
                                'Z&(Emn|Esg|Enp)'      => '',
                                'Z&(Emx|Emn|Esg|Enp)'  => '',
                                '!Z'                   => ''
                        },
                        'DSM_XDI_FID_INHIBITED_BY_DFC_CATEGORY' =>
                        {
                                'ENFORCED'    => '',
                                'RECOMMENDED' => ''
                        },
                        'DSM_XDI_FID_INHIBITED_BY_DFP_CATEGORY' =>
                        {
                                'ENFORCED' => '',
                                'RECOMMENDED'  => ''
                        },
                        'DSM_XDI_FID_INHIBITED_BY_DSQ_CATEGORY' =>
                        {
                                'ENFORCED' => '',
                                'RECOMMENDED'  => ''
                        },
                        'DSM_XDI_FID_SCHED_MODE' =>
                        {
                                'SCHED_W_ACK'  => '',
                                'SCHED_WO_ACK' => '',
                                'INHIBIT_ONLY' => ''
                        },
                        'DSM_XDI_FID_ON_TESTER_DEMAND' =>
                        {
                                'NORMAL_OPERATION_ONLY'              => '0',
                                'TESTER_DEMAND_ONLY'                 => '1',
                                'TESTER_DEMAND_AND_NORMAL_OPERATION' => '1'
                        },
                        'DSM_XDI_FID_ENGINE_MODE' =>
                        {
                                'ALL'   => 'ALL',
                                'HOM'   => 'HOM',
                                'HMM'   => 'HMM',
                                'HOS'   => 'HOS',
                                'SCH'   => 'SCH',
                                'SKH'   => 'SKH',
                                'HSP'   => 'HSP',
                                'HKS'   => 'HKS',
                                'trans' => 'trans'
                        },
                        'DSM_XDI_FID_IUMPR_VARIANT' =>
                        {
                                'NoIUMPR'             => '',
                                'API'                 => '',
                                'Via_DFC_Calibration' => '',
#currently not supported
#                                'Observer'           => ''
                        },
                        'DSM_XDI_FID_IUMPR_DENOM_PHYRLS' =>
                        {
                                'no'                => '0',
                                'yes'               => '1',
                                'EvapDenom'         => '2',
                                'CldStrtDenom'      => '3'
                        },
                        'DSM_XDI_FID_IUMPR_GRP' =>
                        {
                                'Catalyst_Bank1'     => '',
                                'Catalyst_Bank2'     => '',
                                'OxygenSensor_Bank1' => '',
                                'OxygenSensor_Bank2' => '',
                                'EGR_VVT'            => '',
                                'SecAirSys'          => '',
                                'EvpSys'             => '',
                                'SecOxySens_Bank1'   => '',
                                'SecOxySens_Bank2'   => '',
                                'NMHCCatalyst'       => '',
                                'NOxCatalyst'        => '',
                                'NOxAdsorber'        => '',
                                'PMFilter'           => '',
                                'EGSensor'           => '',
                                'BoostPressure'      => '',
                                'FuelSys'            => '',
                                'Private'            => ''
                        },
                        'DSM_XDI_DTRG_TYPE' =>
                        {
                                'DRIVING_CYCLE'      => '',
								'KEYON_CYCLE'        => '',
                                'TIME'               => ''
                        }
                       );

my %checkRange_h = (
                    'DSM_XDI_DFC_DEB_RATIO' =>
                    {
                                'MIN' => 1,
                                'MAX' => 4
                    },
                    'DSM_XDI_DFC_COUNT' =>
                    {
                                'MIN' => 1,
                                'MAX' => 99
                    },
                    'DSM_XDI_DSQ_COUNT' =>
                    {
                                'MIN' => 1,
                                'MAX' => 99
                    },
                    'DSM_XDI_FID_INHIBITED_BY_DSQ_LIMIT' =>
                    {
                                'MIN' => 1,
                                'MAX' => 15
                    },
                    'DSM_XDI_DTR_COUNT' =>
                    {
                                'MIN' => 1,
                                'MAX' => 99
                    },
                   );

my %checkRegExpr_h = (
                        'DSM_XDI_DTR_OBDMID' => '[0-9A-F]{2}'
                     );

my %debounceMax_h = (
                    'TIME_IN_ROW'         => '655349',
                    'EVENT_IN_ROW'        => '65534',
                    'TIME_UP_DOWN'        => '655349',
                    'EVENT_UP_DOWN'       => '65534',
                    'TIME_UP_DOWN_SMALL'  => '2000',
                    'EVENT_UP_DOWN_SMALL' => '2000',
                    'TIME_IN_ROW_SMALL'   => '8000',
                    'EVENT_IN_ROW_SMALL'  => '8000',
                     );



# data to access the DFCs of the DFPs
my %dfpData_h = (
                    'DSM_NEW' => {
                                    'MAX' => 'DSM_MAX',
                                    'MIN' => 'DSM_MIN',
                                    'SIG' => 'DSM_SIG',
                                    'NPL' => 'DSM_NPL'
                                 },
                    # old DSM-Conf format (element "DFP")
                    'DSM_OLD' => {
                                    'MAX' => 'MAX',
                                    'MIN' => 'MIN',
                                    'SIG' => 'SIG',
                                    'NPL' => 'NPL'
                                 },
                    'XDD'     => {
                                    'MAX' => 'DSM_DFP_MAX',
                                    'MIN' => 'DSM_DFP_MIN',
                                    'SIG' => 'DSM_DFP_SIG',
                                    'NPL' => 'DSM_DFP_NPL'
                                 },
                    'XDI_DFP' => {
                                    'MAX' => 'DSM_XDI_DFP_DFC_MAX',
                                    'MIN' => 'DSM_XDI_DFP_DFC_MIN',
                                    'SIG' => 'DSM_XDI_DFP_DFC_SIG',
                                    'NPL' => 'DSM_XDI_DFP_DFC_NPL'
                                 },
                    # XDI summary fault path
                    'XDI_SDFP'=> {
                                    'MAX' => 'DSM_XDI_SDFP_DFC'
                                 }
                );

####################################################################################################
# WhoAmI
####################################################################################################
sub WhoAmI
{
    return "DSM_XDI";
}

####################################################################################################
# Register (called by conf_process)
####################################################################################################
sub Register
{
    my $target_path_arr = $_[1];

    &conf_process::Log("\n# start " . &WhoAmI() . " configuration script!\n");

    $gen_dumps_target = $$target_path_arr[7];

    #
    # Push intentions are obsolete in MDG1 because BCT reads the required info from the BAMF file
    #

}

####################################################################################################
# SetGlobals method (called by conf_process)
####################################################################################################
sub SetGlobals
{
}

####################################################################################################
# Forward method (called by conf_process)
####################################################################################################
sub Forward
{

    &conf_process::Log("\n# begin forward phase for " . &WhoAmI() . "\n");

    #check for long name support
    if(!exists &conf_process::GetLongName)
    {
        Info('DSM_Gen_LongNameNotSup',
              "Importing long names from PaVaLa not supported by used version of conf_process.\n"
             ."Long names in dsm_export.xml and dsm_report.txt will be missing.",
              '','');
    }

    # copy all DSM_XDI related infos
    $XDI_h{DSM_XDI} = &conf_process::Pop(&WhoAmI());

    # ensure that at least one entry for DSM_XDI exists in the hash
    # this is needed by DGS-SharedBuild/SAME
    if (!defined $XDI_h{DSM_XDI})
    {
        my %dummy_h = ('DGS-SharedBuild/SAME' => 'dummy');
        &conf_process::Push( &WhoAmI(), [&WhoAmI()], \%dummy_h);

        # create the dump file of the DSM_XDI-Hash
        &conf_process::CreateDumpFile("$gen_dumps_target/parse.txt_DSM_XDI", &WhoAmI());

        # no further processing needed
        return;
    }

    #remove all leading and trailing whitespaces in the hash
    &TrimHash($XDI_h{DSM_XDI});


    ################################################################################################
    # Convert Data
    ################################################################################################
    &ConvertDFC;
    &ConvertVDFC;
    &ConvertDFP;
    &ConvertSDFP;
    &ConvertDSQ;
    &ConvertFID;
    &ConvertDTR;
    &ConvertDTRG;


    # create the dump file of the DSM_XDI-Hash
    &conf_process::CreateDumpFile("$gen_dumps_target/parse.txt_DSM_XDI", &WhoAmI());

    # exit in case of errors
    if ($errMsg_s ne "")
    {
        &conf_process::Exit("Errors in DSM_XDI:\n" . $errMsg_s);
    }
}

####################################################################################################
# generate method (called by conf_process)
####################################################################################################
sub Generate
{
    &conf_process::Log("\n# begin generate phase for " . &WhoAmI() . "\n");
}

####################################################################################################
# local functions
####################################################################################################

sub Trim
{
    my $i = $_[0];

    $i =~ s/^\s+//; # leading whitespaces deleted
    $i =~ s/\s+$//; # trailing whitespaces deleted
    return $i;
}

#remove all leading and trailing whitespaces in the input hash
#scalar values are only expected in the form 'content' => 'scalar value'
sub TrimHash
{
    #remove all leading and trailing whitespaces in the array
    sub TrimArray
    {
        my $array_pa = $_[0];

        foreach my $element_p (@$array_pa)
        {
            if (ref($element_p) eq 'HASH')
            {
                &TrimHash($element_p);
            }
            elsif (ref($element_p) eq 'ARRAY')
            {
                &TrimArray($element_p);
            }
            else
            {
                #scalar => is not possible in input hash
            }
        }
    }

    my $hash_ph = $_[0];

    foreach my $key_s (keys %$hash_ph)
    {
        if (ref($hash_ph->{$key_s}) eq 'HASH')
        {
            &TrimHash($hash_ph->{$key_s});
        }
        elsif (ref($hash_ph->{$key_s}) eq 'ARRAY')
        {
            &TrimArray($hash_ph->{$key_s});
        }
        else
        {
            #scalar => Trim
            $hash_ph->{$key_s} = &Trim($hash_ph->{$key_s});
        }
    }
}

# stores the error messages
# EXIT will be performed at end of forward phase
sub Error
{
    my $id_s     = $_[0];
    my $msg_s    = $_[1];
    my $file_s   = $_[2];
    my $module_s = $_[3];

    my $err_s = &dsmbas_xdi_ulf_process::Log('FATAL',$id_s, $msg_s, &WhoAmI(), $file_s, $module_s);

    # for error handling at end of forward phase
    $errMsg_s .= $err_s;
}

# stores the warning messages
sub Warning
{
    my $id_s     = $_[0];
    my $msg_s    = $_[1];
    my $file_s   = $_[2];
    my $module_s = $_[3];

    &dsmbas_xdi_ulf_process::Log('WARN',$id_s, $msg_s, &WhoAmI(), $file_s, $module_s);
}

# stores the info messages
sub Info
{
    my $id_s     = $_[0];
    my $msg_s    = $_[1];
    my $file_s   = $_[2];
    my $module_s = $_[3];

    &dsmbas_xdi_ulf_process::Log('INFO',$id_s, $msg_s, &WhoAmI(), $file_s, $module_s);
}

################################################################################################
# converting functions
################################################################################################

# converting DFCs
sub ConvertDFC
{
    if (safeExists(\%XDI_h, ['DSM_XDI', 'DSM_XDI_DFC']))
    {
        foreach my $curPtr_ph (@{$XDI_h{DSM_XDI}->{DSM_XDI_DFC}})
        {
            my %DFC_h = ();
            my $dfcName_s = "";
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DFC_NAME',$dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $dfcName_s = $curPtr_ph->{DSM_XDI_DFC_NAME}->{content};
                $DFC_h{ELEMENT_NAME}->{content} = $dfcName_s;
                &CheckElementNameDef($dfcName_s,'DFC', $curPtr_ph->{FileRef}, $curPtr_ph->{Module});
            }
            #get the long name (if supported by conf_process)
            if(exists &conf_process::GetLongName)
            {
                my $longName_ph = &conf_process::GetLongName($dfcName_s);
                #check if english long name exist
                if (!isEmpty($longName_ph, ['EN']))
                {
                    $DFC_h{DESC}->{content} = $longName_ph->{EN};
                }
                #check if german long name exist
                if (!isEmpty($longName_ph, ['DE']))
                {
                    $DFC_h{DESC_GERMAN}->{content} = $longName_ph->{DE};
                }
            }
            #check for required field, even system constants are allowed, explicit information needed
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DFC_COUNT',$dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {


                #Even though the function is passed with the error text,the error is genrated only in the case of invalid input
          	    &dsmbas_process::ValidateIntIp("In the DFC definition of ".$curPtr_ph->{DSM_XDI_DFC_NAME}->{content}.",the configuration tag DSM_XDI_DFC_COUNT \n"
	            	                            ."which expects integer value is configured with a non integer value : ".$curPtr_ph->{DSM_XDI_DFC_COUNT}->{content}.".\n"
	                	                        ,\$curPtr_ph->{DSM_XDI_DFC_COUNT}->{content},$curPtr_ph->{FileRef},$curPtr_ph->{Module});

                $DFC_h{DSM_ELEMENT_COUNT}->{content} =
                            $curPtr_ph->{DSM_XDI_DFC_COUNT}->{content};
                &CheckRange($curPtr_ph->{DSM_XDI_DFC_COUNT}->{content},'DSM_XDI_DFC_COUNT',
                            $dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
            }
            if (safeExists($curPtr_ph, ['DSM_XDI_DFC_READY_GRP']))
            {
                $DFC_h{DSM_READY_GRP}->{content} = $curPtr_ph->{DSM_XDI_DFC_READY_GRP}->{content};
                &CheckSelection($curPtr_ph->{DSM_XDI_DFC_READY_GRP}->{content}, 'DSM_XDI_DFC_READY_GRP',
                                $dfcName_s,$curPtr_ph->{FileRef}, $curPtr_ph->{Module});
            }
            else
            {
                #required field, might be missing due to system constants => no error when missing
                #Default: None
                $DFC_h{DSM_READY_GRP}->{content} = 'None';
            }
            my $debMethod_s = "";
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DFC_DEB_METHOD',$dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $debMethod_s = $curPtr_ph->{DSM_XDI_DFC_DEB_METHOD}->{content};
                $DFC_h{DSM_DEB_METHOD}->{content} = $debMethod_s;
                &CheckSelection($debMethod_s, 'DSM_XDI_DFC_DEB_METHOD', $dfcName_s,
                                $curPtr_ph->{FileRef}, $curPtr_ph->{Module});
            }
            # build debounce parameter
            if ($debMethod_s ne 'NO_DEBOUNCE' && $debMethod_s ne 'NATIVE')
            {
                my $debName_s = "";
                if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DFC_DEB_NAME',$dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                {
                    $debName_s = $curPtr_ph->{DSM_XDI_DFC_DEB_NAME}->{content};
                }
                my $debDef_s = "";
                if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DFC_DEB_DEF',$dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                {
                    if ($curPtr_ph->{DSM_XDI_DFC_DEB_DEF}->{content} eq 'infinite')
                    {
                        $debDef_s = '0xFFFF'; #hex value for infinite debounce
                    }
                    else
                    {
                        $debDef_s = $curPtr_ph->{DSM_XDI_DFC_DEB_DEF}->{content};
                        &CheckRangeMinMax($debDef_s,0,$debounceMax_h{$debMethod_s},'DSM_XDI_DFC_DEB_DEF',$dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
                my $debOK_s = "";
                if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DFC_DEB_OK',$dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                {
                    if ($curPtr_ph->{DSM_XDI_DFC_DEB_OK}->{content} eq 'infinite')
                    {
                        $debOK_s = '0xFFFF'; #hex value for infinite debounce
                    }
                    else
                    {
                        $debOK_s = $curPtr_ph->{DSM_XDI_DFC_DEB_OK}->{content};
                        &CheckRangeMinMax($debOK_s,0,$debounceMax_h{$debMethod_s},'DSM_XDI_DFC_DEB_OK',$dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
                my $debRatio_s = "";
                if ($debMethod_s =~ m/UP_DOWN/)
                {
                    if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DFC_DEB_RATIO',$dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $debRatio_s = $curPtr_ph->{DSM_XDI_DFC_DEB_RATIO}->{content};
                        &CheckRange($debRatio_s,'DSM_XDI_DFC_DEB_RATIO',$dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
                else
                {
                    if (safeExists($curPtr_ph, ['DSM_XDI_DFC_DEB_RATIO']))
                    {
                        Error('DSM_Gen_TagNotSup',
                              "In definition of $dfcName_s: debounce method >$debMethod_s< is used, but DSM_XDI_DFC_DEB_RATIO defined.",
                              $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
                # check if ratio is empty
                if ($debRatio_s eq "")
                {
                    # debounce method without ration (in a row)
                    $DFC_h{DSM_CAL_PAR}->{content} = $debName_s . "(" . $debDef_s . "," . $debOK_s . ")";
                }
                else
                {
                    # debounce method with ration (up down)
                    $DFC_h{DSM_CAL_PAR}->{content} = $debName_s . "(" . $debDef_s . "," . $debOK_s . "," . $debRatio_s . ")";
                }
                #debouncing over mulitple DCY
                if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DFC_DEB_MUL_CYCL',$dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                {
                    $DFC_h{DSM_DEB_MULCYCL}->{content} =
                        &CheckBool($curPtr_ph->{DSM_XDI_DFC_DEB_MUL_CYCL}->{content},
                                   'DSM_XDI_DFC_DEB_MUL_CYCL',$dfcName_s,
                                   $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                }
            }
            else
            {
                # debounce parameters are not allowed
                if (safeExists(\%$curPtr_ph, ['DSM_XDI_DFC_DEB_NAME']))
                {
                    Error('DSM_Gen_TagNotSup',
                          "In definition of $dfcName_s: debounce method >$debMethod_s< is used, but DSM_XDI_DFC_DEB_NAME defined.",
                          $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                }
                if (safeExists(\%$curPtr_ph, ['DSM_XDI_DFC_DEB_DEF']))
                {
                    Error('DSM_Gen_TagNotSup',
                          "In definition of $dfcName_s: debounce method >$debMethod_s< is used, but DSM_XDI_DFC_DEB_DEF defined.",
                          $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                }
                if (safeExists(\%$curPtr_ph, ['DSM_XDI_DFC_DEB_OK']))
                {
                    Error('DSM_Gen_TagNotSup',
                          "In definition of $dfcName_s: debounce method >$debMethod_s< is used, but DSM_XDI_DFC_DEB_OK defined.",
                          $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                }
                if (safeExists(\%$curPtr_ph, ['DSM_XDI_DFC_DEB_RATIO']))
                {
                    Error('DSM_Gen_TagNotSup',
                          "In definition of $dfcName_s: debounce method >$debMethod_s< is used, but DSM_XDI_DFC_DEB_RATIO defined.",
                          $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                }
                if (safeExists(\%$curPtr_ph, ['DSM_XDI_DFC_DEB_MUL_CYCL']))
                {
                    Error('DSM_Gen_TagNotSup',
                          "In definition of $dfcName_s: debounce method >$debMethod_s< is used, but DSM_XDI_DFC_DEB_MUL_CYCL defined.",
                          $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                }
            }
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DFC_RESET_AT_INI',$dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                my $resetAtIni_s =
                    &CheckBool($curPtr_ph->{DSM_XDI_DFC_RESET_AT_INI}->{content},
                               'DSM_XDI_DFC_RESET_AT_INI',$dfcName_s,
                               $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                # set ResetAtIni and ResetAtReInit consistent
                $DFC_h{DSM_RESET_AT_INIT}->{content}        = $resetAtIni_s;
                $DFC_h{DSM_RESET_AT_CANC_AFTERR}->{content} = $resetAtIni_s;
            }
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DFC_MIL',$dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $DFC_h{DSM_MIL}->{content} =
                    &CheckBool($curPtr_ph->{DSM_XDI_DFC_MIL}->{content},
                               'DSM_XDI_DFC_MIL',$dfcName_s,
                               $curPtr_ph->{FileRef},$curPtr_ph->{Module});
            }
            #required field, might be missing due to system constants => no error when missing
            if (safeExists(\%$curPtr_ph, ['DSM_XDI_DFC_GRP_RPR']))
            {
                if ($curPtr_ph->{DSM_XDI_DFC_GRP_RPR}->{content} ne '')
                {
                    $DFC_h{DSM_DFC_GRP_RPR}->{content} = $curPtr_ph->{DSM_XDI_DFC_GRP_RPR}->{content};
                    &CheckElementNameRef($curPtr_ph->{DSM_XDI_DFC_GRP_RPR}->{content},'DFC','DSM_XDI_DFC_GRP_RPR',
                                         $dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                }
            }
            # local inhibits
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DFC_LOC_INHIBIT',$dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                if (&CheckBool($curPtr_ph->{DSM_XDI_DFC_LOC_INHIBIT}->{content},
                              'DSM_XDI_DFC_LOC_INHIBIT',$dfcName_s,
                              $curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                {
                    # collect the local inhibits
                    my $locInh_s = "";
                    #required field, might be missing due to system constants => no error when missing
                    if (safeExists(\%$curPtr_ph, ['DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME']))
                    {
                        foreach my $locDFC_ph (@{$curPtr_ph->{DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME}})
                        {
                            my $locElement_s = $locDFC_ph->{content};
                            if ($locElement_s ne '')
                            {
                                $locInh_s .= $locElement_s . ",";
                                &CheckElementNameRef($locElement_s,'DFC','DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME',
                                                     $dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                            }
                        }
                    }
                    #required field, might be missing due to system constants => no error when missing
                    if (safeExists(\%$curPtr_ph, ['DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME']))
                    {
                        foreach my $locDFP_ph (@{$curPtr_ph->{DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME}})
                        {
                            my $locElement_s = $locDFP_ph->{content};
                            if ($locElement_s ne '')
                            {
                                $locInh_s .= $locElement_s . ",";
                                &CheckElementNameRef($locElement_s,'DFP','DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME',
                                                     $dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                            }
                        }
                    }
                    #required field, might be missing due to system constants => no error when missing
                    if (safeExists(\%$curPtr_ph, ['DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME']))
                    {
                        foreach my $locDSQ_ph (@{$curPtr_ph->{DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME}})
                        {
                            my $locElement_s = $locDSQ_ph->{content};
                            if ($locElement_s ne '')
                            {
                                $locInh_s .= $locElement_s . ",";
                                &CheckElementNameRef($locElement_s,'DSQ','DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME',
                                                     $dfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                            }
                        }
                    }
                    #remove last ","
                    $locInh_s =~ s/,$//;
                    if ($locInh_s ne "")
                    {
                        $DFC_h{DSM_LOCAL_INHIBIT}->{content} = $locInh_s;
                    }
                }
                else
                {
                    if (safeExists(\%$curPtr_ph, ['DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME']))
                    {
                        Error('DSM_Gen_TagNotSup',
                              "In definition of $dfcName_s: DSM_XDI_DFC_LOC_INHIBIT set to \"no\", but DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME defined.",
                              $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    if (safeExists(\%$curPtr_ph, ['DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME']))
                    {
                        Error('DSM_Gen_TagNotSup',
                              "In definition of $dfcName_s: DSM_XDI_DFC_LOC_INHIBIT set to \"no\", but DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME defined.",
                              $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    if (safeExists(\%$curPtr_ph, ['DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME']))
                    {
                        Error('DSM_Gen_TagNotSup',
                              "In definition of $dfcName_s: DSM_XDI_DFC_LOC_INHIBIT set to \"no\", but DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME defined.",
                              $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
            }

            # copy FileRef and Module
            $DFC_h{FileRef} = $curPtr_ph->{FileRef};
            $DFC_h{Module} = $curPtr_ph->{Module};

            # add DFC
            push @{$DSM_h{DSM}->{DSM_DFC}}, \%DFC_h;
        }
        # push the converted DFC information to the DSM-Module
        &conf_process::Push( &WhoAmI(), ["DSM", "DSM_DFC"], \@{$DSM_h{DSM}->{DSM_DFC}});
    }
}

# converting VDFCs
sub ConvertVDFC
{
    if (safeExists(\%XDI_h, ['DSM_XDI', 'DSM_XDI_VDFC']))
    {
        foreach my $curPtr_ph (@{$XDI_h{DSM_XDI}->{DSM_XDI_VDFC}})
        {
            my %VDFC_h = ();
            my $vdfcName_s = "";
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_VDFC_NAME',$vdfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $vdfcName_s = $curPtr_ph->{DSM_XDI_VDFC_NAME}->{content};
                $VDFC_h{ELEMENT_NAME}->{content} = $vdfcName_s;
                &CheckElementNameDef($vdfcName_s,'DFC', $curPtr_ph->{FileRef}, $curPtr_ph->{Module});
            }
            #get the long name (if supported by conf_process)
            if(exists &conf_process::GetLongName)
            {
                my $longName_ph = &conf_process::GetLongName($vdfcName_s);
                #check if english long name exist
                if (!isEmpty($longName_ph, ['EN']))
                {
                    $VDFC_h{DESC}->{content} = $longName_ph->{EN};
                }
                #check if german long name exist
                if (!isEmpty($longName_ph, ['DE']))
                {
                    $VDFC_h{DESC_GERMAN}->{content} = $longName_ph->{DE};
                }
            }
            #required field, might be missing due to system constants => no error when missing
            if (safeExists($curPtr_ph, ['DSM_XDI_VDFC_CONTRIBUTOR']))
            {
                # array of contributors
                $VDFC_h{DSM_VIRTUALDFC_CONTRIBUTORS}->{DSM_VIRTUALDFC_CONTRIBUTOR} = [];
                foreach my $contributor_ph (@{$curPtr_ph->{DSM_XDI_VDFC_CONTRIBUTOR}})
                {
                    if ($contributor_ph->{content} ne '')
                    {
                        push @{$VDFC_h{DSM_VIRTUALDFC_CONTRIBUTORS}->{DSM_VIRTUALDFC_CONTRIBUTOR}}, $contributor_ph;
                        &CheckElementNameRef($contributor_ph->{content},'DFC','DSM_XDI_VDFC_CONTRIBUTOR',
                                             $vdfcName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
            }

            # copy FileRef and Module
            $VDFC_h{FileRef} = $curPtr_ph->{FileRef};
            $VDFC_h{Module} = $curPtr_ph->{Module};

            # add Virtual-DFC
            push @{$DSM_h{DSM}->{DSM_VIRTUALDFC}}, \%VDFC_h;
        }

        # push the converted information to the DSM-Module
        &conf_process::Push( &WhoAmI(), ["DSM", "DSM_VIRTUALDFC"], \@{$DSM_h{DSM}->{DSM_VIRTUALDFC}});
    }
}

# converting DFPs
sub ConvertDFP
{
    if (safeExists(\%XDI_h, ['DSM_XDI', 'DSM_XDI_DFP']))
    {
        foreach my $curPtr_ph (@{$XDI_h{DSM_XDI}->{DSM_XDI_DFP}})
        {
            my %DFP_h = ();
            my $dfpName_s = "";
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DFP_NAME',$dfpName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $dfpName_s = $curPtr_ph->{DSM_XDI_DFP_NAME}->{content};
                $DFP_h{ELEMENT_NAME}->{content} = $dfpName_s;
                &CheckElementNameDef($dfpName_s,'DFP', $curPtr_ph->{FileRef}, $curPtr_ph->{Module});
            }
            #get the long name (if supported by conf_process)
            if(exists &conf_process::GetLongName)
            {
                my $longName_ph = &conf_process::GetLongName($dfpName_s);
                #check if english long name exist
                if (!isEmpty($longName_ph, ['EN']))
                {
                    $DFP_h{DESC}->{content} = $longName_ph->{EN};
                }
                #check if german long name exist
                if (!isEmpty($longName_ph, ['DE']))
                {
                    $DFP_h{DESC_GERMAN}->{content} = $longName_ph->{DE};
                }
            }
            #required field, might be missing due to system constants => no error when missing
            if (safeExists($curPtr_ph, ['DSM_XDI_DFP_DFC_MAX']))
            {
                if ($curPtr_ph->{DSM_XDI_DFP_DFC_MAX}->{content} ne '')
                {
                    $DFP_h{DSM_MAX}->{content} = $curPtr_ph->{DSM_XDI_DFP_DFC_MAX}->{content};
                    &CheckElementNameRef($curPtr_ph->{DSM_XDI_DFP_DFC_MAX}->{content},'DFC','DSM_XDI_DFP_DFC_MAX',
                                         $dfpName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                }
            }
            #required field, might be missing due to system constants => no error when missing
            if (safeExists($curPtr_ph, ['DSM_XDI_DFP_DFC_MIN']))
            {
                if ($curPtr_ph->{DSM_XDI_DFP_DFC_MIN}->{content} ne '')
                {
                    $DFP_h{DSM_MIN}->{content} = $curPtr_ph->{DSM_XDI_DFP_DFC_MIN}->{content};
                    &CheckElementNameRef($curPtr_ph->{DSM_XDI_DFP_DFC_MIN}->{content},'DFC','DSM_XDI_DFP_DFC_MIN',
                                         $dfpName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                }
            }
            #required field, might be missing due to system constants => no error when missing
            if (safeExists($curPtr_ph, ['DSM_XDI_DFP_DFC_SIG']))
            {
                if ($curPtr_ph->{DSM_XDI_DFP_DFC_SIG}->{content} ne '')
                {
                    $DFP_h{DSM_SIG}->{content} = $curPtr_ph->{DSM_XDI_DFP_DFC_SIG}->{content};
                    &CheckElementNameRef($curPtr_ph->{DSM_XDI_DFP_DFC_SIG}->{content},'DFC','DSM_XDI_DFP_DFC_SIG',
                                         $dfpName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                }
            }
            #required field, might be missing due to system constants => no error when missing
            if (safeExists($curPtr_ph, ['DSM_XDI_DFP_DFC_NPL']))
            {
                if ($curPtr_ph->{DSM_XDI_DFP_DFC_NPL}->{content} ne '')
                {
                    $DFP_h{DSM_NPL}->{content} = $curPtr_ph->{DSM_XDI_DFP_DFC_NPL}->{content};
                    &CheckElementNameRef($curPtr_ph->{DSM_XDI_DFP_DFC_NPL}->{content},'DFC','DSM_XDI_DFP_DFC_NPL',
                                         $dfpName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                }
            }

            # copy FileRef and Module
            $DFP_h{FileRef} = $curPtr_ph->{FileRef};
            $DFP_h{Module} = $curPtr_ph->{Module};

            # add DFP
            push @{$DSM_h{DSM}->{DSM_DFP}}, \%DFP_h;
        }

        # push the converted information to the DSM-Module
        &conf_process::Push( &WhoAmI(), ["DSM", "DSM_DFP"], \@{$DSM_h{DSM}->{DSM_DFP}});
    }
}

# converting Summary-DFPs
sub ConvertSDFP
{
    if (safeExists(\%XDI_h, ['DSM_XDI', 'DSM_XDI_SDFP']))
    {
        foreach my $curPtr_ph (@{$XDI_h{DSM_XDI}->{DSM_XDI_SDFP}})
        {
            my %DFP_h = ();
            my $sdfpName_s = "";
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_SDFP_NAME',$sdfpName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $sdfpName_s = $curPtr_ph->{DSM_XDI_SDFP_NAME}->{content};
                $DFP_h{ELEMENT_NAME}->{content} = $sdfpName_s;
                &CheckElementNameDef($sdfpName_s,'DFP', $curPtr_ph->{FileRef}, $curPtr_ph->{Module});
            }
            #get the long name (if supported by conf_process)
            if(exists &conf_process::GetLongName)
            {
                my $longName_ph = &conf_process::GetLongName($sdfpName_s);
                #check if english long name exist
                if (!isEmpty($longName_ph, ['EN']))
                {
                    $DFP_h{DESC}->{content} = $longName_ph->{EN};
                }
                #check if german long name exist
                if (!isEmpty($longName_ph, ['DE']))
                {
                    $DFP_h{DESC_GERMAN}->{content} = $longName_ph->{DE};
                }
            }
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_SDFP_DFC',$sdfpName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                # map the DFC to the Max-Type
                $DFP_h{DSM_MAX}->{content} = $curPtr_ph->{DSM_XDI_SDFP_DFC}->{content};
                &CheckElementNameRef($curPtr_ph->{DSM_XDI_SDFP_DFC}->{content},'DFC','DSM_XDI_SDFP_DFC',
                                     $sdfpName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
            }
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_SDFP_DFP',$sdfpName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                # array of single faults
                $DFP_h{DSM_DFP_SUM} = $curPtr_ph->{DSM_XDI_SDFP_DFP};
                foreach my $dfp_ph (@{$curPtr_ph->{DSM_XDI_SDFP_DFP}})
                {
                    &CheckElementNameRef($dfp_ph->{content},'DFP','DSM_XDI_SDFP_DFP',
                                         $sdfpName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                }
            }
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_SDFP_VDFC_REF',$sdfpName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                if ($curPtr_ph->{DSM_XDI_SDFP_VDFC_REF}->{content} ne '')
                {
                    $DFP_h{DSM_DFP_SUM_VDFC_REF}->{content} = $curPtr_ph->{DSM_XDI_SDFP_VDFC_REF}->{content};
                    &CheckElementNameRef($curPtr_ph->{DSM_XDI_SDFP_VDFC_REF}->{content},'DFC','DSM_XDI_SDFP_VDFC_REF',
                                         $sdfpName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                }
            }

            # copy FileRef and Module
            $DFP_h{FileRef} = $curPtr_ph->{FileRef};
            $DFP_h{Module} = $curPtr_ph->{Module};

            # add Summary-DFP
            push @{$DSM_h{DSM}->{DSM_SDFP}}, \%DFP_h;
        }

        # push the converted information to the DSM-Module
        &conf_process::Push( &WhoAmI(), ["DSM", "DSM_DFP"], \@{$DSM_h{DSM}->{DSM_SDFP}});
    }
}

# converting DSQs
sub ConvertDSQ
{
    if (safeExists(\%XDI_h, ['DSM_XDI', 'DSM_XDI_DSQ']))
    {
        foreach my $curPtr_ph (@{$XDI_h{DSM_XDI}->{DSM_XDI_DSQ}})
        {
            my %DSQ_h = ();
            my $dsqName_s = "";
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DSQ_NAME',$dsqName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $dsqName_s = $curPtr_ph->{DSM_XDI_DSQ_NAME}->{content};
                $DSQ_h{ELEMENT_NAME}->{content} = $dsqName_s;
                &CheckElementNameDef($dsqName_s,'DSQ', $curPtr_ph->{FileRef}, $curPtr_ph->{Module});
            }
            #get the long name (if supported by conf_process)
            if(exists &conf_process::GetLongName)
            {
                my $longName_ph = &conf_process::GetLongName($dsqName_s);
                #check if english long name exist
                if (!isEmpty($longName_ph, ['EN']))
                {
                    $DSQ_h{DESC}->{content} = $longName_ph->{EN};
                }
                #check if german long name exist
                if (!isEmpty($longName_ph, ['DE']))
                {
                    $DSQ_h{DESC_GERMAN}->{content} = $longName_ph->{DE};
                }
            }
            #check for required field, even system constants are allowed, explicit information needed
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DSQ_COUNT',$dsqName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {

            	#Even though the function is apssed with the error text,the error is genrated only in the case of invalid input
          	    &dsmbas_process::ValidateIntIp("In the DSQ definition of ".$curPtr_ph->{DSM_XDI_DSQ_NAME}->{content}.",the configuration tag DSM_XDI_DSQ_COUNT \n"
	            	                            ."which expects integer value is configured with a non integer value : ".$curPtr_ph->{DSM_XDI_DSQ_COUNT}->{content}.".\n"
	                	                        ,\$curPtr_ph->{DSM_XDI_DSQ_COUNT}->{content},$curPtr_ph->{FileRef},$curPtr_ph->{Module});

                $DSQ_h{DSM_ELEMENT_COUNT}->{content} =
                            $curPtr_ph->{DSM_XDI_DSQ_COUNT}->{content};
                &CheckRange($curPtr_ph->{DSM_XDI_DSQ_COUNT}->{content},'DSM_XDI_DSQ_COUNT',
                            $dsqName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
            }

            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DSQ_LOC_INHIBIT',$dsqName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                if (&CheckBool($curPtr_ph->{DSM_XDI_DSQ_LOC_INHIBIT}->{content},
                              'DSM_XDI_DSQ_LOC_INHIBIT',$dsqName_s,
                              $curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                {
                    # collect the local inhibits
                    my $locInh_s = "";
                    #required field, might be missing due to system constants => no error when missing
                    if (safeExists($curPtr_ph, ['DSM_XDI_DSQ_LOC_INHIBIT_DFC_NAME']))
                    {
                        foreach my $locDFC_ph (@{$curPtr_ph->{DSM_XDI_DSQ_LOC_INHIBIT_DFC_NAME}})
                        {
                            my $locElement_s = $locDFC_ph->{content};
                            if ($locElement_s ne '')
                            {
                                $locInh_s .= $locElement_s . ",";
                                &CheckElementNameRef($locElement_s,'DFC','DSM_XDI_DSQ_LOC_INHIBIT_DFC_NAME',
                                                     $dsqName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                            }
                        }
                    }
                    #required field, might be missing due to system constants => no error when missing
                    if (safeExists($curPtr_ph, ['DSM_XDI_DSQ_LOC_INHIBIT_DFP_NAME']))
                    {
                        foreach my $locDFP_ph (@{$curPtr_ph->{DSM_XDI_DSQ_LOC_INHIBIT_DFP_NAME}})
                        {
                            my $locElement_s = $locDFP_ph->{content};
                            if ($locElement_s ne '')
                            {
                                $locInh_s .= $locElement_s . ",";
                                &CheckElementNameRef($locElement_s,'DFP','DSM_XDI_DSQ_LOC_INHIBIT_DFP_NAME',
                                                     $dsqName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                            }
                        }
                    }
                    #required field, might be missing due to system constants => no error when missing
                    if (safeExists($curPtr_ph, ['DSM_XDI_DSQ_LOC_INHIBIT_DSQ_NAME']))
                    {
                        foreach my $locDSQ_ph (@{$curPtr_ph->{DSM_XDI_DSQ_LOC_INHIBIT_DSQ_NAME}})
                        {
                            my $locElement_s = $locDSQ_ph->{content};
                            if ($locElement_s ne '')
                            {
                                $locInh_s .= $locElement_s . ",";
                                &CheckElementNameRef($locElement_s,'DSQ','DSM_XDI_DSQ_LOC_INHIBIT_DSQ_NAME',
                                                     $dsqName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                            }
                        }
                    }
                    #remove last ","
                    $locInh_s =~ s/,$//;
                    if ($locInh_s ne "")
                    {
                        $DSQ_h{DSM_LOCAL_INHIBIT}->{content} = $locInh_s;
                    }
                }
                else
                {
                    if (safeExists($curPtr_ph, ['DSM_XDI_DSQ_LOC_INHIBIT_DFC_NAME']))
                    {
                        Error('DSM_Gen_TagNotSup',
                              "In definition of $dsqName_s: DSM_XDI_DSQ_LOC_INHIBIT set to \"no\", but DSM_XDI_DSQ_LOC_INHIBIT_DFC_NAME defined.",
                              $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    if (safeExists($curPtr_ph, ['DSM_XDI_DSQ_LOC_INHIBIT_DFP_NAME']))
                    {
                        Error('DSM_Gen_TagNotSup',
                              "In definition of $dsqName_s: DSM_XDI_DSQ_LOC_INHIBIT set to \"no\", but DSM_XDI_DSQ_LOC_INHIBIT_DFP_NAME defined.",
                              $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    if (safeExists($curPtr_ph, ['DSM_XDI_DSQ_LOC_INHIBIT_DSQ_NAME']))
                    {
                        Error('DSM_Gen_TagNotSup',
                              "In definition of $dsqName_s: DSM_XDI_DSQ_LOC_INHIBIT set to \"no\", but DSM_XDI_DSQ_LOC_INHIBIT_DSQ_NAME defined.",
                              $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
            }

            # copy FileRef and Module
            $DSQ_h{FileRef} = $curPtr_ph->{FileRef};
            $DSQ_h{Module} = $curPtr_ph->{Module};

            # add DSQ
            push @{$DSM_h{DSM}->{DSM_DSQ}}, \%DSQ_h;
        }
        # push the converted DSQ information to the DSM-Module
        &conf_process::Push( &WhoAmI(), ["DSM", "DSM_DSQ"], \@{$DSM_h{DSM}->{DSM_DSQ}});
    }
}

# converting FIDs
sub ConvertFID
{

    if (safeExists(\%XDI_h, ['DSM_XDI', 'DSM_XDI_FID']))
    {
        foreach my $curPtr_ph (@{$XDI_h{DSM_XDI}->{DSM_XDI_FID}})
        {
            my %FID_h = ();
            my $fidName_s = "";
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_FID_NAME',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $fidName_s = $curPtr_ph->{DSM_XDI_FID_NAME}->{content};
                $FID_h{ELEMENT_NAME}->{content} = $fidName_s;
                &CheckElementNameDef($fidName_s, 'FID', $curPtr_ph->{FileRef}, $curPtr_ph->{Module});
            }
            #get the long name (if supported by conf_process)
            if(exists &conf_process::GetLongName)
            {
                my $longName_ph = &conf_process::GetLongName($fidName_s);
                #check if english long name exist
                if (!isEmpty($longName_ph, ['EN']))
                {
                    $FID_h{DESC}->{content} = $longName_ph->{EN};
                }
                #check if german long name exist
                if (!isEmpty($longName_ph, ['DE']))
                {
                    $FID_h{DESC_GERMAN}->{content} = $longName_ph->{DE};
                }
            }
            # collect the Providing-Elements
            my $providing_s = "";
            # collect Providing-DFCs
            #required field, might be missing due to system constants => no error when missing
            if (safeExists($curPtr_ph, ['DSM_XDI_FID_PROVIDING_DFC']))
            {
                foreach my $provElem_ph (@{$curPtr_ph->{DSM_XDI_FID_PROVIDING_DFC}})
                {
                    my $provElem_s = $provElem_ph->{content};
                    if ($provElem_s ne '')
                    {
                        $providing_s .= $provElem_s . ",";
                        &CheckElementNameRef($provElem_s,'DFC','DSM_XDI_FID_PROVIDING_DFC',
                                             $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
            }
            # collect Providing-DFPs
            #required field, might be missing due to system constants => no error when missing
            if (safeExists($curPtr_ph, ['DSM_XDI_FID_PROVIDING_DFP']))
            {
                foreach my $provElem_ph (@{$curPtr_ph->{DSM_XDI_FID_PROVIDING_DFP}})
                {
                    my $provElem_s = $provElem_ph->{content};
                    if ($provElem_s ne '')
                    {
                        $providing_s .= $provElem_s . ",";
                        &CheckElementNameRef($provElem_s,'DFP','DSM_XDI_FID_PROVIDING_DFP',
                                             $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
            }
            # collect Providing-DSQs
            #required field, might be missing due to system constants => no error when missing
            if (safeExists($curPtr_ph, ['DSM_XDI_FID_PROVIDING_DSQ']))
            {
                foreach my $provElem_ph (@{$curPtr_ph->{DSM_XDI_FID_PROVIDING_DSQ}})
                {
                    my $provElem_s = $provElem_ph->{content};
                    if ($provElem_s ne '')
                    {
                        $providing_s .= $provElem_s . ",";
                        &CheckElementNameRef($provElem_s,'DSQ','DSM_XDI_FID_PROVIDING_DSQ',
                                             $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
            }
            #remove last ","
            $providing_s =~ s/,$//;
            if ($providing_s eq "")
            {
                #if no providing relation exists, none is required by DSM-Module
                $FID_h{DSM_PROVIDING}->{content} = "none";
            }
            else
            {
                $FID_h{DSM_PROVIDING}->{content} = $providing_s;
            }

            # collect the inhibits
            my $inh_s = "";
            if (safeExists($curPtr_ph, ['DSM_XDI_FID_INHIBITED_BY_DFC']))
            {
                foreach my $dfc_ph (@{$curPtr_ph->{DSM_XDI_FID_INHIBITED_BY_DFC}})
                {
                    my $element_s = "";
                    my $inhLim_s = "";
                    my $inhCat_s = "";
                    if (&ExistsRequiredTag($dfc_ph,'DSM_XDI_FID_INHIBITED_BY_DFC_NAME',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $element_s = $dfc_ph->{DSM_XDI_FID_INHIBITED_BY_DFC_NAME}->{content};
                        &CheckElementNameRef($element_s,'DFC','DSM_XDI_FID_INHIBITED_BY_DFC_NAME',
                                             $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    if (&ExistsRequiredTag($dfc_ph,'DSM_XDI_FID_INHIBITED_BY_DFC_LIMIT',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $inhLim_s = $dfc_ph->{DSM_XDI_FID_INHIBITED_BY_DFC_LIMIT}->{content};
                        &CheckSelection($inhLim_s,'DSM_XDI_FID_INHIBITED_BY_DFC_LIMIT',
                                        $fidName_s . " (inhibit with $element_s)",$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    if (&ExistsRequiredTag($dfc_ph,'DSM_XDI_FID_INHIBITED_BY_DFC_CATEGORY',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $inhCat_s = $dfc_ph->{DSM_XDI_FID_INHIBITED_BY_DFC_CATEGORY}->{content};
                        &CheckSelection($inhCat_s,'DSM_XDI_FID_INHIBITED_BY_DFC_CATEGORY',
                                        $fidName_s . " (inhibit with $element_s)",$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    $inh_s .= $element_s . "(" . $inhLim_s . "){" . $inhCat_s . "},";
                }
            }
            if (safeExists($curPtr_ph, ['DSM_XDI_FID_INHIBITED_BY_DFP']))
            {
                foreach my $dfp_ph (@{$curPtr_ph->{DSM_XDI_FID_INHIBITED_BY_DFP}})
                {
                    my $element_s = "";
                    my $inhLim_s = "";
                    my $inhCat_s = "";
                    if (&ExistsRequiredTag($dfp_ph,'DSM_XDI_FID_INHIBITED_BY_DFP_NAME',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $element_s = $dfp_ph->{DSM_XDI_FID_INHIBITED_BY_DFP_NAME}->{content};
                        &CheckElementNameRef($element_s,'DFP','DSM_XDI_FID_INHIBITED_BY_DFP_NAME',
                                             $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    if (&ExistsRequiredTag($dfp_ph,'DSM_XDI_FID_INHIBITED_BY_DFP_LIMIT',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $inhLim_s = $dfp_ph->{DSM_XDI_FID_INHIBITED_BY_DFP_LIMIT}->{content};
                        &CheckSelection($inhLim_s,'DSM_XDI_FID_INHIBITED_BY_DFP_LIMIT',
                                        $fidName_s . " (inhibit with $element_s)",$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    if (&ExistsRequiredTag($dfp_ph,'DSM_XDI_FID_INHIBITED_BY_DFP_CATEGORY',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $inhCat_s = $dfp_ph->{DSM_XDI_FID_INHIBITED_BY_DFP_CATEGORY}->{content};
                        &CheckSelection($inhCat_s,'DSM_XDI_FID_INHIBITED_BY_DFP_CATEGORY',
                                        $fidName_s . " (inhibit with $element_s)",$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }

                    $inh_s .= $element_s . "(" . $inhLim_s . "){" . $inhCat_s . "},";

                }
            }
            if (safeExists($curPtr_ph, ['DSM_XDI_FID_INHIBITED_BY_DSQ']))
            {
                foreach my $dsq_ph (@{$curPtr_ph->{DSM_XDI_FID_INHIBITED_BY_DSQ}})
                {
                    my $element_s = "";
                    my $inhLim_s = "";
                    my $inhCat_s = "";
                    if (&ExistsRequiredTag($dsq_ph,'DSM_XDI_FID_INHIBITED_BY_DSQ_NAME',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $element_s = $dsq_ph->{DSM_XDI_FID_INHIBITED_BY_DSQ_NAME}->{content};
                        &CheckElementNameRef($element_s,'DSQ','DSM_XDI_FID_INHIBITED_BY_DSQ_NAME',
                                             $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    if (&ExistsRequiredTag($dsq_ph,'DSM_XDI_FID_INHIBITED_BY_DSQ_LIMIT',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $inhLim_s = $dsq_ph->{DSM_XDI_FID_INHIBITED_BY_DSQ_LIMIT}->{content};
                        &CheckRange($inhLim_s,'DSM_XDI_FID_INHIBITED_BY_DSQ_LIMIT',
                                        $fidName_s . " (inhibit with $element_s)",$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    if (&ExistsRequiredTag($dsq_ph,'DSM_XDI_FID_INHIBITED_BY_DSQ_CATEGORY',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $inhCat_s = $dsq_ph->{DSM_XDI_FID_INHIBITED_BY_DSQ_CATEGORY}->{content};
                        &CheckSelection($inhCat_s,'DSM_XDI_FID_INHIBITED_BY_DSQ_CATEGORY',
                                        $fidName_s . " (inhibit with $element_s)",$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    $inh_s .= $element_s . "(" . $inhLim_s . "){" . $inhCat_s . "},";
                }
            }
            #remove last ","
            $inh_s =~ s/,$//;
            if ($inh_s ne "")
            {
                $FID_h{DSM_IS_INHIBITED_BY}->{content} = $inh_s;
            }
            my $decentralVal_s = 'no';
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_FID_DECENTRAL_VAL',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $FID_h{DSM_FID_DECENTRAL_VAL}->{content} =
                    &CheckBool($curPtr_ph->{DSM_XDI_FID_DECENTRAL_VAL}->{content},'DSM_XDI_FID_DECENTRAL_VAL',
                               $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                if ($FID_h{DSM_FID_DECENTRAL_VAL}->{content})
                {
                    if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_FID_DECENTRAL_KERNEL_FID',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        foreach my $kernelFId_ph (@{$curPtr_ph->{DSM_XDI_FID_DECENTRAL_KERNEL_FID}})
                        {
                            &CheckElementNameRef($kernelFId_ph->{content},'FID','DSM_XDI_FID_DECENTRAL_KERNEL_FID',
                                                 $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                            my %dsmKernelFId_h = ();
                            $dsmKernelFId_h{content} = $kernelFId_ph->{content};
                            push @{$FID_h{DSM_FID_DECENTRAL_KERNEL_FID}}, \%dsmKernelFId_h;
                        }
                    }
                }
                else
                {
                    if (safeExists($curPtr_ph, ['DSM_XDI_FID_DECENTRAL_KERNEL_FID']))
                    {
                        Error('DSM_Gen_TagNotSup',
                              "In definition of $fidName_s: DSM_FID_DECENTRAL_VAL set to \"no\", but DSM_XDI_FID_DECENTRAL_KERNEL_FID defined.",
                              $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
            }
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_FID_SCHED_MODE',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $FID_h{DSM_FID_SCHEDULING}->{DSM_SCHEDULING_MODE}->{content} = $curPtr_ph->{DSM_XDI_FID_SCHED_MODE}->{content};
                &CheckSelection($curPtr_ph->{DSM_XDI_FID_SCHED_MODE}->{content},'DSM_XDI_FID_SCHED_MODE',
                                $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                if ($curPtr_ph->{DSM_XDI_FID_SCHED_MODE}->{content} ne 'INHIBIT_ONLY')
                {
                    if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_FID_ON_TESTER_DEMAND',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $FID_h{DSM_FID_SCHEDULING}->{DSM_ON_TESTER_DEMAND}->{content} =
                            $checkSelection_h{DSM_XDI_FID_ON_TESTER_DEMAND}->{$curPtr_ph->{DSM_XDI_FID_ON_TESTER_DEMAND}->{content}};
                        &CheckSelection($curPtr_ph->{DSM_XDI_FID_ON_TESTER_DEMAND}->{content},'DSM_XDI_FID_ON_TESTER_DEMAND',
                                        $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    #required field, might be missing due to system constants => no error when missing
                    if (safeExists($curPtr_ph, ['DSM_XDI_FID_EXCL']))
                    {
                        foreach my $exclFid_ph (@{$curPtr_ph->{DSM_XDI_FID_EXCL}})
                        {
                            if ($exclFid_ph->{content} ne '')
                            {
                                my %dsmExcl_h = ();
                                $dsmExcl_h{DSM_EXCLUSIV_FID}->{content} = $exclFid_ph->{content};
                                push @{$FID_h{DSM_FID_SCHEDULING}->{DSM_EXCLUSIV_FIDS}}, \%dsmExcl_h;
                                &CheckElementNameRef($exclFid_ph->{content},'FID','DSM_XDI_FID_EXCL',
                                                     $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                            }
                        }
                    }
                    #required field, might be missing due to system constants => no error when missing
                    if (safeExists($curPtr_ph, ['DSM_XDI_FID_ENGINE_MODE']))
                    {
                        foreach my $engMode_ph (@{$curPtr_ph->{DSM_XDI_FID_ENGINE_MODE}})
                        {
                            &CheckSelection($engMode_ph->{content},'DSM_XDI_FID_ENGINE_MODE',
                                            $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                            my %dsmEngMode_h = ();
                            $dsmEngMode_h{DSM_ENGINE_MODE}->{content} = $engMode_ph->{content};
                            push @{$FID_h{DSM_FID_SCHEDULING}->{DSM_ENGINE_MODES}}, \%dsmEngMode_h;
                        }
                    }
                    else
                    {
                        # if tag is missing due to system constants it is assumed,
                        # that the FId should run in all engine modes
                        my %dsmEngMode_h = ();
                        $dsmEngMode_h{DSM_ENGINE_MODE}->{content} = 'ALL';
                        push @{$FID_h{DSM_FID_SCHEDULING}->{DSM_ENGINE_MODES}}, \%dsmEngMode_h;
                    }
                }
                else
                {
                    if (safeExists($curPtr_ph, ['DSM_XDI_FID_ON_TESTER_DEMAND']))
                    {
                        Error('DSM_Gen_TagNotSup',
                              "In definition of $fidName_s: DSM_SCHEDULING_MODE set to \"INHIBIT_ONLY\", but DSM_XDI_FID_ON_TESTER_DEMAND defined.",
                              $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    if (safeExists($curPtr_ph, ['DSM_XDI_FID_EXCL']))
                    {
                        Error('DSM_Gen_TagNotSup',
                              "In definition of $fidName_s: DSM_SCHEDULING_MODE set to \"INHIBIT_ONLY\", but DSM_XDI_FID_EXCL defined.",
                              $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                    if (safeExists($curPtr_ph, ['DSM_XDI_FID_ENGINE_MODE']))
                    {
                        Error('DSM_Gen_TagNotSup',
                              "In definition of $fidName_s: DSM_SCHEDULING_MODE set to \"INHIBIT_ONLY\", but DSM_XDI_FID_ENGINE_MODE defined.",
                              $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
            }
            #required field, might be missing due to system constants => no error when missing
            if (safeExists($curPtr_ph, ['DSM_XDI_FID_IUMPR']))
            {
                my $iumpr_ph = $curPtr_ph->{DSM_XDI_FID_IUMPR};
                if (&ExistsRequiredTag($iumpr_ph,'DSM_XDI_FID_IUMPR_VARIANT',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                {
                    my $iumpr_s = $iumpr_ph->{DSM_XDI_FID_IUMPR_VARIANT}->{content};
                    &CheckSelection($iumpr_s,'DSM_XDI_FID_IUMPR_VARIANT',
                                    $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    if ($iumpr_s eq 'NoIUMPR' || $iumpr_s eq 'Via_DFC_Calibration')
                    {
                        if (safeExists($iumpr_ph, ['DSM_XDI_FID_IUMPR_GRP']))
                        {
                            Error('DSM_Gen_TagNotSup',
                                  "In definition of $fidName_s: DSM_XDI_FID_IUMPR_VARIANT set to \"$iumpr_s\", but DSM_XDI_FID_IUMPR_GRP defined.",
                                  $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                        }
                        if (safeExists($iumpr_ph, ['DSM_XDI_FID_IUMPR_DENOM_PHYRLS']))
                        {
                            Error('DSM_Gen_TagNotSup',
                                  "In definition of $fidName_s: DSM_XDI_FID_IUMPR_VARIANT set to \"$iumpr_s\", but DSM_XDI_FID_IUMPR_DENOM_PHYRLS defined.",
                                  $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                        }
                    }
                    elsif ($iumpr_s eq 'API')
                    {
                        $FID_h{DSM_FID_IUMPR}->{DSM_NUM_RELEASE}->{content} = 'API';
                        if (&ExistsRequiredTag($iumpr_ph,'DSM_XDI_FID_IUMPR_GRP',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                        {
                            $FID_h{DSM_FID_IUMPR}->{DSM_IUMPR_GROUP}->{content} =
                                $iumpr_ph->{DSM_XDI_FID_IUMPR_GRP}->{content};
                            &CheckSelection($iumpr_ph->{DSM_XDI_FID_IUMPR_GRP}->{content},'DSM_XDI_FID_IUMPR_GRP',
                                            $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                        }
                        if (&ExistsRequiredTag($iumpr_ph,'DSM_XDI_FID_IUMPR_DENOM_PHYRLS',$fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                        {
                            &CheckSelection($iumpr_ph->{DSM_XDI_FID_IUMPR_DENOM_PHYRLS}->{content},'DSM_XDI_FID_IUMPR_DENOM_PHYRLS',
                                            $fidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                            $FID_h{DSM_FID_IUMPR}->{DSM_DENOM_PHYRLS}->{content} = $checkSelection_h{'DSM_XDI_FID_IUMPR_DENOM_PHYRLS'}->{$iumpr_ph->{DSM_XDI_FID_IUMPR_DENOM_PHYRLS}->{content}};
                        }
                    }
                    else
                    {
                        #observer, currently not supported
                    }
                }
            }

            # copy FileRef and Module
            $FID_h{FileRef} = $curPtr_ph->{FileRef};
            $FID_h{Module} = $curPtr_ph->{Module};

            # add FID
            push @{$DSM_h{DSM}->{DSM_FID}}, \%FID_h;
        }

        # push the converted information to the DSM-Module
        &conf_process::Push( &WhoAmI(), ["DSM", "DSM_FID"], \@{$DSM_h{DSM}->{DSM_FID}});
    }
}

# converting DTRs
sub ConvertDTR
{
    if (safeExists(\%XDI_h, ['DSM_XDI', 'DSM_XDI_DTR']))
    {
        foreach my $curPtr_ph (@{$XDI_h{DSM_XDI}->{DSM_XDI_DTR}})
        {
            my %DTR_h = ();

            my $dtrName_s = "";
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DTR_NAME',$dtrName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $dtrName_s = $curPtr_ph->{DSM_XDI_DTR_NAME}->{content};
                $DTR_h{ELEMENT_NAME}->{content} = $dtrName_s;
                &CheckElementNameDef($dtrName_s, 'DTR', $curPtr_ph->{FileRef}, $curPtr_ph->{Module});
            }
            #get the long name (if supported by conf_process)
            if(exists &conf_process::GetLongName)
            {
                my $longName_ph = &conf_process::GetLongName($dtrName_s);
                #check if english long name exist
                if (!isEmpty($longName_ph, ['EN']))
                {
                    $DTR_h{DESC}->{content} = $longName_ph->{EN};
                }
                #check if german long name exist
                if (!isEmpty($longName_ph, ['DE']))
                {
                    $DTR_h{DESC_GERMAN}->{content} = $longName_ph->{DE};
                }
            }
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DTR_OBDMID',$dtrName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $DTR_h{DSM_DTR_OBDMID}->{content} = $curPtr_ph->{DSM_XDI_DTR_OBDMID}->{content};
                &CheckRegExpr($curPtr_ph->{DSM_XDI_DTR_OBDMID}->{content},'DSM_XDI_DTR_OBDMID',$dtrName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
            }
            #check for required field, even system constants are allowed, explicit information needed
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DTR_COUNT',$dtrName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {

            	#Even though the function is passed with the error text,the error is genrated only in the case of invalid input
          	    &dsmbas_process::ValidateIntIp("In the DTR definition of ".$curPtr_ph->{DSM_XDI_DTR_NAME}->{content}.",the configuration tag DSM_XDI_DTR_COUNT \n"
	            	                            ."which expects integer value is configured with a non integer value : ".$curPtr_ph->{DSM_XDI_DTR_COUNT}->{content}.".\n"
	                	                        ,\$curPtr_ph->{DSM_XDI_DTR_COUNT}->{content},$curPtr_ph->{FileRef},$curPtr_ph->{Module});


                $DTR_h{DSM_ELEMENT_COUNT}->{content} = $curPtr_ph->{DSM_XDI_DTR_COUNT}->{content};
                &CheckRange($curPtr_ph->{DSM_XDI_DTR_COUNT}->{content},'DSM_XDI_DTR_COUNT',
                            $dtrName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});

            }
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DTR_COMP_INT_REF',$dtrName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $DTR_h{DSM_DTR_COMP_INT_REF}->{content} = $curPtr_ph->{DSM_XDI_DTR_COMP_INT_REF}->{content};
            }
            #DFCs for upper bound
            #required field, might be missing due to system constants => no error when missing
            if (safeExists($curPtr_ph, ['DSM_XDI_DTR_DFC_MAX']))
            {
                foreach my $maxDFC_ph (@{$curPtr_ph->{DSM_XDI_DTR_DFC_MAX}})
                {
                    my $maxDFC_s = $maxDFC_ph->{content};
                    if ($maxDFC_s ne '')
                    {
                        push @{$DTR_h{DSM_DTR_DFC_MAX}}, $maxDFC_ph;
                        &CheckElementNameRef($maxDFC_s,'DFC','DSM_XDI_DTR_DFC_MAX',
                                             $dtrName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
            }
            #DFCs for lower bound
            #required field, might be missing due to system constants => no error when missing
            if (safeExists($curPtr_ph, ['DSM_XDI_DTR_DFC_MIN']))
            {
                foreach my $minDFC_ph (@{$curPtr_ph->{DSM_XDI_DTR_DFC_MIN}})
                {
                    my $minDFC_s = $minDFC_ph->{content};
                    if ($minDFC_s ne '')
                    {
                        push @{$DTR_h{DSM_DTR_DFC_MIN}}, $minDFC_ph;
                        &CheckElementNameRef($minDFC_s,'DFC','DSM_XDI_DTR_DFC_MIN',
                                             $dtrName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
            }
            #optional
            if (safeExists($curPtr_ph, ['DSM_XDI_DTR_DTRM6LEGACY']))
            {
                $DTR_h{DSM_DTRM6GS_ARRAY}->{content} = $curPtr_ph->{DSM_XDI_DTR_DTRM6LEGACY}->{content};
            }

            #input of DSM_DTR_CHECK not possible via XDI, 'none' prevents a warning from the DSM script
            $DTR_h{DSM_DTR_CHECK}->{content} = 'none';

            # copy FileRef and Module
            $DTR_h{FileRef} = $curPtr_ph->{FileRef};
            $DTR_h{Module} = $curPtr_ph->{Module};

            # add DTR
            push @{$DSM_h{DSM}->{DSM_DTR}}, \%DTR_h;
        }

        # push the converted information to the DSM-Module
        &conf_process::Push( &WhoAmI(), ["DSM", "DSM_DTR"], \@{$DSM_h{DSM}->{DSM_DTR}});
    }
}

# converting DTRGs
sub ConvertDTRG
{
    if (safeExists(\%XDI_h, ['DSM_XDI', 'DSM_XDI_DTRG']))
    {
        foreach my $curPtr_ph (@{$XDI_h{DSM_XDI}->{DSM_XDI_DTRG}})
        {
            my %DTRG_h = ();

            my $dtrgName_s = "";

            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DTRG_NAME',$dtrgName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $dtrgName_s = $curPtr_ph->{DSM_XDI_DTRG_NAME}->{content};
                $DTRG_h{ELEMENT_NAME}->{content} = $dtrgName_s;
                #special case for legacy triggers
                #they have a different naming convention: \w_17
                if (!($dtrgName_s =~ m/_17$/))
                {
                    &CheckElementNameDef($dtrgName_s, 'DTRG', $curPtr_ph->{FileRef}, $curPtr_ph->{Module});
                }
            }
            #get the long name (if supported by conf_process)
            if(exists &conf_process::GetLongName)
            {
                my $longName_ph = &conf_process::GetLongName($dtrgName_s);
                #check if english long name exist
                if (!isEmpty($longName_ph, ['EN']))
                {
                    $DTRG_h{DESC}->{content} = $longName_ph->{EN};
                }
                #check if german long name exist
                if (!isEmpty($longName_ph, ['DE']))
                {
                    $DTRG_h{DESC_GERMAN}->{content} = $longName_ph->{DE};
                }
            }
            if (&ExistsRequiredTag($curPtr_ph,'DSM_XDI_DTRG_TYPE',$dtrgName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $DTRG_h{DSM_DTRG_TYPE}->{content} = $curPtr_ph->{DSM_XDI_DTRG_TYPE}->{content};
                &CheckSelection($curPtr_ph->{DSM_XDI_DTRG_TYPE}->{content},'DSM_XDI_DTRG_TYPE',
                                $dtrgName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});

            }

            # copy FileRef and Module
            $DTRG_h{FileRef} = $curPtr_ph->{FileRef};
            $DTRG_h{Module} = $curPtr_ph->{Module};

            # add DTRG
            push @{$DSM_h{DSM}->{DSM_DTRG}}, \%DTRG_h;
        }

        # push the converted information to the DSM-Module
        &conf_process::Push( &WhoAmI(), ["DSM", "DSM_DTRG"], \@{$DSM_h{DSM}->{DSM_DTRG}});
    }
}


################################################################################
# functions to check the input
################################################################################

#check if a required tag exists
sub ExistsRequiredTag
{
    my $data_ph       = $_[0];
    my $tag_s         = $_[1];
    my $elementName_s = $_[2]; # empty string, if name not known
    my $file_s        = $_[3];
    my $module_s      = $_[4];

    if (exists $data_ph->{$tag_s})
    {
        return 1;
    }
    else
    {
        my $msg_s = "Required tag $tag_s missing";
        if ($elementName_s ne "")
        {
            $msg_s .= " in definition of $elementName_s";
        }
        Error('DSM_Gen_ReqTagMis', $msg_s, $file_s, $module_s);
        return 0;
    }
}

# check the definition of an element name
# incorrect prefix => error
sub CheckElementNameDef
{
    my $input_s      = $_[0]; # element name to check
    my $elementTyp_s = $_[1]; # element type
    my $file_s       = $_[2];
    my $module_s     = $_[3];

    #check for PreFix:
    if (!($input_s =~ m/^($checkElementName_h{$elementTyp_s}->{PREFIX})/))
    {
        &Error('DSM_Gen_Name',
               "$elementTyp_s name >$input_s< does not start with $checkElementName_h{$elementTyp_s}->{PREFIX}",
               $file_s,$module_s);
    }
}

# check the reference of an element name
# incorrect prefix => error
sub CheckElementNameRef
{
    my $input_s       = $_[0]; # element name to check
    my $elementTyp_s  = $_[1]; # element type
    my $tag_s         = $_[2]; # tag name
    my $elementName_s = $_[3]; # element name for which the attribute is given
    my $file_s        = $_[4];
    my $module_s      = $_[5];

    #check for PreFix:
    if (!($input_s =~ m/^($checkElementName_h{$elementTyp_s}->{PREFIX})/))
    {
        &Error('DSM_Gen_Name',
               "$elementTyp_s name >$input_s< in $tag_s of $elementName_s "
              ."does not start with $checkElementName_h{$elementTyp_s}->{PREFIX}",
               $file_s,$module_s);
    }
}


# check selection for valid input
sub CheckSelection
{
    my $input_s       = $_[0]; # value to check
    my $selection_s   = $_[1]; # tag name
    my $elementName_s = $_[2]; # element name for which the attribute is given
    my $file_s        = $_[3];
    my $module_s      = $_[4];

    if (!(exists $checkSelection_h{$selection_s}->{$input_s}))
    {
        #generate the list of supported values:
        my $supValues_s = "";
        foreach my $value_s (sort keys %{$checkSelection_h{$selection_s}})
        {
            $supValues_s .= "\n    $value_s";
        }
        &Error('DSM_Gen_InvContent',
               "Value >$input_s< for $selection_s in definition of $elementName_s is not allowed\n"
              ."Supported values:$supValues_s",
                $file_s,$module_s);
    }
}

# check range (numeric, integer)
sub CheckRange
{
    my $input_s       = $_[0]; # value to check
    my $tag_s         = $_[1]; # tag name
    my $elementName_s = $_[2]; # element name for which the attribute is given
    my $file_s        = $_[3];
    my $module_s      = $_[4];

    &CheckRangeMinMax($input_s,
                      $checkRange_h{$tag_s}->{MIN},
                      $checkRange_h{$tag_s}->{MAX},
                      $tag_s,
                      $elementName_s,
                      $file_s,
                      $module_s);
}

# check range between min and max(numeric, integer)
sub CheckRangeMinMax
{
    my $input_s       = $_[0]; # value to check
    my $min_s         = $_[1];
    my $max_s         = $_[2];
    my $tag_s         = $_[3]; # tag name
    my $elementName_s = $_[4]; # element name for which the attribute is given
    my $file_s        = $_[5];
    my $module_s      = $_[6];

    #check for non-digit characters
    if ($input_s eq '')
    {
        &Error('DSM_Gen_InvContent',
               "Value for $tag_s in definition of $elementName_s is empty\n"
              ."Only numbers are allowed.",
                $file_s,$module_s);
    }
    elsif ($input_s =~ m/\D/)
    {
        &Error('DSM_Gen_InvContent',
               "Value >$input_s< for $tag_s in definition of $elementName_s contains invalid characters\n"
              ."Only numbers are allowed.",
                $file_s,$module_s);
    }
    elsif (   ($input_s > $max_s)
            || ($input_s < $min_s) )
    {
        &Error('DSM_Gen_InvContent',
               "Value >$input_s< for $tag_s in definition of $elementName_s is out of range.\n"
              ."Only values between $min_s and $max_s are allowed.",
                $file_s,$module_s);
    }
    else
    {
        #input OK
    }
}

# check bool value
sub CheckBool
{
    my $input_s       = $_[0]; # value to check
    my $tag_s         = $_[1]; # tag name
    my $elementName_s = $_[2]; # element name for which the attribute is given
    my $file_s        = $_[3];
    my $module_s      = $_[4];

    my %bool_h = (
                    'yes'  => 1,
                    'no' => 0
                  );

    my $ret_s = "";

    if (exists $bool_h{$input_s})
    {
        $ret_s = $bool_h{$input_s}
    }
    else
    {
        &Error('DSM_Gen_InvContent',
               "Value >$input_s< for $tag_s in definition of $elementName_s is invalid.\n"
              ."Only \"yes\" and \"no\" are allowed.",
                $file_s,$module_s);
    }
    return $ret_s;
}

# check for valid input based on a regular expression
sub CheckRegExpr
{
    my $input_s       = $_[0]; # value to check
    my $tag_s         = $_[1]; # tag name
    my $elementName_s = $_[2]; # element name for which the attribute is given
    my $file_s        = $_[3];
    my $module_s      = $_[4];

    if (!($input_s =~ m/^($checkRegExpr_h{$tag_s})$/))
    {
        &Error('DSM_Gen_InvContent',
               "Value >$input_s< for $tag_s in definition of $elementName_s is not allowed.\n"
              ."Value must match to the regular expression $checkRegExpr_h{$tag_s}",
                $file_s,$module_s);
    }
}

# Function to check if given value is empty.
sub isEmpty
{
    my $current = $_[0];
    my @keys = @{$_[1]};

    foreach my $key (@keys)
    {
        if (!exists $current->{$key})
        {
            return 1;
        }

        $current = $current->{$key};
    }

    return $current eq '';
}

# Function to check if key exists in hash, avoiding autovivification.
sub safeExists
{
    my $current = $_[0];
    my @keys = @{$_[1]};

    foreach my $key (@keys)
    {
        if (!exists $current->{$key})
        {
            return 0;
        }

        $current = $current->{$key};
    }

    return 1;
}

# anonymous function
{
  1;
}

