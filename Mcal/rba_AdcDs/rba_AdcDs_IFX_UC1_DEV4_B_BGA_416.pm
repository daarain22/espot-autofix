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

  $MachineData_ph->{'MachineSubType'} = 'MCU_RB_IFX_UC1_DEV4_B_BGA_416';

  $MachineData_ph->{'PortConnection'} = {   'Unit0_Ch0' => 'AN02',      #DS0-P0
                                            'Unit0_Ch1' => 'AN03',      #DS0-N0
                                            'Unit1_Ch0' => 'AN00',      #DS1-P0
                                            'Unit1_Ch1' => 'AN01',      #DS1-N0
                                            'Unit2_Ch0' => 'AN20',      #DS2-P0
                                            'Unit2_Ch1' => 'AN21',      #DS2-N0
                                            'Unit2_Ch2' => 'P40_00',    #DS2-P1
                                            'Unit2_Ch3' => 'P40_01',    #DS2-N1
                                            'Unit3_Ch0' => 'P40_06',    #DS3-P0
                                            'Unit3_Ch1' => 'P40_07',    #DS3-N0
                                            'Unit3_Ch2' => 'P40_08',    #DS3-P1
                                            'Unit3_Ch3' => 'P40_09',    #DS3-N1
                                            'Unit3_Ch4' => 'AN44',      #DS3-P2
                                            'Unit3_Ch5' => 'AN45',      #DS3-N2
                                            'Unit3_Ch6' => 'AN46',      #DS3-P3
                                            'Unit3_Ch7' => 'AN47',      #DS3-N3
                                            'Unit4_Ch0' => 'P00_08',    #DS4-P0
                                            'Unit4_Ch1' => 'P00_07',    #DS4-N0
                                            'Unit5_Ch0' => 'P00_02',    #DS5-P0
                                            'Unit5_Ch1' => 'P00_01',    #DS5-N0
                                            'Unit6_Ch0' => 'AN52',      #DS6-P0
                                            'Unit6_Ch1' => 'AN53',      #DS6-N0
                                            'Unit6_Ch2' => 'AN54',      #DS6-P1
                                            'Unit6_Ch3' => 'AN55',      #DS6-N1
                                            'Unit7_Ch0' => 'AN60',      #DS7-P0
                                            'Unit7_Ch1' => 'AN61',      #DS7-N0
                                            'Unit7_Ch2' => 'AN62',      #DS7-P1
                                            'Unit7_Ch3' => 'AN63',      #DS7-N1
                                            'Unit8_Ch0' => 'P40_11',    #DS8-P0
                                            'Unit8_Ch1' => 'P40_12',    #DS8-N0
                                            'Unit8_Ch2' => 'AN66',      #DS8-P1
                                            'Unit8_Ch3' => 'P40_10',    #DS8-N1
                                            'Unit9_Ch0' => 'P40_13',    #DS9-P0
                                            'Unit9_Ch1' => 'P40_14' };  #DS9-N0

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
