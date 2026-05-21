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

package rba_IoSigFsc_Library;

# Exporter provides an easy way for exporting functions
# everything in @EXPORT will be exported by default to the importers namespace
# everything in @EXPORT_OK must be requested explicitly
# %EXPORT_TAGS can define sets of exports that can be selected via a key
use base qw(Exporter);

# export some basic functions by default
our @EXPORT =
qw(

    addValue2hash
    addArray2hash
    cfg
    exitErr
    getAllResources
    getAvailableHwConfig
    getContainer
    getContainers
    getParam
    reportEntry
    reportHeadline
    WhoAmI
);

# everything exported by default
our @EXPORT_OK   = ();
our %EXPORT_TAGS = (ALL => [@EXPORT, @EXPORT_OK]);

#----------------------------------------------------------------------------------------------------------------------
use strict;
use warnings;

#**********************************************************************************************************************
# Module global definitions
#**********************************************************************************************************************

#======================================================================================================================
# global constants
#----------------------------------------------------------------------------------------------------------------------
use constant OPTIONAL_PARAM  => 1;
use constant MANDATORY_PARAM => 0;

use constant VSENSES         => ('VSENSE1', 'VSENSE2', 'VSENSE3', 'VSENSE4', 'VSENSE5', 'VSENSE6'                   );
use constant STARTPINS       => ('Start1',  'Start2',  'Start3',  'Start4',  'Start5',  'Start6', 'Start7', 'Start8');
use constant FLAGPINS        => ('Flag0',   'Flag1',   'Flag2',   'Flag3',   'Flag4'                                );
use constant HIGHSIDES       => ('HS1',     'HS2',     'HS3',     'HS4',     'HS5',     'HS6',    'HS7'             );
use constant LOWSIDES        => ('LS1',     'LS2',     'LS3',     'LS4',     'LS5',     'LS6',    'LS7',    'LS8'   );
use constant AOUTS           => ('OA1',     'OA2',     'OA3'                                                        );
use constant DBG             => ('DBG'                                                                              );
use constant IRQ             => ('IRQ'                                                                              );

sub getAllResources { return(AOUTS, DBG, FLAGPINS, HIGHSIDES, IRQ, LOWSIDES, STARTPINS, VSENSES); }

