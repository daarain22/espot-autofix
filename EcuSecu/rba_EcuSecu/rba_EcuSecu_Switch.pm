#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:BASD$
# $Namespace_:\Comp\rba_EcuSecu$
# $Class_____:PM$
# $Name______:rba_EcuSecu_Switch$
# $Variant___:AR40.1.2.0$
# $Revision__:0$
#**********************************************************************************************************************
#</BASDKey>

package rba_EcuSecu_Switch;

use strict;
use warnings;

use constant ECUSECUASW => 0;
use constant ECUSECUSRV => 1;
use constant HSM        => 2;


####################################################################################################
# Returns the project where the script is called.
#
# \return  0  : ASW context
#          !0 : ECUSECUSRV, HSM context
####################################################################################################
sub rba_EcuSecu_GetDevEnv {
    return ECUSECUASW;
}

####################################################################################################
# Module has to return 1;
####################################################################################################
{
    1;
}
