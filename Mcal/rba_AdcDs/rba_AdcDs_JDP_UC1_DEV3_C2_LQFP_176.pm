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

  $MachineData_ph->{'MachineSubType'} = 'MCU_RB_JDP_UC1_DEV3_C2_LQFP_176';

  $MachineData_ph->{'UnitNumber'}     = 6;

  $MachineData_ph->{'PortConnection'} = { 'Unit0_Ch0' => 'PB_02',     #DS0-P0
                                          'Unit0_Ch1' => 'PB_03',     #DS0-N0
                                          'Unit1_Ch0' => 'PB_00',     #DS1-P0
                                          'Unit1_Ch1' => 'PB_01',     #DS1-N0
                                          'Unit2_Ch0' => 'PB_06',     #DS2-P0
                                          'Unit2_Ch1' => 'PB_07',     #DS2-N0
                                          'Unit2_Ch2' => 'PG_06',     #DS2-P1
                                          'Unit2_Ch3' => 'PG_05',     #DS2-N1
                                          'Unit3_Ch0' => 'PB_12',     #DS3-P0
                                          'Unit3_Ch1' => 'PB_13',     #DS3-N0
                                          'Unit3_Ch2' => 'PB_14',     #DS3-P1
                                          'Unit3_Ch3' => 'PB_15',     #DS3-N1
                                          'Unit3_Ch4' => 'PG_04',     #DS3-P2
                                          'Unit3_Ch5' => 'PG_03',     #DS3-N2
                                          'Unit3_Ch6' => 'PG_02',     #DS3-P3
                                          'Unit3_Ch7' => 'PG_01',     #DS3-N3
                                          'Unit4_Ch0' => 'PE_03',     #DS4-P0
                                          'Unit4_Ch1' => 'PD_13',     #DS4-N0
                                          'Unit5_Ch0' => 'PC_00',     #DS5-P0
                                          'Unit5_Ch1' => 'PC_01'};    #DS5-N0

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