#**********************************************************************************************************************
# Module configuration
# This function returns the whole module configuration, every configuration of the module is done here
#**********************************************************************************************************************
sub cfg
{
    my $cfg_ph =
    {
        # Supported components we know in our .bamf file
        SUPPORTED_SUBCMPS =>
        [
            ['KEY',                'SHORTNAME', 'SIGNAME'   ],
            ['rba_IoExtFscDcdc',   'DCDC',      'DCDC'      ],
            ['rba_IoExtFscDosVlv', 'DOSVLV',    'DOSVLV'    ],
            ['rba_IoExtFscHlfBr',  'HLFBR',     'HLFBR'     ],
            ['rba_IoExtFscInjS',   'INJ',       'INJS'      ],
            ['rba_IoExtFscProVlv', 'PROVLV',    'PROVLV'    ],
            ['rba_IoExtFscQcv',    'QCV',       'QCV'       ],
            ['rba_IoExtFscSps',    'SPS',       'SPS'       ],
        ],
        ARRAYS =>
        [
            ['KEY',         'NAME',                                 'SIZE',                             'TYPE'                                              ],
            ['HWCONFIG',    WhoAmI() . '_Prv_<ID>_HwConfig_cau8',   uc(WhoAmI()) . '_NR_OF_HWCONFIG',   'const uint8'                                       ],
            ['ID',          WhoAmI() . '_Prv_IdArray_acpcst',       uc(WhoAmI()) . '_NR_OF_CONFIGSETS', 'const ' . WhoAmI() . '_Prv_PbConfig_tst * const'   ],
        ],
        STRUCTS =>
        [
            ['KEY',     'NAME',                                 'TYPE'                                      ],
            ['PBCFG',   WhoAmI() . '_Prv_<ID>_PbConfig_cst',    'const ' . WhoAmI() . '_Prv_PbConfig_tst'   ],
        ],
        FILES =>
        [
            ['KEY',             'DAT'                                       ],
            ['CFG_INL_H_TMPL',  WhoAmI() . '_Cfg_Inl.ht'                    ],
            ['CFG_INL_H_OUT',   WhoAmI() . '_Cfg_Inl.h'                     ],
            ['CFG_H_TMPL',      WhoAmI() . '_Cfg.ht'                        ],
            ['CFG_H_OUT',       WhoAmI() . '_Cfg.h'                         ],
            ['PBCFG_H_TMPL',    WhoAmI() . '_PbCfg.ht'                      ],
            ['PBCFG_H_OUT',     WhoAmI() . '_PbCfg.h'                       ],
            ['PBCFG_C_TMPL',    WhoAmI() . '_PbCfg.ct'                      ],
            ['PBCFG_C_OUT',     WhoAmI() . '_PbCfg.c'                       ],
            ['INPUT_OUT',       WhoAmI() . '_Input.txt'                     ],
            ['REPORT_OUT',      WhoAmI() . '_report.txt'                    ]
        ],
        FUNCTIONS =>
        [
            ['KEY',       'PARAM_NAME',     'PARAM_TYPE'  ],
            ['InitVar',   'xValue_s32',     'sint32'      ],
            ['SetVar',    'xValue_s32',     'sint32'      ],
            ['GetVar',    'xValue_ps32',    'sint32 *'    ],
            ['InitDSet',  'xDataSource_pv', 'const void *'],
            ['SetDSet',   'xDataSource_pv', 'const void *'],
            ['GetDSet',   'xDataDest_pv',   'void *'      ],
            ['GetDiag',   'xValue_pu32',    'uint32 *'    ],
            ['GetConfig', 'xValue_ps32',    'sint32 *'    ]
        ],
        CONTAINERS =>
        [
            ['KEY',            'TAG',                    'IMPORTANCE'   ],
            ['GENERAL',        WhoAmI().'_General',      MANDATORY_PARAM],
            ['CFG_SET',        WhoAmI().'_ConfigSet',    OPTIONAL_PARAM ],
            ['CFG_SET_HWCONF', WhoAmI().'_HwConfSignal', OPTIONAL_PARAM ],
            ['SUBCMP',         WhoAmI().'_Subcmp',       OPTIONAL_PARAM ],
            ['SUBCMP_SIG',     WhoAmI().'_Signal',       OPTIONAL_PARAM ],
            ['SUBCMP_DEF',     WhoAmI().'_Define',       OPTIONAL_PARAM ]
        ],
        PARAMS =>
        [
            ['KEY',                  'TAG',                            'IMPORTANCE',    'EXTRACTOR'          ],
            ['GENERAL_DEV_ERR_DTCT', WhoAmI().'_DevErrorDetect',       MANDATORY_PARAM, \&getEcuConfBoolValue],
            ['GENERAL_VER_INF_API',  WhoAmI().'_VersionInfoApi',       MANDATORY_PARAM, \&getEcuConfBoolValue],
            ['CFG_SET_NAME',         WhoAmI().'_ConfigSet__KEY',       MANDATORY_PARAM, \&getPostBuildSuffix ],
            ['CFG_SET_HWCONF_NAME',  WhoAmI().'_HwConfSignal__KEY',    MANDATORY_PARAM, \&getEcuConfValue    ],
            ['CFG_SET_HWCONF_BNK',   WhoAmI().'_HwConfSignalBank',     OPTIONAL_PARAM,  \&getEcuConfIntValue ],
            ['CFG_SET_HWCONF_DEV',   WhoAmI().'_HwConfSignalDevChSeq', MANDATORY_PARAM, \&getDev             ],
            ['SUBCMP_NAME',          WhoAmI().'_Subcmp__KEY',          MANDATORY_PARAM, \&getEcuConfValue    ],
            ['SUBCMP_SIG_PRV',       WhoAmI().'_Signal__KEY',          MANDATORY_PARAM, \&getEcuConfValue    ],
            ['SUBCMP_SIG_PUB',       WhoAmI().'_SignalAlias',          OPTIONAL_PARAM,  \&getEcuConfValue    ],
            ['SUBCMP_SIG_TYP',       WhoAmI().'_SignalType',           MANDATORY_PARAM, \&getEcuConfArray    ],
            ['SUBCMP_DEF_PRV',       WhoAmI().'_Define__KEY',          MANDATORY_PARAM, \&getEcuConfValue    ],
            ['SUBCMP_DEF_PUB',       WhoAmI().'_DefineAlias',          OPTIONAL_PARAM,  \&getEcuConfValue    ]
        ],
        HW =>
        [
            ['KEY',                            'REPORT',         'IMPORTANCE',    'RESERVATOR', 'PUSH_TARGET', 'PUBLIC_NAME', 'EXTRACTOR'           ],
            [WhoAmI().'_HwConfSignalAOut',     'Analog out',     OPTIONAL_PARAM,  1,            'AOut',        'AOUT',        \&getEcuConfEnumValue ],
            [WhoAmI().'_HwConfSignalBSFet',    'Booster FET',    OPTIONAL_PARAM,  1,            'BSFet',       'BSFET',       \&getEcuConfEnumValue ],
            [WhoAmI().'_HwConfSignalDevChSeq', 'Sequencer',      MANDATORY_PARAM, 1,            undef,         undef,         \&getChaSeq           ],
            [WhoAmI().'_HwConfSignalEnable',   'Enable Pin',     OPTIONAL_PARAM,  1,            'Enable',      'ENABLE',      \&getEcuConfEnumValue ],
            [WhoAmI().'_HwConfSignalHSFet',    'High side FET',  OPTIONAL_PARAM,  1,            'HSFet',       'HSFET',       \&getEcuConfEnumValue ],
            [WhoAmI().'_HwConfSignalLSFet',    'Low side FET',   OPTIONAL_PARAM,  1,            'LSFet',       'LSFET',       \&getEcuConfEnumValue ],
            [WhoAmI().'_HwConfSignalLnkSig',   'Linked signals', OPTIONAL_PARAM,  0,            'LnkSig',      undef,         \&getEcuConfArray     ],
            [WhoAmI().'_HwConfSignalSense',    'Current sense',  OPTIONAL_PARAM,  1,            'Sense',       'SENSE',       \&getEcuConfEnumValue ],
            [WhoAmI().'_HwConfSignalStart',    'Start signal',   OPTIONAL_PARAM,  1,            'Start',       'START',       \&getEcuConfEnumValue ],
            [WhoAmI().'_HwConfSignalState',    'State signal',   OPTIONAL_PARAM,  1,            'State',       'STATE',       \&getEcuConfEnumValue ]
        ],
        ENUMS =>
        [
            ['KEY',                          'LITERALS'                             ],
            [WhoAmI().'_HwConfSignalAOut',   [AOUTS                               ] ],
            [WhoAmI().'_HwConfSignalBSFet',  [HIGHSIDES, LOWSIDES                 ] ],
            [WhoAmI().'_HwConfSignalEnable', [STARTPINS, FLAGPINS, IRQ, DBG, AOUTS] ],
            [WhoAmI().'_HwConfSignalHSFet',  [HIGHSIDES, LOWSIDES                 ] ],
            [WhoAmI().'_HwConfSignalLSFet',  [LOWSIDES                            ] ],
            [WhoAmI().'_HwConfSignalSense',  [VSENSES                             ] ],
            [WhoAmI().'_HwConfSignalStart',  [STARTPINS, FLAGPINS                 ] ],
            [WhoAmI().'_HwConfSignalState',  [STARTPINS, FLAGPINS, IRQ, DBG, AOUTS] ],
        ],
        SIGNAL_ENUM             => WhoAmI() . '_Signal_ten',
        # COMMENT OUT REASON: HWCONFIG INTERFACE NOT YET PUBLISHED
        # BEGIN
        # HARDWARE_DEFINE_INVALID => uc(WhoAmI() . '_HWCONFIG_INVALID'),
        # END
    };

    # Create a hash reference out of the configuration tables
    # Background: it is more clear to denote in array references
    # But in the code hash references are more useful because we do not know the index of some special value
    # There the following code transfers the configuration table in a better readable hash reference
    # The first entry is used as key
    my $result_ph = {};
    foreach my $tblKey_s (sort(keys(%$cfg_ph)))
    {
        if(not( ref($cfg_ph->{$tblKey_s}) =~ m/ARRAY/i ))
        {
            $result_ph->{$tblKey_s} = $cfg_ph->{$tblKey_s};
            next;
        }

        my $tbl_pa = $cfg_ph->{$tblKey_s};
        next if(@$tbl_pa < 2);

        for(my $i = 1; $i < @$tbl_pa; $i++)
        {
            for(my $j = 1; $j < @{$tbl_pa->[$i]}; $j++)
            {
                $result_ph->{$tblKey_s}->{ $tbl_pa->[$i]->[0] }->{ $tbl_pa->[0]->[$j] } = $tbl_pa->[$i]->[$j];
            }
        }
    }

    return($result_ph);
}


