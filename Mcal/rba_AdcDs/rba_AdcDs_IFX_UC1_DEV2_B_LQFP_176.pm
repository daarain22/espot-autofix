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

  $MachineData_ph->{'MachineSubType'} = 'MCU_RB_IFX_UC1_DEV2_B_LQFP_176';

  $MachineData_ph->{'PortConnection'} = {   'Unit0_Ch2' => 'AN00',      #DS0-P1
                                            'Unit0_Ch3' => 'AN01',      #DS0-N1
                                            'Unit0_Ch0' => 'AN02',      #DS0-P0
                                            'Unit0_Ch1' => 'AN03',      #DS0-N0
                                            'Unit2_Ch0' => 'AN20',      #DS2-P0
                                            'Unit2_Ch1' => 'AN21',      #DS2-N0
                                            'Unit3_Ch0' => 'P40_06',    #DS3-P0
                                            'Unit3_Ch1' => 'P40_07',    #DS3-N0
                                            'Unit3_Ch2' => 'P40_08',    #DS3-P1
                                            'Unit3_Ch3' => 'P40_09',    #DS3-N1
                                            'Unit3_Ch4' => 'AN44',      #DS3-P2
                                            'Unit3_Ch5' => 'AN45',      #DS3-N2
                                            'Unit3_Ch6' => 'AN46',      #DS3-P3
                                            'Unit3_Ch7' => 'AN47' };    #DS3-N3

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
