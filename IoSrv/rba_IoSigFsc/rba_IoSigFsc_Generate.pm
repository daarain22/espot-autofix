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

package rba_IoSigFsc_Generate;

use base qw(Exporter);
our @EXPORT    = qw(GenerateCfgInl GenerateCfgH GeneratePbCfg);
our @EXPORT_OK = qw();

use strict;
use warnings;
use conf_process;

use Data::Dumper;
use rba_IoSigFsc_Library;
use rba_IoSigFsc_Classes;

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgInl: Generates configuration dependant inline function
#
# Parameters:
# $_[0]: Name of the invoking action                               [IN]
# $_[1]: Source directory of the templates file for this generator [IN]
# $_[2]: Destination directory for the generated files             [IN]
# $_[3]: Pointer to array reference with signals                   [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgInl
{
    ###################################################################################################################
    # Store supplied information
    ###################################################################################################################

    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $signals_pa       = $_[3];



    ###################################################################################################################
    # Create all type of functions
    ###################################################################################################################

    my @functions_a = ();
    foreach my $func_s (sort(keys(%{cfg()->{FUNCTIONS}})))
    {
        my $func_ph = Func->new(
            name      => $func_s,
            paramName => cfg()->{FUNCTIONS}{$func_s}{PARAM_NAME},
            paramType => cfg()->{FUNCTIONS}{$func_s}{PARAM_TYPE}
        );
        push(@functions_a, $func_ph);
    }



    ###################################################################################################################
    # Generate code for all functions
    ###################################################################################################################

    my $inlFuncCode_s   = "";   # code for inline functions
    my $detServiceIds_s = "";   # code for det service ids
    my $detServiceId_s  = 0x10; # we start with service id 0x10
    foreach my $func_ph ( sort( { $a->name cmp $b->name }  @functions_a ) )
    {
        # Find all signals that can be accessed with this function
        my $concernedSignals_pa = [];
        foreach my $signal_ph ( sort( { $a->{pub} cmp $b->{pub} } @$signals_pa ) )
        {
            # check if the signal can be accessed with this function
            if(grep({$func_ph->name eq $_}  @{$signal_ph->{typ}}))
            {
                push(@$concernedSignals_pa, $signal_ph);
            }
        }

        # Generate inline code and det service id code for one function
        $inlFuncCode_s   .= $func_ph->generateInlineCode   ( $concernedSignals_pa );
        $detServiceIds_s .= $func_ph->generateDetServiceIds( $detServiceId_s      );
        $detServiceId_s++;
    }



    ###################################################################################################################
    # Insert generated code into template file
    ###################################################################################################################

    # Load the template file
    my $nameTemplateFile_s = $dirSource_s . cfg()->{FILES}{CFG_INL_H_TMPL}{DAT};
    conf_process::Log("    Loading template file '$nameTemplateFile_s'.");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigFsc', $nameTemplateFile_s);

    # substitute tags with generated code
    $contentsGenFile_s =~ s/<RBA_IOSIGFSC_DET_SERVICE_IDS>/$detServiceIds_s/;
    $contentsGenFile_s =~ s/<RBA_IOSIGFSC_CFG_INLINE_FUNCTIONS>/$inlFuncCode_s/;



    ###################################################################################################################
    # Write filled out template
    ###################################################################################################################

    my $nameGenFile_s = cfg()->{FILES}{CFG_INL_H_OUT}{DAT};
    conf_process::Log("    Writing generated file '$nameGenFile_s'.");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}