#**********************************************************************************************************************
# basic functions
#**********************************************************************************************************************
sub WhoAmI
{
    return('rba_IoSigFsc'); # Try to use this everywhere in the whole module with single source here
}

#======================================================================================================================
# get a single, raw EcuConf-Value
#----------------------------------------------------------------------------------------------------------------------
sub getEcuConfValue
{
    #..................................................................................................................
    # get parameters
    my $config_ph   = $_[0];          # get pointer to config-hash
    my %config_h    = %$config_ph;    # get hash out of pointer to hash

    my $tagName_s   = $_[1];          # get name of the tag to parse

    my $optional_s  = OPTIONAL_PARAM; # get type of conf-value, if missing --> optional
    if( @_ > 0 )
    {
        $optional_s = $_[2];
    }

    #..................................................................................................................
    my $confValue_s = undef;
    if( exists $config_h{ $tagName_s } )
    {
        $confValue_s = $config_h{ $tagName_s }{content};
    }
    elsif( $optional_s != OPTIONAL_PARAM )
    {
        # missing mandatory parameter
        exitErr(["Missing mandatory item '$tagName_s'"]);
    }
    else
    {
        # optional parameter, nothing todo
    }

    return $confValue_s;
}

#======================================================================================================================
# get multiple, raw EcuConf-Value
#----------------------------------------------------------------------------------------------------------------------
sub getEcuConfArray
{
    #..................................................................................................................
    # get parameters
    my $config_ph   = $_[0];          # get pointer to config-hash
    my %config_h    = %$config_ph;    # get hash out of pointer to hash

    my $tagName_s   = $_[1];          # get name of the tag to parse

    my $optional_s  = OPTIONAL_PARAM; # get type of conf-value, if missing --> optional
    if( @_ > 0 )
    {
        $optional_s = $_[2];
    }

    #..................................................................................................................
    my @confValue_a = ();
    if( exists $config_h{ $tagName_s } )
    {
        foreach my $confValue_ph ( sort({ $a->{content} cmp $b->{content} } @{$config_h{ $tagName_s }}) )
        {
            push(@confValue_a, $confValue_ph->{content});
        }
    }
    elsif( $optional_s != OPTIONAL_PARAM )
    {
        # missing mandatory parameter
        exitErr(["Missing mandatory item '$tagName_s'"]);
    }
    else
    {
        # optional parameter, nothing todo
    }

    return \@confValue_a;
}

