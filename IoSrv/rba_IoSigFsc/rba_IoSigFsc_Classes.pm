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

package rba_IoSigFsc_Classes;

#----------------------------------------------------------------------------------------------------------------------

use strict;
use warnings;
use Class::Struct;
use conf_process;
use rba_IoSigFsc_Library;



#**********************************************************************************************************************
# Class definitions
#**********************************************************************************************************************



#======================================================================================================================
# Func: Class for generating inline functions
#----------------------------------------------------------------------------------------------------------------------
struct Func =>
{
    name         => '$', # name of inline function
    paramName    => '$', # parameter type
    paramType    => '$', # parameter type
};



# determine the DET service name
sub Func::getDetServiceName
{
    my $self_ph          = $_[0];
    my $detServiceName_s = uc(WhoAmI()) . "_SERVICE_ID_" . uc( $self_ph->name );
    return($detServiceName_s);
}



# generate a define for a give DET service id
sub Func::generateDetServiceIds
{
    my $self_ph        = $_[0];
    my $detServiceId_s = $_[1]; # given DET service ID

    my $inlFuncName_s    = $self_ph->name;
    my $detServiceName_s = $self_ph->getDetServiceName();
    my $defineStr_s      = sprintf(
        "#define %-40s 0x%02X /* Service ID of rba_IoSigFsc_Cmplx%s */\n",
        $detServiceName_s,
        $detServiceId_s,
        $inlFuncName_s
    );

    return($defineStr_s);
}



# Templates that are needed by the next function
my $inlineFunctionTempl_s = <<INL_FUNC_TEMPL
//=====================================================================================================================
LOCAL_INLINE Std_ReturnType rba_IoSigFsc_Cmplx<INL_FUNC_NAME>( rba_IoSigFsc_Signal_ten xSignal_en<INL_FUNC_PARAMS> )
{
    Std_ReturnType retVal;

    //-----------------------------------------------------------------------------------------------------------------
    switch( xSignal_en )
    {
<SUB_MODULE_CALLS>
        //.............................................................................................................
        default:
        {
            rba_IoSigFsc_Det_ReportError(<DET_SERVICE_NAME>, RBA_IOSIGFSC_E_PARAM_SIGNAL);
            retVal = E_NOT_OK;
        }
        break;

    }//switch( xSignal_en )

    //-----------------------------------------------------------------------------------------------------------------
    return( retVal );
}


INL_FUNC_TEMPL
;

my $inlineFunctionEmptyTempl_s = <<INL_FUNC_EMPTY_TEMPL
//=====================================================================================================================
<MISRA_COMMENT>
LOCAL_INLINE Std_ReturnType rba_IoSigFsc_Cmplx<INL_FUNC_NAME>( rba_IoSigFsc_Signal_ten xSignal_en<INL_FUNC_PARAMS> )
{
<SUB_MODULE_CALLS>

    rba_IoSigFsc_Det_ReportError(<DET_SERVICE_NAME>, RBA_IOSIGFSC_E_PARAM_SIGNAL);
    return( E_NOT_OK );
}


INL_FUNC_EMPTY_TEMPL
;