#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action                              [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file             [IN]
# $_[3]: Pointer to array reference with all signals              [IN]
# $_[4]: Pointer to array reference with all defines              [IN]
# $_[5]: Pointer to object with general config info               [IN]
# $_[6]: Pointer to array reference with config sets              [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgH
{
    ###################################################################################################################
    # Store supplied information
    ###################################################################################################################

    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $signals_pa       = $_[3];
    my $defines_pa       = $_[4];
    my $generalConf_ph   = $_[5];
    my $configSets_pa    = $_[6];



    ###################################################################################################################
    # Load the template file
    ###################################################################################################################

    my $nameTemplateFile_s = $dirSource_s . cfg()->{FILES}{CFG_H_TMPL}{DAT};
    conf_process::Log("    Loading template file '$nameTemplateFile_s'.");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigFsc', $nameTemplateFile_s);



    ###################################################################################################################
    # Generate internal IDs for the hardware configuration data
    ###################################################################################################################

    my $availableHwConfig_ph = getAvailableHwConfig($configSets_pa);
    my $idDefines_s = "";
    my $id_s        = 0;
    foreach my $key_s (sort(keys(%$availableHwConfig_ph)))
    {
        $idDefines_s .= _define($availableHwConfig_ph->{$key_s}, $id_s++);
    }
    $contentsGenFile_s =~ s/<RBA_IOSIGFSC_CFG_INTERNAL_ID_DEFINES>/$idDefines_s/;



    ###################################################################################################################
    # Generate a define table for all available hardware resources
    ###################################################################################################################

    # COMMENT OUT REASON: HWCONFIG INTERFACE NOT YET PUBLISHED
    # BEGIN
    # my @hwDefines_a = map({ uc(WhoAmI() . '_HWCONFIG_' . $_) }  getAllResources());
    # @hwDefines_a    = sort({_expand($a) cmp _expand($b)      }  @hwDefines_a       );
    # my $hwDefineCode_s = "";
    # for(my $a = 0; $a < @hwDefines_a; $a++) { $hwDefineCode_s .= _define($hwDefines_a[$a], $a); }
    # $hwDefineCode_s .= _define(cfg->{HARDWARE_DEFINE_INVALID}, scalar(@hwDefines_a));
    # $contentsGenFile_s =~ s/<RBA_IOSIGFSC_CFG_HARDWARE_NAMES>/$hwDefineCode_s/;
    # END



    ###################################################################################################################
    # Generate maximum defines
    ###################################################################################################################

    my $max_ph      = {};
    my $devices_s   = 0;
    foreach my $subcmp_s (keys(%{cfg()->{SUPPORTED_SUBCMPS}}))
    {
        my $shortname_s = cfg()->{SUPPORTED_SUBCMPS}{$subcmp_s}{SHORTNAME};
        my $signame_s   = cfg()->{SUPPORTED_SUBCMPS}{$subcmp_s}{SIGNAME};

        $max_ph->{$signame_s} //= 0;

        foreach my $configSet_ph (@$configSets_pa)
        {
            if($max_ph->{$signame_s} < $configSet_ph->getNrSignals($signame_s))
                { $max_ph->{$signame_s} = $configSet_ph->getNrSignals($signame_s); }

            if($devices_s < $configSet_ph->getNrDevices())
                { $devices_s = $configSet_ph->getNrDevices(); }
        }
    }
    my $maxDefines_s = join(
        "",
        map(
            {_define( uc(WhoAmI() . '_' . $_ . '_MAX_NR_SIGNALS'), $max_ph->{$_} ) }
            sort(keys(%$max_ph))
        )
    );
    $maxDefines_s .= _define( uc(WhoAmI() . '_MAX_NR_DEVICES'), $devices_s );
    $contentsGenFile_s =~ s/<RBA_IOSIGFSC_CFG_MAX_DEFINES>/$maxDefines_s/;



    ###################################################################################################################
    # Generate the typedef for the signal enumeration
    ###################################################################################################################

    # _expand in the sort command makes sure that for example INJS_4 and INJS_14 are sorted like 1. INJS_4 2. INJS_14
    my @enumValues_a = map ({ $_->{pub}                   }  @$signals_pa );
    @enumValues_a    = sort({ _expand($a) cmp _expand($b) }  @enumValues_a);

    # If no signals are defined provide a dummy signal for the typedef
    if( 0 == @enumValues_a )
    {
        push(@enumValues_a, uc(WhoAmI()) . '_SIGNAL_TEN__NO_SIGNALS');
    }

    # Get a typedef for all signals
    my $signalTypedef_ph = EnumTypedef->new( name => cfg()->{SIGNAL_ENUM}, enumValues => \@enumValues_a );
    my $signalTypedef_s  = $signalTypedef_ph->generateCode();
    $contentsGenFile_s   =~ s/<RBA_IOSIGFSC_CFG_SIGNAL_NAMES>/$signalTypedef_s/;



    ###################################################################################################################
    # Set some general switches
    ###################################################################################################################

    # null config?
    my $act_s = "STD_ON";
    $act_s    = "STD_OFF" if(@$configSets_pa == 0);
    $contentsGenFile_s =~ s/<RBA_IOSIGFSC_MODULE_ACTIVE>/$act_s/;

    # development error detection switched on?
    my $develErrDetect_s = "";
    $develErrDetect_s    = "STD_ON"  if ( $generalConf_ph->develErrDetect eq "true"  );
    $develErrDetect_s    = "STD_OFF" if ( $generalConf_ph->develErrDetect eq "false" );
    exitErr(["Devel error detection is neither true nor false it is:'$develErrDetect_s'"]) if($develErrDetect_s eq "");
    $contentsGenFile_s =~ s/<RBA_IOSIGFSC_DEV_ERROR_DETECT>/$develErrDetect_s/;

    # version info API enabled?
    my $versionInfoApi_s = "";
    $versionInfoApi_s    = "STD_ON"  if ( $generalConf_ph->versionInfoApi eq "true"  );
    $versionInfoApi_s    = "STD_OFF" if ( $generalConf_ph->versionInfoApi eq "false" );
    exitErr(["Version info API is neither true nor false it is: '$versionInfoApi_s'"]) if($versionInfoApi_s eq "");
    $contentsGenFile_s =~ s/<RBA_IOSIGFSC_VERSION_INFO_API>/$versionInfoApi_s/;



    ###################################################################################################################
    # Dynamically include sub headers
    ###################################################################################################################

    my $includes_s   = "";
    foreach my $configSet_ph ( sort( { $a->name cmp $b->name } @$configSets_pa ) )
    {
        foreach my $hwSignal_ph ( sort( { $a->name cmp $b->name } @{$configSet_ph->hwSigs} ) )
        {
            my $includeCmd_s   = '#include "' . $hwSignal_ph->comp . '.h"';
            $includes_s   .= $includeCmd_s . "\n" if(not( $includes_s   =~ m/$includeCmd_s/ ));
        }
    }
    $contentsGenFile_s =~ s/<RBA_IOSIGFSC_SUBMODULE_INCLUDES_MACRO>/$includes_s/;



    ###################################################################################################################
    # Generate the defines that were initially pushed from the submodules
    ###################################################################################################################

    my $subcmpDefines_s = "";
    map({ $subcmpDefines_s .= _define($_->{pub}, $_->{prv}); }  @$defines_pa);
    $subcmpDefines_s   =~ s/\n$//;
    $contentsGenFile_s =~ s/<RBA_IOSIGFSC_SUBCOMPONENT_DEFINES>/$subcmpDefines_s/;



    ###################################################################################################################
    # Write filled out template
    ###################################################################################################################

    my $nameGenFile_s = cfg()->{FILES}{CFG_H_OUT}{DAT};
    conf_process::Log("    Writing generated file '$nameGenFile_s'.");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}