#======================================================================================================================
# Get the device nr from a string like DEV\d+CH\d+SEQ\d+ or DEV\d+_NONE
#----------------------------------------------------------------------------------------------------------------------
sub getDev
{
    my $config_ph = $_[0];
    my $tag_s     = $_[1];
    my $opt_s     = OPTIONAL_PARAM;
    if(@_ > 2)
    {
        $opt_s = $_[2];
    }

    my $confValue_s = getEcuConfValue( $config_ph, $tag_s, $opt_s );

    return(undef) if( !defined($confValue_s) && ($opt_s == OPTIONAL_PARAM) );
    return($1)    if( $confValue_s =~ m/DEV(\d+)CH\d+SEQ\d+/i              );
    return($1)    if( $confValue_s =~ m/DEV(\d+)_NONE/i                    );

    exitErr([
        "Expecting format DEV\\d+CH\\d+SEQ\\d+ or DEV\\d+_NONE for tag '$tag_s'",
        "--> check configuration of I/O Signals: 'rba_IoSigFsc_ConfigSet'"
    ]);
}

#======================================================================================================================
# Get the CH\d+SEQ\d+ define from a DEV\d+CH\d+SEQ\d+ or DEV\d_NONE (-> undef) string
#----------------------------------------------------------------------------------------------------------------------
sub getChaSeq
{
    my $config_ph = $_[0];
    my $tag_s     = $_[1];
    my $opt_s     = OPTIONAL_PARAM;
    if(@_ > 2)
    {
        $opt_s = $_[2];
    }

    my $confValue_s = getEcuConfValue( $config_ph, $tag_s, $opt_s );

    return(undef) if( !defined($confValue_s)  && ($opt_s == OPTIONAL_PARAM) );
    return($1)    if( $confValue_s =~ m/DEV\d+(CH\d+SEQ\d+)/i               );
    return(undef) if( $confValue_s =~ m/DEV\d+_NONE/i                       );

    exitErr([
        "Expecting format DEV\\d+CH\\d+SEQ\\d+ or DEV\\d+_NONE for tag '$tag_s'",
        "--> check configuration of I/O Signals: 'rba_IoSigFsc_ConfigSet'"
    ]);
}