# generates code for an inline function
sub Func::generateInlineCode
{
    my $self_ph    = $_[0];
    my $signals_pa = $_[1];



    ###################################################################################################################
    # Prepare some often used variables
    ###################################################################################################################

    my %inlineCode_h       = ();
    my $inlFuncName_s      = $self_ph->name;
    my $detServiceName_s   = $self_ph->getDetServiceName();
    my $inlFuncParamType_s = $self_ph->paramType;
    my $inlFuncParamName_s = $self_ph->paramName;
    my $inlFuncParams_s    = ", ".$inlFuncParamType_s." ".$inlFuncParamName_s;



    ###################################################################################################################
    # Generate a case statement for each signal
    ###################################################################################################################

    my $subModuleCalls_s = "";
    foreach my $sig_ph ( sort({ $a->{pub} cmp $b->{pub} } @$signals_pa) )
    {
        $subModuleCalls_s .= "        //" . "." x 109 . "\n"; # seperator for better readability ........
        $subModuleCalls_s .= "        case ".$sig_ph->{pub}.":\n";
        $subModuleCalls_s .= "        {\n";
        $subModuleCalls_s .= "            retVal = ".$sig_ph->{mod}."_".$self_ph->name.
                                "( ".$sig_ph->{prv}.", ".$self_ph->paramName." );\n";
        $subModuleCalls_s .= "        }\n";
        $subModuleCalls_s .= "        break;\n";
        $subModuleCalls_s .= "\n";
    }



    ###################################################################################################################
    # Catch if there are no signals and the null config is used
    ###################################################################################################################

    my $inlFuncCode_s = $inlineFunctionTempl_s;
    if( $subModuleCalls_s eq "" )
    {
        my $form_s         = "    %-40s%s";
        my $misraComment_s = "";

        # If the parameter is a pointer to an object which is not CONST
        # and if there are no signals for this function (true here because $subModuleCalls_s is "")
        # then a MISRA warning would occur because the object is not modified and therefore could be const
        # this MISRA warning shall be dynamically removed by a comment that is created if this case occurs
        if( ($inlFuncParamType_s =~ m/\*/) && ($inlFuncParamType_s !~ m/^const/) )
        {
            $misraComment_s =
                "/* MISRA RULE 16.7 VIOLATION: No signals configured" .
                " - nevertheless the function prototype shall not change */\n";
        }
        $subModuleCalls_s .= sprintf( $form_s, '(void) '.$inlFuncParamName_s.';', "// to avoid compiler warnings\n" );
        $subModuleCalls_s .= sprintf( $form_s, '(void) '.'xSignal_en'       .';', "// to avoid compiler warnings\n" );
        $inlFuncCode_s     = $inlineFunctionEmptyTempl_s;
        $inlFuncCode_s     =~ s/<MISRA_COMMENT>\n/$misraComment_s/;
    }



    ###################################################################################################################
    # Fill out template and return result
    ###################################################################################################################

    $inlFuncCode_s =~ s/<INL_FUNC_NAME>/$inlFuncName_s/;
    $inlFuncCode_s =~ s/<INL_FUNC_PARAMS>/$inlFuncParams_s/;
    $inlFuncCode_s =~ s/<SUB_MODULE_CALLS>/$subModuleCalls_s/;
    $inlFuncCode_s =~ s/<DET_SERVICE_NAME>/$detServiceName_s/;

    return($inlFuncCode_s);
}





#======================================================================================================================
# EnumTypedef: Class for generating typedef for enum
#----------------------------------------------------------------------------------------------------------------------
struct EnumTypedef =>
{
    name       => '$', # name of enum type
    enumValues => '@'  # enum values
};



# Template that is needed by the next function
my $enumTypedefTempl_s = <<ENUM_TYPEDEF_TEMPL
//=====================================================================================================================
typedef enum
{
<ENUM_VALUES>
} <ENUM_NAME>;


ENUM_TYPEDEF_TEMPL
;

# Generates a typedef for give enums
sub EnumTypedef::generateCode
{
    my $self_ph    = $_[0];



    ###################################################################################################################
    # Generate code for all enum values
    ###################################################################################################################

    my $enumValues_s = join( ",\n", map({ (" " x 4) . $_ }  @{$self_ph->enumValues}) );



    ###################################################################################################################
    # Fill out template and return value
    ###################################################################################################################

    my $name_s           = $self_ph->name;
    my $enumTypdefCode_s = $enumTypedefTempl_s;
    $enumTypdefCode_s =~ s/<ENUM_NAME>/$name_s/;
    $enumTypdefCode_s =~ s/<ENUM_VALUES>/$enumValues_s/;

    return($enumTypdefCode_s);
}





#======================================================================================================================
# Array: Class for generating C arrays
#----------------------------------------------------------------------------------------------------------------------
struct Array =>
{
    name   => '$',
    size   => '$',
    type   => '$',
    values => '@'
};



# generate declaration for header file
sub Array::generateDecl
{
    my $self_ph = $_[0];

    my $code_s = "";

    # No we will not create arrays with size 0
    if(@{$self_ph->values} > 0)
    {
        $code_s = 'extern ' . $self_ph->type . ' ' . $self_ph->name . '[' . $self_ph->size . '];';
    }

    return($code_s);
}



