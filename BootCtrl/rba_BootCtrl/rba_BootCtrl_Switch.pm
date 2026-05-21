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
# $Namespace_:\Comp\rba_BootCtrl$
# $Class_____:PM$
# $Name______:rba_BootCtrl_Switch$
# $Variant___:AR40.0.2.0$
# $Revision__:1$
#**********************************************************************************************************************
#</BASDKey>

package rba_BootCtrl_Switch;

use strict;

use constant RBA_BOOTCTRL_BOOTCRL_CONTEXT => 0;
use constant RBA_BOOTCTRL_ASW_CONTEXT     => 1;

####################################################################################################
# Returns the project where the script is called.
#
# \return  0  : ASW context
#          !0 : BootCtrl context
####################################################################################################
sub rba_BootCtrl_RunningInBoot {
    return RBA_BOOTCTRL_ASW_CONTEXT;
}

####################################################################################################
# Module has to return 1;
####################################################################################################
{
  1;
}