#======================================================================================================================
# get a EcuConf-Interger-Value
#----------------------------------------------------------------------------------------------------------------------
sub getEcuConfIntValue
{
    #..................................................................................................................
    # get parameters
    my $config_ph   = $_[0];           # get pointer to config-hash
    my %config_h    = %$config_ph;     # get hash out of pointer to hash

    my $tagName_s   = $_[1];           # get name of the tag to parse

    my $optional_s  = OPTIONAL_PARAM;  # get type of conf-value, if missing --> optional
    if( @_ > 0 )
    {
        $optional_s = $_[2];
    }

    #..................................................................................................................
    my $confValue_s = getEcuConfValue( $config_ph, $tagName_s, $optional_s );
    if( defined $confValue_s )
    {
        (my $int_s ) = $confValue_s =~ m/\s*(\d+)\s*/;
        if( defined $int_s )
        {
            $confValue_s = $int_s; # assign to get pure integer, without any white spaces
        }
        else
        {
            exitErr([
                "Value of config tag is wrong",
                "    Tag   : '$tagName_s'",
                "    Value : '$confValue_s' --> expected is an integer value!",
                "--> check configuration of I/O Signals: 'rba_IoSigFsc_ConfigSet'"
            ]);
        }
    }

    return $confValue_s;
}

#======================================================================================================================
# get a single EcuConf-Enum-Value
#----------------------------------------------------------------------------------------------------------------------
sub getEcuConfEnumValue
{
    #..................................................................................................................
    # get parameters
    my $config_ph     = $_[0]; # get pointer to config-hash
    my $tagName_s     = $_[1]; # get name of the tag to parse
    my $opt_s         = (@_ > 2) ? ($_[2]) : (OPTIONAL_PARAM);
    my $enumValues_pa = cfg()->{ENUMS}{$tagName_s}{LITERALS};

    #..................................................................................................................
    my $confValue_s = getEcuConfValue( $config_ph, $tagName_s, $opt_s );
    if( defined $confValue_s )
    {
        unless( grep( { $confValue_s eq $_ }  @$enumValues_pa ) )
        {
            my $valuesStr = join(',', @$enumValues_pa);
            exitErr([
                "value of config tag is wrong",
                "       Tag   : ".$tagName_s,
                "       Value : ".$confValue_s." --> not supported!",
                "",
                "       Please use one of the following values:",
                "       ".$valuesStr,
                "       (exact string is required, take also care about upper and lowercase letters!)",
                "   --> check configuration of I/O Signals: 'rba_IoSigFsc_ConfigSet'"
            ]);
        }
    }

    return($confValue_s);
}