# generate code for source file
sub Array::generateCode
{
    my $self_ph = $_[0];

    my $code_s = "";

    # No we will not create arrays with size 0
    if(@{$self_ph->values} > 0)
    {
        my $body_s = "\n{";
        map({ $body_s .= "\n" . ' ' x 4 . $_ . ',' }  @{$self_ph->values});
        chop($body_s); # Remove trailing ,
        $body_s .= "\n};";

        $code_s = $self_ph->type . ' ' . $self_ph->name . '[' . $self_ph->size . '] =' . $body_s;
    }

    return($code_s);
}





#======================================================================================================================
# Struct: Class for generating C structs
#----------------------------------------------------------------------------------------------------------------------
struct Struct =>
{
    name   => '$',
    type   => '$',
    values => '@'
};



# generate declaration for header file
sub Struct::generateDecl
{
    my $self_ph = $_[0];

    return('extern ' . $self_ph->type . ' ' . $self_ph->name . ';');
}



# generate code for source file
sub Struct::generateCode
{
    my $self_ph = $_[0];

    my $body_s = "\n{";
    map({ $body_s .= "\n" . ' ' x 4 . $_ . ',' }  @{$self_ph->values});
    chop($body_s); # Remove trailing ,
    $body_s .= "\n};";

    return($self_ph->type . ' ' . $self_ph->name . ' =' . $body_s);
}






#======================================================================================================================
# DeviceManager: Class for handling the resource check
#----------------------------------------------------------------------------------------------------------------------
struct DeviceManager =>
{
    devices => '%'
};





# allocates a given resource at a given device for a given reservator
sub DeviceManager::allocResource
{
    my $self_ph     = $_[0];
    my $requester_s = $_[1]; # requester of the allocation
    my $device_s    = $_[2]; # device number
    my $resource_s  = $_[3]; # resource which is allocated



    ###################################################################################################################
    # If the device does not yet exist, create it
    ###################################################################################################################

    unless(exists($self_ph->devices->{$device_s}))
    {
        $self_ph->devices($device_s, {});
    }



    ###################################################################################################################
    # Try to allocate resource
    ###################################################################################################################

    my $errStr_s = "";
    if( defined($resource_s) )
    {
        # if the resource is free, take it
        if( not( exists( $self_ph->devices($device_s)->{ $resource_s }) ) )
        {
            $self_ph->devices($device_s)->{ $resource_s } = $requester_s;
        }
        # if it is already allocated for the same requester there is nothing to do
        elsif( $self_ph->devices($device_s)->{ $resource_s } eq $requester_s )
        {
        }
        # else, the resource is already allocated by another requester, generate an error message
        else
        {
            $errStr_s .= "resource ".$resource_s." of DEV".$device_s." is already allocated \n".
                         "    by '".$self_ph->devices($device_s)->{ $resource_s }."'\n".
                         "    ".$requester_s." also wants to allocate this resource.\n";
        }
    }
    else
    {
        # optional resource, currently not needed
    }

    return($errStr_s);
}





#======================================================================================================================
# GeneralConf: Class for handling the General-Configuration
#----------------------------------------------------------------------------------------------------------------------
struct GeneralConf =>
{
    develErrDetect => '$', # Enables/disables the detection and notification of development errors.
                           # If this parameter is enabled, then extended error checking is performed during
                           # runtime; any errors detected by these checks are reported to the Dem module.
                           # This feature should be switched off in series software.
                           # type: boolean

    versionInfoApi => '$', # Enables/disables the GetVersionInfo() API. This functionality can be used e.g. for
                           # providing version information to test equipment.
                           # type: boolean
};



# Generate a report for the general configuration
sub GeneralConf::report
{
    my $self_ph  = $_[0];
    my $indent_s = 0;
    $indent_s    = $_[1] if(@_ > 1); # assign parameter if valid

    my $str_s = reportHeadline("General Configuration"                                           );
    $indent_s++;
    $str_s   .= reportEntry   ($indent_s, "Development Error Detection", $self_ph->develErrDetect);
    $str_s   .= reportEntry   ($indent_s, "Version Info API",            $self_ph->versionInfoApi);

    return($str_s);
}



