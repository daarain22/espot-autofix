#<RBHead>
#************************************************************************
#                                                                       *
#                      ROBERT BOSCH GMBH                                *
#                          STUTTGART                                    *
#                                                                       *
#          Alle Rechte vorbehalten - All rights reserved                *
#                                                                       *
#************************************************************************
#
#************************************************************************
#    Administrative Information (automatically filled in by eASEE)      *
#************************************************************************
#
# $Filename__:$
#
# $Author____:$
#
# $Function__:$
#
#************************************************************************
# $Domain____:$
# $User______:$
# $Date______:$
# $Class_____:$
# $Name______:$
# $Variant___:$
# $Revision__:$
# $Type______:$
# $State_____:$
# $Generated_:$
#************************************************************************
#
# $UniqueName:$
# $Component_:$
#
#
#************************************************************************
#</RBHead>
package rba_AdcDs_UcMachineSubTypeInfo;
use strict;
use warnings;
use Data::Dumper;

#----------------------------------------------------------------------------------------------------------------------
# rba_AdcDs_AddUcSubTypeInfo: Subroutine to add/change sub type specific values
#
# Parameters:
# none
#----------------------------------------------------------------------------------------------------------------------
sub rba_AdcDs_AddUcSubTypeInfo
{
  my $MachineData_ph   = $_[0];

  $MachineData_ph->{'MachineSubType'} = 'MCU_RB_IFX_UC1_DEV3_D_LQFP_176';
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateControllerDependentList: Create controller dependent list
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateControllerDependentList
{
  my $ecucConfig_ph                   = $_[0];

  my $AdcDs_ControllerDependentList_s = '';

  return ($AdcDs_ControllerDependentList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
  1;
}

#<RBHead>
#***********************************************************************************************************************
# $History$
#***********************************************************************************************************************
#</RBHead>