#======================================================================================================================
# get the post build suffix
#----------------------------------------------------------------------------------------------------------------------
sub getPostBuildSuffix
{
    #..................................................................................................................
    # get parameters
    my $config_ph     = $_[0]; # get pointer to config-hash
    my $tagName_s     = $_[1]; # get name of the tag to parse
    my $opt_s         = (@_ > 2) ? ($_[2]) : (OPTIONAL_PARAM);

    #..................................................................................................................
    my $confValue_s = getEcuConfValue( $config_ph, $tagName_s, $opt_s );
    my $selfName_s  = WhoAmI();
    my $pbSuffix_s  = undef;

    #..................................................................................................................
    if(defined($confValue_s))
    {
        if($confValue_s =~ m/^${selfName_s}_ConfigSet$/)
        {
            $pbSuffix_s = "";
        }
        elsif($confValue_s =~ m/^${selfName_s}_ConfigSet(_.+)$/)
        {
            $pbSuffix_s = $1;
        }
        else
        {
            exitError([
                "'$confValue_s' is no a valid post build configuration name.",
                "Valid names are $selfName_s or $selfName_s<PostbuildName>."
            ]);
        }
    }

    return($pbSuffix_s);
}

#======================================================================================================================
# get a single EcuConf-Boolean-Value
#----------------------------------------------------------------------------------------------------------------------
sub getEcuConfBoolValue
{
    #..................................................................................................................
    # get parameters
    my $config_ph   = $_[0];          # get pointer to config-hash
    my $tagName_s   = $_[1];          # get name of the tag to parse
    my $optional_s  = OPTIONAL_PARAM; # get type of conf-value, if missing --> optional
    if( @_ > 0 )
    {
        $optional_s = $_[2];
    }

    my $enums_ph =
    {
       'FALSE' => 'false',
       'False' => 'false',
       'false' => 'false',
       '0'     => 'false',
       'TRUE'  => 'true',
       'True'  => 'true',
       'true'  => 'true',
       '1'     => 'true',
    };

    my $val_s = getEcuConfValue($config_ph, $tagName_s, $optional_s);
    if(defined( $enums_ph->{$val_s} ))
    {
        return( $enums_ph->{$val_s} );
    }
    else
    {
        exitErr(["Tag '$tagName_s' should be a boolean value but is '$val_s'"]);
    }
}

#======================================================================================================================
# add component to config hash, which later will be pushed to an other module
#----------------------------------------------------------------------------------------------------------------------
sub addValue2hash
{
    my $destHash_ph = $_[0]; # get pointer to hash, where the value should be added
    my $key_s       = $_[1]; # key for hash value
    my $value_s     = $_[2]; # value

    #..................................................................................................................
    if( defined $value_s )
    {
        $$destHash_ph{ $key_s } = { content => $value_s };
    }
    else
    {
        # optional value, nothing todo
    }
}

#======================================================================================================================
# add component to config hash, which later will be pushed to an other module
#----------------------------------------------------------------------------------------------------------------------
sub addArray2hash
{
    my $destHash_ph = $_[0]; # get pointer to hash, where the value should be added
    my $key_s       = $_[1]; # key for hash value
    my $array_pa    = $_[2]; # reference to array

    #..................................................................................................................
    if( defined $array_pa )
    {
        foreach my $arrayValue_s ( sort({ $a cmp $b} @{$array_pa}) )
        {
            push @{$$destHash_ph{ $key_s }}, { content => $arrayValue_s };
        }
    }
    else
    {
        # optional value, nothing todo
    }

}

#======================================================================================================================
# this function takes an array of config sets an returns a list of all used hardware config signals
#----------------------------------------------------------------------------------------------------------------------
sub getAvailableHwConfig
{
    my $configSets_pa = $_[0];

    my $NAME_s = uc(WhoAmI());

    my $allHwConfig_ph = {};
    foreach my $hwConfig_ph (map({$_->getHwConfig}  @{$configSets_pa}))
    {
        foreach my $key_s (keys(%$hwConfig_ph))
        {
            my $prvKey_s = $key_s;
            $prvKey_s    =~ s/$NAME_s/$NAME_s . '_PRV_ID'/e;
            $allHwConfig_ph->{$key_s} = $prvKey_s;
        }
    }

    return($allHwConfig_ph);
}