# Parses the ecuc values for the general configuration
sub GeneralConf::parse
{
    my $self_ph   = $_[0];
    my $config_ph = $_[1];    # get pointer to config-hash

    if(defined($config_ph))
    {
        my $general_ph = getContainer($config_ph, 'GENERAL');
        $self_ph->develErrDetect( getParam($general_ph, 'GENERAL_DEV_ERR_DTCT') );
        $self_ph->versionInfoApi( getParam($general_ph, 'GENERAL_VER_INF_API' ) );
    }
    else
    {
        $self_ph->develErrDetect('false');
        $self_ph->versionInfoApi('false');
    }
}





#======================================================================================================================
# ConfigSet: Class for handling one configset configuration
#----------------------------------------------------------------------------------------------------------------------
struct ConfigSet =>
{
    name     => '$',     # name of configset
    hwSigs   => '@',     # array with hardware signals
    devMgr   => '$'      # device manager
};



# create a report for this config set
sub ConfigSet::report
{
    my $self_ph  = $_[0];
    my $indent_s = 0;
    $indent_s    = $_[1] if(@_ > 1); # assign parameter if valid

    my $str_s = reportHeadline("ConfigSet"                      );
    $str_s   .= reportEntry   ($indent_s, "Name", $self_ph->name);

    # Increase indent for signals
    $indent_s++;

    # generate a report entry for each hardware signal
    map({ $str_s .= $_->report($indent_s); }  @{$self_ph->hwSigs});

    return($str_s);
}



# parse one config set
sub ConfigSet::parse
{
    my $self_ph   = $_[0];
    my $config_ph = $_[1]; # get pointer to config-hash

    # Add a device manager
    $self_ph->devMgr( DeviceManager->new() );

    # get name
    $self_ph->name( getParam($config_ph, 'CFG_SET_NAME' ) );

    # parse all hardware signals
    foreach my $ecucVal_ph (getContainers($config_ph, 'CFG_SET_HWCONF'))
    {
        my $hwSignal_ph = HwSig->new();
        $hwSignal_ph->parse($ecucVal_ph);
        push(@{$self_ph->hwSigs}, $hwSignal_ph);
    }
}



# check resources for one config set
sub ConfigSet::checkResources
{
    my $self_ph = $_[0];

    # allocate resources for every hardware signal
    my $errStr_s     = "";
    map({ $errStr_s .= $_->allocResources( $self_ph->devMgr ); }  @{$self_ph->hwSigs});

    # analyze result
    if( $errStr_s ne "" )
    {
        $errStr_s =
            "------------------------------------------------------------------------------------------\n".
            "ConfigSet ".$self_ph->name().": multiple usage of HW-resources                            \n".
            "------------------------------------------------------------------------------------------\n".
            $errStr_s.                                                                                "\n";
    }

    # return result
    return($errStr_s);
}



# push the configuration of this config set to the subcomponents
sub ConfigSet::push2Subcomp
{
    my $self_ph = $_[0];

    # let hardware signals push their configuration
    map({ $_->push2Subcomp($self_ph->name) }  @{$self_ph->hwSigs});
}



# return hardware configuration of this config set
sub ConfigSet::getHwConfig
{
    my $self_ph = $_[0];

    # hash reference with all hardware configuration
    my $cfgSetHwConfig_ph = {};


    # COMMENT OUT REASON: HWCONFIG INTERFACE NOT YET PUBLISHED
    # BEGIN

    # collect hardware configuration of all signals
    # foreach my $hwSig_ph (@{$self_ph->hwSigs})
    # {
        # my $hwConfig_ph = $hwSig_ph->getHwConfig();
        # foreach my $key_s (keys(%$hwConfig_ph))
        # {
            # $cfgSetHwConfig_ph->{$key_s} = $hwConfig_ph->{$key_s};
        # }
    # }
    # END

    # add number of signals
    foreach my $subcmp_s (sort(keys(%{cfg->{SUPPORTED_SUBCMPS}})))
    {
        my $shortname_s = cfg->{SUPPORTED_SUBCMPS}{$subcmp_s}{SHORTNAME};
        my $signame_s   = cfg->{SUPPORTED_SUBCMPS}{$subcmp_s}{SIGNAME};

        $cfgSetHwConfig_ph->{ uc(WhoAmI()) . '_' . $shortname_s . '_NR_SIGNALS' } = $self_ph->getNrSignals($signame_s);
    }
    $cfgSetHwConfig_ph->{ uc(WhoAmI()) . '_NR_DEVICES' } = $self_ph->getNrDevices();

    return($cfgSetHwConfig_ph);
}



