#***********************************************************************************************************************
#*                                                                                                                     *
#*                                                  ROBERT BOSCH GMBH                                                  *
#*                                                      STUTTGART                                                      *
#*                                                                                                                     *
#*                                    Alle Rechte vorbehalten - All rights reserved                                    *
#*                                                                                                                     *
#***********************************************************************************************************************

package Port_PackageDB;
use strict;
use warnings;

# Special Function register info map
# (Note: This section must be in sync with all other JDP_SFR_REGISTER sections)
# (Note: Current JDP implementation relies on a 32 bit bitmap thus supporting ID's 0 to 31)
my %machineReg_h =
(
    "MPGPDO"   => { ID =>  0, OFFSET => 0x1780, RESETVALUE => 0x00000000 },
    # The MSCR register of a port use ID's 1 to 16
    "MSCR"     => { ID =>  1,                   RESETVALUE => 0x00009800 },
    "MSCR_OUT" => { ID =>  2, OFFSET => 0x0240                           },     # MSCR0   - MSCR511
    "MSCR_IN"  => { ID =>  3, OFFSET => 0x0A40,                          },     # MSCR512 - MSCR1023
    "IREER"    => { ID => 17, OFFSET => 0x0028, RESETVALUE => 0x00000000 },     # IREER0 Interrupt Rising-Edge Event Enable Register
    "IFEER"    => { ID => 18, OFFSET => 0x0030, RESETVALUE => 0x00000000 },     # IFEER0 Interrupt Falling-Edge Event Enable Register
    "DIRSR"    => { ID => 19, OFFSET => 0x0020, RESETVALUE => 0x00000000 },     # DIRSR0 DMA/Interrupt Request Select Register
    "DIRER"    => { ID => 20, OFFSET => 0x0018, RESETVALUE => 0x00000000 },     # DIRER0 DMA/Interrupt Request Enable Register
    "PES"      => { ID => 98                                             },     # Virtual Register used in script machinery
    "EIRQ"     => { ID => 99                                             },     # Virtual Register used in script machinery
);

# Port Base Address to MSCR register mapping
my %machineBaseAddress_h =
(
    "A" =>   0,
    "B" =>  16,
    "C" =>  32,
    "D" =>  48,
    "E" =>  64,
    "F" =>  80,
    "G" =>  96,
    "H" => 112,
    "I" => 128,
    "J" => 144,
    "K" => 160,
    "L" => 176,
    "M" => 192,
    # Deviations from single pin addresses
    'Deviations' => {}
);

# EIRQ (External Interrupt Request) Pin Connections for MPC57x
# Mapping of Input Pins to EIRQ0-11 registers
# NOTE:
#  * Configuration restricted to pins which can be used both on IFX & JDP
my %machineExtIntReq_h =
(
    # HW Pin        EIRQx       IFX Pin
    'PORT_A_00' => 'EIRQ0',     # PORT_15_04
    'PORT_H_01' => 'EIRQ1',     # PORT_15_08
    'PORT_F_05' => 'EIRQ2',     # PORT_10_02

    'PORT_H_13' => 'EIRQ4',     # PORT_10_07
    # 'PORT_F_02' => 'EIRQ5',     # PORT_10_06 No EIRQ

    'PORT_H_12' => 'EIRQ8',     # PORT_10_08
    'PORT_F_14' => 'EIRQ9',     # PORT_20_00
    'PORT_E_10' => 'EIRQ10',    # PORT_14_03
    'PORT_G_15' => 'EIRQ11',    # PORT_15_05
);

# Software image of Port hardware resources ("PORT MAP")
# NOTE:
#   Pins can be Blacklisted by adding the key "Blacklist" with a comment as value
my %machineDesc_h =
(
    #                                                                                   ###############
    #                                                                                   ### Port  A ###
    ###################################################################################################
    'A17' => {
        HwConnector => "PORT_A_00",
        HwPadNr     => 137,
        Input       => {
                           DIO => "DIO_IN",
                           GTM => "GTM_TIN75",
                           I2C => "I2C0_SCL0C",
                           REQ => "REQ0",
                           SPI => "SPI2_MRST2A",
                       },
        Output      => {
                           ASC => { ASC1_ATX1 => 2 },
                           CCU => { CCU60_CC62 => 7 },
                           DIO => { DIO_OUT => 0 },
                           GTM => { GTM_TOUT75 => 1 },
                           I2C => { I2C0_SCL0 => 6 },
                           SPI => { SPI2_MRST2 => 3 },
                       },
        PadType     => "5V,MP",
        Pin         => 4,
        Port        => 15,
    },
);

####################################################################################################
# Initialize()
#
# Initialize reference hash describing the abilities of IfxDev3.
#
# \retval  Port structure of MPC57xxx in BGA package
####################################################################################################
sub Initialize
{
    # Initialization of reference hashes
    return (\%machineReg_h, \%machineDesc_h, \%machineBaseAddress_h, \%machineExtIntReq_h);
}

1;