#======================================================================================================================
# a central function that generates error messages and stops the build framework
#----------------------------------------------------------------------------------------------------------------------
sub exitErr
{
    my $msg_pa = $_[0];
    conf_process::Exit(
        "==========================================================================================" . "\n" .
        "### ERROR: " . shift(@$msg_pa)                                                              . "\n" .
        join("\n", map({ "           " . $_  }  @$msg_pa))                                           . "\n" .
        "=========================================================================================="
    );
}

#======================================================================================================================
# a central function which generates entries in a report
#----------------------------------------------------------------------------------------------------------------------
sub reportEntry
{
    my $indent_s = $_[0];
    my $key_s    = $_[1];
    my $val_s    = defined($_[2]) ? $_[2] : "";

    my $reportFormat_s = "%s%-32s = %s\n";

    my $reportString_s = sprintf($reportFormat_s, ' ' x (4*$indent_s), $key_s, $val_s);
    return($reportString_s);
}

#======================================================================================================================
# a central function which generates headlines in a report
#----------------------------------------------------------------------------------------------------------------------
sub reportHeadline
{
    my $headline_s = $_[0];

    my $headlineFormat_s =
    "----------------------------------------------------------------------\n".
    "%s\n"                                                                    .
    "----------------------------------------------------------------------\n";

    return( sprintf($headlineFormat_s, $headline_s) );
}

#======================================================================================================================
# a function for fetching ecuc values from a container
#----------------------------------------------------------------------------------------------------------------------
sub getContainers
{
    my $ecucValues_ph = $_[0];
    my $ctrKey_s      = $_[1];

    my $tagName_s     = cfg()->{CONTAINERS}{$ctrKey_s}{TAG       } || exitErr(["'$ctrKey_s' is an unknown container"]);
    my $importance_s  = cfg()->{CONTAINERS}{$ctrKey_s}{IMPORTANCE};
    my $ctrName_s     = $tagName_s . '__KEY';

    my @result_a = ();
    if( defined( $ecucValues_ph->{ $tagName_s } ) )
    {
        if( ref($ecucValues_ph->{ $tagName_s }) =~ m/ARRAY/i )
        {
            @result_a = @{ $ecucValues_ph->{ $tagName_s } };
            @result_a = sort(
              { getEcuConfValue($a, $ctrName_s, MANDATORY_PARAM) cmp getEcuConfValue($b, $ctrName_s, MANDATORY_PARAM) }
              @result_a
            );
        }
        else
        {
            push(@result_a, $ecucValues_ph->{ $tagName_s });
        }
    }
    elsif( $importance_s == MANDATORY_PARAM )
    {
        exitErr(["Container '$tagName_s' is MANDATORY but not present!"]);
    }

    return(@result_a);
}

#======================================================================================================================
# a function for fetching only a single container
#----------------------------------------------------------------------------------------------------------------------
sub getContainer
{
    my $ecucValues_ph = $_[0];
    my $ctrKey_s      = $_[1];

    my @containers_a = getContainers($ecucValues_ph, $ctrKey_s);
    if(@containers_a > 1) { exitErr(['Container $ctrKey_s exists more than once']); }

    return($containers_a[0]) if(@containers_a == 1);
    return(undef);
}

#======================================================================================================================
# a function for fetching parameters from ecuc values
#----------------------------------------------------------------------------------------------------------------------
sub getParam
{
    my $ecucValues_ph = $_[0];
    my $param_s       = $_[1];

    my $tagName_s     = cfg()->{PARAMS}{$param_s}{TAG       } || exitErr(["'$param_s' is an unknown parameter"]);
    my $importance_s  = cfg()->{PARAMS}{$param_s}{IMPORTANCE};
    my $fetcher_pc    = cfg()->{PARAMS}{$param_s}{EXTRACTOR };

    return( $fetcher_pc->($ecucValues_ph, $tagName_s, $importance_s) );
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
    1;
}