# return number of signals of a specific subcomp
sub ConfigSet::getNrSignals
{
    my $self_ph     = $_[0];
    my $signame_s   = $_[1];

    return(scalar(grep({$_->name =~ m/^$signame_s\d+/}  @{$self_ph->hwSigs})));
}



# return number of devices
sub ConfigSet::getNrDevices
{
    my $self_ph = $_[0];

    return(scalar(values(%{$self_ph->devMgr->devices})));
}





#======================================================================================================================
# HwSig: Class for handling the different types of hardware signals
#----------------------------------------------------------------------------------------------------------------------
struct HwSig =>
{
    name        => '$', # The name of the hardware signal for example INJS0
    shortname   => '$', # The short name of the component for example INJS
    comp        => '$', # The component of the hardware signal for example rba_IoExtFscInjS
    dev         => '$', # Device
    bank        => '$', # Bank
    hw          => '@', # Hardware resources
};



# parse a hardware signal
sub HwSig::parse
{
    my $self_ph       = $_[0];
    my $ecucValues_ph = $_[1];

    # Fetch all parameters
    $self_ph->name ( getParam($ecucValues_ph, 'CFG_SET_HWCONF_NAME') );
    $self_ph->bank ( getParam($ecucValues_ph, 'CFG_SET_HWCONF_BNK' ) );
    $self_ph->dev  ( getParam($ecucValues_ph, 'CFG_SET_HWCONF_DEV' ) );

    # Fetch all hardware resources
    foreach my $hwResName_s (sort(keys( %{ cfg()->{HW} } )))
    {
        my $hwResVal_s = cfg()->{HW}{$hwResName_s}{EXTRACTOR}->(
            $ecucValues_ph,
            $hwResName_s,
            cfg()->{HW}{$hwResName_s}{IMPORTANCE}
        );
        push(@{$self_ph->hw}, { NAME => $hwResName_s, VAL => $hwResVal_s } );
    }

    # Check that only valid components are used that we know in our .bamf file
    my $comp_s = undef;
    foreach my $submod_s (sort(keys(%{cfg()->{SUPPORTED_SUBCMPS}})))
    {
        my $signame_s = cfg()->{SUPPORTED_SUBCMPS}{$submod_s}{SIGNAME};
        $comp_s = $submod_s if($self_ph->name =~ m/^$signame_s\d+$/);
    }
    if(not(defined($comp_s)))
    {
      exitErr([
        "Signal name must be like",
        map({ $_->{SIGNAME} . '\d+' } sort({ $a->{SIGNAME} cmp $b->{SIGNAME} } values(%{cfg()->{SUPPORTED_SUBCMPS}})))
      ]);
    }
    $self_ph->comp($comp_s);
    $self_ph->shortname(cfg()->{SUPPORTED_SUBCMPS}{$comp_s}{SHORTNAME});

    return($self_ph);
}



# allocates all resources for one hardware signal
sub HwSig::allocResources
{
    my $self_ph   = $_[0];
    my $devMgr_ph = $_[1];

    # initially no errors
    my $errStr_s = "";

    # Allocate resources
    foreach my $res_ph (@{$self_ph->hw})
    {
        if( cfg()->{HW}{ $res_ph->{NAME} }{RESERVATOR} == 0 )
        {
            next;
        }

        $errStr_s .= $devMgr_ph->allocResource($self_ph->comp, $self_ph->dev, $res_ph->{VAL});
    }

    return($errStr_s);
}



# create a report for this hardware signal
sub HwSig::report
{
    my $self_ph  = $_[0];
    my $indent_s = 0;
    $indent_s    = $_[1] if(@_ > 1);

    # generate a headline
    my $str_s = reportEntry($indent_s, "Hardware signal", $self_ph->name);
    $indent_s++;

    # Denote bank if it is defined
    $str_s .= reportEntry($indent_s, "Bank", $self_ph->bank )  if(defined($self_ph->bank));

    # Generate a log entry for each hardware resource
    foreach my $res_ph (@{$self_ph->hw})
    {
        next unless(defined($res_ph->{VAL}));
        my $val_s = $res_ph->{VAL};
        if(ref($val_s) =~ m/ARRAY/i)
        {
            $val_s = join(',', @{$res_ph->{VAL}});
            if($val_s eq "")
            {
                next;
            }
        }
        $str_s .= reportEntry($indent_s, cfg()->{HW}{ $res_ph->{NAME} }{REPORT}, $val_s);
    }

    return($str_s);
}



