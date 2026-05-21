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

package rba_IoSigFsc_SignalsValidate;

use base qw(Exporter);
our @EXPORT    = qw(parseSignals parseDefines);
our @EXPORT_OK = qw();

use strict;
use warnings;

use Data::Dumper;
use rba_IoSigFsc_Library;

#----------------------------------------------------------------------------------------------------------------------
# parseSignals: Returns a sorted list with an internal representation of the signals pushed by the subcomponents
#
# Parameters:
# $_[0]: EcucValues as fetched with conf_process::Pop [IN]
#----------------------------------------------------------------------------------------------------------------------
sub parseSignals
{
    my $ecucValues_ph = $_[0];

    my $finalSignals_pa = [];
    foreach my $ecucValuesSubcmp_ph (getContainers( $ecucValues_ph, 'SUBCMP' ))
    {
        ###############################################################################################################
        # Create the internal structure for each signal in this component
        ###############################################################################################################

        my $module_s = getParam($ecucValuesSubcmp_ph, 'SUBCMP_NAME');
        foreach my $pushedSignal_ph ( getContainers($ecucValuesSubcmp_ph, 'SUBCMP_SIG') )
        {
            my $internalSignal_ph = {};

            # get private name of the signal at submodule level
            $internalSignal_ph->{prv} = getParam($pushedSignal_ph, 'SUBCMP_SIG_PRV');

            # get the public name of the signal on IoSigFsc level
            $internalSignal_ph->{pub} = getParam($pushedSignal_ph, 'SUBCMP_SIG_PUB');

            # if the signal does not have an alias, just add RBA_IOSIGFSC_ as prefix
            $internalSignal_ph->{pub} //= uc(WhoAmI()) . "_" . $internalSignal_ph->{prv};

            # get the type (InitVar, SetVar, GetVar, ...) of this signal
            $internalSignal_ph->{typ} = getParam($pushedSignal_ph, 'SUBCMP_SIG_TYP');

            # set the module to which the signals belongs
            $internalSignal_ph->{mod} = $module_s;

            # Push signal to the global structure
            push(@$finalSignals_pa, $internalSignal_ph);
        }
    }

    # Sort the signals
    $finalSignals_pa = [ sort( { $a->{pub} cmp $b->{pub} }  @$finalSignals_pa ) ];

    return($finalSignals_pa);
}

#----------------------------------------------------------------------------------------------------------------------
# parseDefines: Returns a sorted list with an internal representation of the defines pushed by the subcomponents
#
# Parameters:
# $_[0]: EcucValues as fetched with conf_process::Pop [IN]
#----------------------------------------------------------------------------------------------------------------------
sub parseDefines
{
    my $ecucValues_ph = $_[0];

    my $finalDefines_pa = [];
    foreach my $ecucValuesSubcmp_ph (getContainers( $ecucValues_ph, 'SUBCMP' ))
    {
        ###############################################################################################################
        # Create the internal structure for each define in this component
        ###############################################################################################################

        foreach my $pushedDefine_ph ( getContainers($ecucValuesSubcmp_ph, 'SUBCMP_DEF') )
        {
            my $internalDefine_ph = {};

            # get private define
            $internalDefine_ph->{prv} = getParam($pushedDefine_ph, 'SUBCMP_DEF_PRV');

            # get public define
            $internalDefine_ph->{pub} = getParam($pushedDefine_ph, 'SUBCMP_DEF_PUB');

            push(@$finalDefines_pa, $internalDefine_ph);
        }
    }

    # Sort the defines
    $finalDefines_pa = [ sort( { $a->{pub} cmp $b->{pub} }  @$finalDefines_pa ) ];

    return($finalDefines_pa);
}


{
    1;
}