#----------------------------------------------------------------------------------------------------------------------
# GeneratePbCfgH: Generates the post-build time header and source file
#
# Parameters:
# $_[0]: Name of the invoking action                              [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file             [IN]
# $_[3]: Pointer to array reference with config sets              [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GeneratePbCfg
{
    ###################################################################################################################
    # Store supplied information
    ###################################################################################################################

    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $configSets_pa    = $_[3];



    ###################################################################################################################
    # Load the template files
    ###################################################################################################################

    # Header
    my $nameTemplateFile_s = $dirSource_s . cfg->{FILES}{PBCFG_H_TMPL}{DAT};
    conf_process::Log("    Loading template file '$nameTemplateFile_s'.");
    my $contentsGenHFile_s = conf_process::GetFileContent(WhoAmI(), $nameTemplateFile_s);

    # Source
    $nameTemplateFile_s = $dirSource_s . cfg->{FILES}{PBCFG_C_TMPL}{DAT};
    conf_process::Log("    Loading template file '$nameTemplateFile_s'.");
    my $contentsGenCFile_s = conf_process::GetFileContent(WhoAmI(), $nameTemplateFile_s);



    ###################################################################################################################
    # Generate post build related defines
    ###################################################################################################################

    my $defines_s = "";
    $defines_s   .= _define(cfg->{ARRAYS}{ID}{SIZE},        scalar(@$configSets_pa                              ));
    $defines_s   .= _define(cfg->{ARRAYS}{HWCONFIG}{SIZE},  scalar(keys(%{getAvailableHwConfig($configSets_pa)})));



    ###################################################################################################################
    # Create Config Type variables
    ###################################################################################################################

    my $codeConfigTypeVariablesDecl_s = "";
    my $codeConfigTypeVariables_s     = "";
    my $configSetId_s = 0;
    foreach my $configSet_ph (@$configSets_pa)
    {
        my $decl_s = 'const ' . WhoAmI() . '_ConfigType ' . WhoAmI() . '_ConfigSet' . $configSet_ph->name;
        $codeConfigTypeVariablesDecl_s .= "\nextern " . $decl_s                          . ';';
        $codeConfigTypeVariables_s     .= "\n"        . $decl_s . ' = ' . $configSetId_s . ';';
        $configSetId_s++;
    }



    ###################################################################################################################
    # Support new efficient PostBuildSelectable configuration approach according to AR4.1.1-AR4.2.1
    ###################################################################################################################

    my $compatibilityDefines_s = "";
    foreach my $cfgSet_ph (@$configSets_pa)
    {
        my $arOld_s = WhoAmI() . '_ConfigSet' . $cfgSet_ph->name;
        my $arNew_s = WhoAmI() . '_Config'    . $cfgSet_ph->name;

        $compatibilityDefines_s .= _define($arNew_s, $arOld_s);
    }
    if(scalar(@$configSets_pa) == 1)
    {
        # In case of only one Pb container rba_IoSigFsc_Config must point to this one
        $compatibilityDefines_s .= _define(WhoAmI() . '_Config', WhoAmI() . '_ConfigSet' . $configSets_pa->[0]->name);
    }



    ###################################################################################################################
    # Create post build data arrays
    ###################################################################################################################

    # Post build dependend arrays
    my $pbCfgStructs_pa       = []; # One master struct for each config set
    my $hwConfigDataArrays_pa = []; # One hardware configuration array for each config set
    my $idArray_ph =                # An ID array which maps config set ids to internal arrays
    Array->new(
        name    => cfg->{ARRAYS}{ID}{NAME},
        size    => cfg->{ARRAYS}{ID}{SIZE},
        type    => cfg->{ARRAYS}{ID}{TYPE},
        values  => []
    );

    # Initialize variables
    $configSetId_s = 0;
    my $availableHwConfig_ph = getAvailableHwConfig($configSets_pa);

    # Loop over all config sets
    foreach my $configSet_ph (@$configSets_pa)
    {
        # Initially set all hardware config the invalid then set the valid ones which are available in this config set
        my $hwConfig_ph          = {};
        # COMMENT OUT REASON: HWCONFIG INTERFACE NOT YET PUBLISHED
        # BEGIN
        # map({ $hwConfig_ph->{$_} = cfg->{HARDWARE_DEFINE_INVALID} } keys(%$availableHwConfig_ph));
        # ELSE
        map({ $hwConfig_ph->{$_} = 0 } keys(%$availableHwConfig_ph));
        # END
        map({ $hwConfig_ph->{$_} = $configSet_ph->getHwConfig()->{$_} }  keys(%{$configSet_ph->getHwConfig()}));
        my @values_a = map({ $hwConfig_ph->{$_} }  sort(keys(%$hwConfig_ph)));

        # setup hw config array
        my $hwConfigDataArrayName_s = cfg->{ARRAYS}{HWCONFIG}{NAME};
        $hwConfigDataArrayName_s =~ s/<ID>/$configSetId_s/;
        my $hwConfigDataArray_ph =
        Array->new(
            name    => $hwConfigDataArrayName_s,
            size    => cfg->{ARRAYS}{HWCONFIG}{SIZE},
            type    => cfg->{ARRAYS}{HWCONFIG}{TYPE},
            values  => \@values_a
        );
        push(@$hwConfigDataArrays_pa, $hwConfigDataArray_ph);

        # setup pbcfg struct
        my $pbCfgStructName_s = cfg->{STRUCTS}{PBCFG}{NAME};
        $pbCfgStructName_s    =~ s/<ID>/$configSetId_s/;
        my $pbCfgStruct_ph =
        Struct->new(
            name   => $pbCfgStructName_s,
            type   => cfg->{STRUCTS}{PBCFG}{TYPE},
            values => ['&' . $hwConfigDataArray_ph->name . '[0]']
        );
        push(@$pbCfgStructs_pa, $pbCfgStruct_ph);

        # add pbcfg struct in id array
        push(@{$idArray_ph->values}, '&' . $pbCfgStruct_ph->name);
        $configSetId_s++;
    }



    ###################################################################################################################
    # Fill out template
    ###################################################################################################################

    # Header
    my $idArrayDecl_s           = $idArray_ph->generateDecl;
    my $pbCfgStructsDecl_s      = join("\n",map({$_->generateDecl}  @$pbCfgStructs_pa      ));
    my $hwConfigDataArrayDecl_s = join("\n",map({$_->generateDecl}  @$hwConfigDataArrays_pa));

    $contentsGenHFile_s =~ s/<RBA_IOSIGFSC_CFG_DEFINES>/$defines_s/;
    $contentsGenHFile_s =~ s/<RBA_IOSIGFSC_CFG_PBSELECTABLE_COMPATIBILITY>/$compatibilityDefines_s/;
    $contentsGenHFile_s =~ s/<RBA_IOSIGFSC_CFG_CONFIG_TYPE_VARIABLES>/$codeConfigTypeVariablesDecl_s/;
    $contentsGenHFile_s =~ s/<RBA_IOSIGFSC_CFG_ID_ARRAY>/$idArrayDecl_s/;
    $contentsGenHFile_s =~ s/<RBA_IOSIGFSC_CFG_PBCONFIG_STRUCTS>/$pbCfgStructsDecl_s/;
    $contentsGenHFile_s =~ s/<RBA_IOSIGFSC_CFG_HW_DATA_ARRAYS>/$hwConfigDataArrayDecl_s/;

    # Source
    my $idArrayCode_s           = $idArray_ph->generateCode;
    my $pbCfgStructsCode_s      = join("\n",map({$_->generateCode}  @$pbCfgStructs_pa      ));
    my $hwConfigDataArrayCode_s = join("\n",map({$_->generateCode}  @$hwConfigDataArrays_pa));

    $contentsGenCFile_s =~ s/<RBA_IOSIGFSC_CFG_CONFIG_TYPE_VARIABLES>/$codeConfigTypeVariables_s/;
    $contentsGenCFile_s =~ s/<RBA_IOSIGFSC_CFG_ID_ARRAY>/$idArrayCode_s/;
    $contentsGenCFile_s =~ s/<RBA_IOSIGFSC_CFG_PBCONFIG_STRUCTS>/$pbCfgStructsCode_s/;
    $contentsGenCFile_s =~ s/<RBA_IOSIGFSC_CFG_HW_DATA_ARRAYS>/$hwConfigDataArrayCode_s/;



    ###################################################################################################################
    # Write filled out template
    ###################################################################################################################

    # Header
    my $nameGenHFile_s = cfg()->{FILES}{PBCFG_H_OUT}{DAT};
    conf_process::Log("    Writing generated file '$nameGenHFile_s'.");
    conf_process::GenerateFile($dirDestination_s . $nameGenHFile_s, $contentsGenHFile_s);

    # Source
    my $nameGenCFile_s = cfg()->{FILES}{PBCFG_C_OUT}{DAT};
    conf_process::Log("    Writing generated file '$nameGenCFile_s'.");
    conf_process::GenerateFile($dirDestination_s . $nameGenCFile_s, $contentsGenCFile_s);
}



# Helper function to generate a well formatted define
sub _define
{
    my $key_s   = $_[0];
    my $value_s = $_[1];

    return(sprintf("#define %-60s %s\n", $key_s, $value_s));
}



# Helper function for a alphanumeric search that can handle numbers in strings
sub _expand
{
    my $string_s = $_[0];

    # Modifier g: process all numbers not only 1
    # Modifier e: execute sprintf("%05d", $1) as perl code before substitution
    $string_s =~ s{(\d+)}{sprintf("%05d", $1)}eg;

    return($string_s);
}


{
    1;
}