# collect the information that shall be pushed and push it to the according subcomponent
sub HwSig::push2Subcomp
{
    my $self_ph         = $_[0];
    my $configSetName_s = $_[1];

    # Prepare some often used strings
    my $cmpName_s  = $self_ph->comp;
    my $hwPfx_s    = $cmpName_s . '_HwConfSignal';

    my $chSeq_s = undef;
    foreach my $res_ph (@{$self_ph->hw})
    {
        $chSeq_s = $res_ph->{VAL} if($res_ph->{NAME} =~ m/DevChSeq/i);
    }
    my $devChSeq_s = "";
    if(defined($chSeq_s)) { $devChSeq_s = 'DEV'.$self_ph->dev.$chSeq_s; }
    else                  { $devChSeq_s = 'DEV'.$self_ph->dev.'_NONE';  }

    # Create header of the push
    my $hwConf_ph = {};
    $hwConf_ph->{ Module                      }            = WhoAmI();
    $hwConf_ph->{ $cmpName_s . '_HwConf__KEY' }->{content} = $devChSeq_s;
    $hwConf_ph->{ $cmpName_s . '_HwConfBank'  }->{content} = 'Bank' . $self_ph->bank if(defined($self_ph->bank));

    # Insert the configured hardware resources, the resources are only added if they are defined
    my $hwConfSig_ph = { Module => WhoAmI() };
    addValue2hash( $hwConfSig_ph, $hwPfx_s . '__KEY',  $self_ph->name    );
    foreach my $res_ph (@{$self_ph->hw})
    {
        next if(not(defined( cfg()->{HW}{ $res_ph->{NAME} }{PUSH_TARGET} )));
        if( ref($res_ph->{VAL}) =~ m/ARRAY/i )
        {
            addArray2hash($hwConfSig_ph, $hwPfx_s . cfg()->{HW}{ $res_ph->{NAME} }{PUSH_TARGET}, $res_ph->{VAL});
        }
        else
        {
            addValue2hash($hwConfSig_ph, $hwPfx_s . cfg()->{HW}{ $res_ph->{NAME} }{PUSH_TARGET}, $res_ph->{VAL});
        }
    }
    $hwConf_ph->{ $hwPfx_s } = [ $hwConfSig_ph ];

    # prepare the name of the config set for the push
    $configSetName_s = $cmpName_s . '_ConfigSet' . $configSetName_s;

    # Push the hardware configuration for this hardware signal
    conf_process::Push
    (
        WhoAmI(),
        [$cmpName_s],
        {
            $cmpName_s . "__KEY"       => { content => $cmpName_s },
            $cmpName_s . "_ConfigSet"  =>
            {
                Module                         => WhoAmI(),
                $cmpName_s . "_ConfigSet__KEY" => {content => $configSetName_s},
                $cmpName_s . "_HwConf"         => [ $hwConf_ph ]
            },
        },
        "/RB/RBA/$cmpName_s/EcucModuleDefs"
    );
}



# COMMENT OUT REASON: HWCONFIG INTERFACE NOT YET PUBLISHED
# BEGIN
# create a hash reference with hardware configuration
# sub HwSig::getHwConfig
# {
    # my $self_ph = $_[0];

    # my $hwConfig_ph = {};
    # foreach my $res_ph (@{$self_ph->hw})
    # {
        # if(defined( cfg->{HW}{ $res_ph->{NAME} }{PUBLIC_NAME} ) && defined($res_ph->{VAL}))
        # {
            # my $resname_s = uc(
                # WhoAmI() .
                # '_' .
                # $self_ph->shortname .
                # '_' .
                # cfg->{HW}{ $res_ph->{NAME} }{PUBLIC_NAME} .
                # '_' .
                # $self_ph->name
            # );
            # my $resval_s  = uc(WhoAmI() . '_HWCONFIG_' . $res_ph->{VAL});
            # $hwConfig_ph->{$resname_s} = $resval_s;
        # }
    # }

    # return($hwConfig_ph);
# }
# END




{
    1; # To return true for every require
}
