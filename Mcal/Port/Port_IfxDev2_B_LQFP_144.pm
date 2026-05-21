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
# (Note: This section must be in sync with all other IFX_SFR_REGISTER sections)
# (Note: Current IFX implementation relies on a 16 bit bitmap thus supporting ID's 0 to 15)
my %machineReg_h =
(
    "OMSR"   => { ID =>  0, OFFSET =>  0x90, RESETVALUE => 0x00000000 },
    "PDR0"   => { ID =>  1, OFFSET =>  0x40, RESETVALUE => 0x33333333 },  # ENDINIT protected
    "PDR1"   => { ID =>  2, OFFSET =>  0x44, RESETVALUE => 0x33333333 },  # ENDINIT protected
    "ESR"    => { ID =>  3, OFFSET =>  0x50, RESETVALUE => 0x00000000 },  # ENDINIT protected
    "IOCR0"  => { ID =>  4, OFFSET =>  0x10, RESETVALUE => 0x10101010 },
    "IOCR4"  => { ID =>  5, OFFSET =>  0x14, RESETVALUE => 0x10101010 },
    "IOCR8"  => { ID =>  6, OFFSET =>  0x18, RESETVALUE => 0x10101010 },
    "IOCR12" => { ID =>  7, OFFSET =>  0x1C, RESETVALUE => 0x10101010 },
    "PDISC"  => { ID =>  8, OFFSET =>  0x60, RESETVALUE => 0x00000000 },  # ToDo: Remove workaround for Eratum
                                                                          # P40_PDISC Reset value should be 0x3FF
    "EICR0"  => { ID =>  9, OFFSET => 0x210, RESETVALUE => 0x00000000 },  # ENDINIT protected
    "EICR1"  => { ID => 10, OFFSET => 0x214, RESETVALUE => 0x00000000 },  # ENDINIT protected
    "EICR2"  => { ID => 11, OFFSET => 0x218, RESETVALUE => 0x00000000 },  # ENDINIT protected
    "EICR3"  => { ID => 12, OFFSET => 0x21C, RESETVALUE => 0x00000000 },  # ENDINIT protected
    "IGCR0"  => { ID => 13, OFFSET => 0x22C, RESETVALUE => 0x00000000 },  # ENDINIT protected
    # Current EIRQ implementation only uses IGCR0 and SCUERU0 interrupt source:
    #"IGCR1"  => { ID => 14, OFFSET => 0x230, RESETVALUE => 0x00000000 },  # ENDINIT protected
    #"IGCR2"  => { ID => 15, OFFSET => 0x234, RESETVALUE => 0x00000000 },  # ENDINIT protected
    #"IGCR3"  => { ID => 16, OFFSET => 0x238, RESETVALUE => 0x00000000 },  # ENDINIT protected
    "PES"    => { ID => 98                                            },  # Virtual Register used in script machinery
    "EIRQ"   => { ID => 99                                            },  # Virtual Register used in script machinery
);

# Port Base Address info map (currently needed only for JDP)
my %machineBaseAddress_h = ();

# External Request Unit Input Connections for TC27x
# Mapping of Input Pins to External Request Selecter Unit ERS0-7
# The four External Input Channel Registers SCU_EICR0-3 can use ERS0-7 as Input
# NOTE:
#  * Configuration restricted to pins which can be used both on IFX & JDP
my %machineExtIntReq_h =
(
    # HW Pin           ERS       Input Channel
    'PORT_15_04' => { 'ERS0' => '0' },
    #'PORT_10_07' => { 'ERS0' => '2' },

    'PORT_14_03' => { 'ERS1' => '0' },
    #'PORT_10_08' => { 'ERS1' => '2' },

    'PORT_10_02' => { 'ERS2' => '0' },
    # 'PORT_02_01' => { 'ERS2' => '1' },        # not connected on JDP
    # 'PORT_00_04' => { 'ERS2' => '2' },        # not connected on JDP

    # 'PORT_10_03' => { 'ERS3' => '0' },        # not connected on JDP
    # 'PORT_14_01' => { 'ERS3' => '1' },        # not connected on JDP
    # 'PORT_02_00' => { 'ERS3' => '2' },        # not connected on JDP

    # 'PORT_33_07' => { 'ERS4' => '0' },        # not connected on JDP
    #'PORT_15_05' => { 'ERS4' => '3' },

    'PORT_15_08' => { 'ERS5' => '0' },

    'PORT_20_00' => { 'ERS6' => '0' },
    # 'PORT_11_10' => { 'ERS6' => '3' },        # not connected on JDP

    # 'PORT_20_09' => { 'ERS7' => '0' },        # not connected on JDP
    # 'PORT_15_01' => { 'ERS7' => '2' },        # not connected on JDP
);

# Software image of Port hardware resources ("PORT MAP")
# NOTE:
#   Pins can be Blacklisted by adding the key "Blacklist" with a comment as value
# Source file used to generate this data: TC26x_DS_v061_QFP144_IO_Spirit.xml
# 2013-08-08T13:20:30Z
my %machineDesc_h =
(
    '11' => {
              'HwConnector' => 'PORT_00_00',
              'HwPadNr' => '11',
              'Input' => {
                           'CCU' => 'CCU61_CTRAPA,CCU60_T12HRE',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN9',
                           'MSC' => 'MSC0_INJ0'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SCLK' => '2',
                                       'ASC3_TX' => '3'
                                     },
                            'CAN' => {
                                       'CAN1_TXD' => '5'
                                     },
                            'CCU' => {
                                       'CCU60_COUT63' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT9' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '0',
              'Port' => '00'
            },
    '12' => {
              'HwConnector' => 'PORT_00_01',
              'HwPadNr' => '12',
              'Input' => {
                           'ADC' => 'ADC3_CH11',
                           'ASC' => 'ASC3_RXE',
                           'CAN' => 'CAN1_RXDD',
                           'CCU' => 'CCU60_CC60INB,CCU61_CC60INA',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC0_CINA',
                           'GTM' => 'GTM_TIN10',
                           'PSI' => 'PSI5_RX0A',
                           'SENT' => 'SENT_SENT0B'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_TX' => '2'
                                     },
                            'CCU' => {
                                       'CCU61_CC60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC0_COUT' => '4'
                                       },
                            'GTM' => {
                                     'GTM_TOUT10' => '1'
                                   },
                            'SENT' => {
                                      'SENT_SPC0' => '6'
                                    }
                          },
              'PadType' => 'LP',
              'Pin' => '1',
              'Port' => '00'
            },
    '13' => {
              'HwConnector' => 'PORT_00_02',
              'HwPadNr' => '13',
              'Input' => {
                           'ADC' => 'ADC3_CH10',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC0_DINA',
                           'GTM' => 'GTM_TIN11',
                           'SENT' => 'SENT_SENT1B'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SCLK' => '2'
                                     },
                            'CAN' => {
                                       'CAN3_TXD' => '5'
                                     },
                            'CCU' => {
                                       'CCU61_COUT60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT11' => '1'
                                   },
                            'PSI' => {
                                       'PSI5_TX0' => '4'
                                     }
                          },
              'PadType' => 'LP',
              'Pin' => '2',
              'Port' => '00'
            },
    '14' => {
              'HwConnector' => 'PORT_00_03',
              'HwPadNr' => '14',
              'Input' => {
                           'ADC' => 'ADC3_CH9',
                           'CAN' => 'CAN3_RXDA',
                           'CCU' => 'CCU60_CC61INB,CCU61_CC61INA',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_CINA',
                           'GTM' => 'GTM_TIN12',
                           'PSI' => 'PSI5_RX1A,PSI5S_RXA',
                           'SENT' => 'SENT_SENT2B'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SLSO' => '2'
                                     },
                            'CCU' => {
                                       'CCU61_CC61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC3_COUT' => '4'
                                       },
                            'GTM' => {
                                     'GTM_TOUT12' => '1'
                                   },
                            'SENT' => {
                                      'SENT_SPC2' => '6'
                                    }
                          },
              'PadType' => 'LP',
              'Pin' => '3',
              'Port' => '00'
            },
    '15' => {
              'HwConnector' => 'PORT_00_04',
              'HwPadNr' => '15',
              'Input' => {
                           'ADC' => 'ADC3_CH8',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_DINA,DSADC_SGNA',
                           'GTM' => 'GTM_TIN13',
                           'SCU' => 'SCU_REQ7',
                           'SENT' => 'SENT_SENT3B'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC2_BFL0' => '5'
                                     },
                            'CCU' => {
                                       'CCU61_COUT61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT13' => '1'
                                   },
                            'PSI' => {
                                       'PSI5S_TX' => '2',
                                       'PSI5_TX1' => '4'
                                     },
                            'SENT' => {
                                      'SENT_SPC3' => '6'
                                    }
                          },
              'PadType' => 'LP',
              'Pin' => '4',
              'Port' => '00'
            },
    '16' => {
              'HwConnector' => 'PORT_00_05',
              'HwPadNr' => '16',
              'Input' => {
                           'ADC' => 'ADC3_CH7',
                           'CCU' => 'CCU60_CC62INB,CCU61_CC62INA',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC2_CINA',
                           'GTM' => 'GTM_TIN14',
                           'PSI' => 'PSI5_RX2A',
                           'SENT' => 'SENT_SENT4B'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC2_BFL1' => '5'
                                     },
                            'CCU' => {
                                       'CCU61_CC62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC2_COUT' => '4',
                                         'DSADC_CGPWMN' => '2'
                                       },
                            'GTM' => {
                                     'GTM_TOUT14' => '1'
                                   },
                            'SENT' => {
                                      'SENT_SPC4' => '6'
                                    }
                          },
              'PadType' => 'LP',
              'Pin' => '5',
              'Port' => '00'
            },
    '17' => {
              'HwConnector' => 'PORT_00_06',
              'HwPadNr' => '17',
              'Input' => {
                           'ADC' => 'ADC3_CH6',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC2_DINA',
                           'GTM' => 'GTM_TIN15',
                           'SENT' => 'SENT_SENT5B'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC2_BFL2' => '3',
                                       'ADC_EMUX10' => '5'
                                     },
                            'CCU' => {
                                       'CCU61_COUT62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC_CGPWMP' => '2'
                                       },
                            'GTM' => {
                                     'GTM_TOUT15' => '1'
                                   },
                            'PSI' => {
                                       'PSI5_TX2' => '4'
                                     },
                            'SENT' => {
                                      'SENT_SPC5' => '6'
                                    }
                          },
              'PadType' => 'LP',
              'Pin' => '6',
              'Port' => '00'
            },
    '18' => {
              'HwConnector' => 'PORT_00_07',
              'HwPadNr' => '18',
              'Input' => {
                           'ADC' => 'ADC3_CH5',
                           'CCU' => 'CCU61_CC60INC,CCU61_CCPOS0A,CCU60_T12HRB',
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T2INA',
                           'GTM' => 'GTM_TIN16'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC2_BFL3' => '3',
                                       'ADC_EMUX11' => '5'
                                     },
                            'CCU' => {
                                       'CCU61_CC60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT16' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '7',
              'Port' => '00'
            },
    '19' => {
              'HwConnector' => 'PORT_00_08',
              'HwPadNr' => '19',
              'Input' => {
                           'ADC' => 'ADC3_CH4',
                           'CCU' => 'CCU61_CC61INC,CCU61_CCPOS1A,CCU60_T13HRB',
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T2EUDA',
                           'GTM' => 'GTM_TIN17'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC_EMUX12' => '5'
                                     },
                            'CCU' => {
                                       'CCU61_CC61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT17' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SLSO6' => '2'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '8',
              'Port' => '00'
            },
    '20' => {
              'HwConnector' => 'PORT_00_09',
              'HwPadNr' => '20',
              'Input' => {
                           'ADC' => 'ADC3_CH3',
                           'CCU' => 'CCU61_CC62INC,CCU61_CCPOS2A,CCU60_T13HRC,CCU60_T12HRC',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_ITRF',
                           'GPT' => 'GPT120_T4EUDA',
                           'GTM' => 'GTM_TIN18'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_RTS' => '3'
                                     },
                            'CCU' => {
                                       'CCU61_CC62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT18' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SLSO7' => '2'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '9',
              'Port' => '00'
            },
    '21' => {
              'HwConnector' => 'PORT_00_12',
              'HwPadNr' => '21',
              'Input' => {
                           'ADC' => 'ADC3_CH0',
                           'ASC' => 'ASC3_CTSA',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN21'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU61_COUT63' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT21' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '12',
              'Port' => '00'
            },
    '1' => {
              'HwConnector' => 'PORT_02_00',
              'HwPadNr' => '1',
              'Input' => {
                           'ASC' => 'ASC2_RXG',
                           'CCU' => 'CCU60_CC60INA,CCU61_CC60INB',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN0',
                           'SCU' => 'SCU_REQ6'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC2_TX' => '2'
                                     },
                            'CAN' => {
                                       'CAN0_TXD' => '5'
                                     },
                            'CCU' => {
                                       'CCU60_CC60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC_CGPWMN' => '4'
                                       },
                            'ERAY' => {
                                        'ERAY_TXDA' => '6'
                                      },
                            'GTM' => {
                                     'GTM_TOUT0' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SLSO1' => '3'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '0',
              'Port' => '02'
            },
    '2' => {
              'HwConnector' => 'PORT_02_01',
              'HwPadNr' => '2',
              'Input' => {
                           'ASC' => 'ASC2_RXB',
                           'CAN' => 'CAN0_RXDA',
                           'DIO' => 'DIO_IN',
                           'ERAY' => 'ERAY_RXDA2',
                           'GTM' => 'GTM_TIN1',
                           'SCU' => 'SCU_REQ14'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU60_COUT60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC_CGPWMP' => '4'
                                       },
                            'GTM' => {
                                     'GTM_TOUT1' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SLSO2' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '1',
              'Port' => '02'
            },
    '3' => {
              'HwConnector' => 'PORT_02_02',
              'HwPadNr' => '3',
              'Input' => {
                           'CCU' => 'CCU60_CC61INA,CCU61_CC61INB',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN2'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_TX' => '2'
                                     },
                            'CAN' => {
                                       'CAN2_TXD' => '5'
                                     },
                            'CCU' => {
                                       'CCU60_CC61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY_TXDB' => '6'
                                      },
                            'GTM' => {
                                     'GTM_TOUT2' => '1'
                                   },
                            'PSI' => {
                                       'PSI5_TX0' => '4'
                                     },
                            'SPI' => {
                                     'SPI3_SLSO3' => '3'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '2',
              'Port' => '02'
            },
    '4' => {
              'HwConnector' => 'PORT_02_03',
              'HwPadNr' => '4',
              'Input' => {
                           'ASC' => 'ASC1_RXG',
                           'CAN' => 'CAN2_RXDB',
                           'DIO' => 'DIO_IN',
                           'ERAY' => 'ERAY_RXDB2',
                           'GTM' => 'GTM_TIN3',
                           'MSC' => 'MSC1_SDI1',
                           'PSI' => 'PSI5_RX0B'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC2_SLSO' => '2'
                                     },
                            'CCU' => {
                                       'CCU60_COUT61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT3' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SLSO4' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '3',
              'Port' => '02'
            },
    '5' => {
              'HwConnector' => 'PORT_02_04',
              'HwPadNr' => '5',
              'Input' => {
                           'CAN' => 'CAN_ECTT1,CAN0_RXDD',
                           'CCU' => 'CCU60_CC62INA,CCU61_CC62INB',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN4',
                           'I2C' => 'I2C0_SDAA',
                           'SPI' => 'SPI3_SLSIA'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC2_SCLK' => '2'
                                     },
                            'CCU' => {
                                       'CCU60_CC62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY_TXENA' => '6'
                                      },
                            'GTM' => {
                                     'GTM_TOUT4' => '1'
                                   },
                            'I2C' => {
                                       'I2C0_SDA' => '5'
                                     },
                            'PSI' => {
                                       'PSI5S_CLK' => '4'
                                     },
                            'SPI' => {
                                     'SPI3_SLSO0' => '3'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '4',
              'Port' => '02'
            },
    '6' => {
              'HwConnector' => 'PORT_02_05',
              'HwPadNr' => '6',
              'Input' => {
                           'CAN' => 'CAN_ECTT2',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN5',
                           'I2C' => 'I2C0_SCLA',
                           'PSI' => 'PSI5_RX1B,PSI5S_RXB',
                           'SENT' => 'SENT_SENT3C',
                           'SPI' => 'SPI3_MRSTA'
                         },
              'Output' => {
                            'CAN' => {
                                       'CAN0_TXD' => '2'
                                     },
                            'CCU' => {
                                       'CCU60_COUT62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY_TXENB' => '6'
                                      },
                            'GTM' => {
                                     'GTM_TOUT5' => '1'
                                   },
                            'I2C' => {
                                       'I2C0_SCL' => '5'
                                     },
                            'SPI' => {
                                     'SPI3_MRST' => '3'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '5',
              'Port' => '02'
            },
    '7' => {
              'HwConnector' => 'PORT_02_06',
              'HwPadNr' => '7',
              'Input' => {
                           'CCU' => 'CCU60_CC60INC,CCU60_CCPOS0A,CCU61_T12HRB',
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T3INA',
                           'GTM' => 'GTM_TIN6',
                           'SENT' => 'SENT_SENT2C',
                           'SPI' => 'SPI3_MTSRA'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC_EMUX00' => '5'
                                     },
                            'CCU' => {
                                       'CCU60_CC60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT6' => '1'
                                   },
                            'PSI' => {
                                       'PSI5S_TX' => '2',
                                       'PSI5_TX1' => '4'
                                     },
                            'SPI' => {
                                     'SPI3_MTSR' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '6',
              'Port' => '02'
            },
    '8' => {
              'HwConnector' => 'PORT_02_07',
              'HwPadNr' => '8',
              'Input' => {
                           'CCU' => 'CCU60_CC61INC,CCU60_CCPOS1A,CCU61_T13HRB',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_CINB',
                           'GPT' => 'GPT120_T3EUDA',
                           'GTM' => 'GTM_TIN7',
                           'PSI' => 'PSI5_RX2B',
                           'SENT' => 'SENT_SENT1C',
                           'SPI' => 'SPI3_SCLKA'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC_EMUX01' => '5'
                                     },
                            'CCU' => {
                                       'CCU60_CC61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC3_COUT' => '4'
                                       },
                            'GTM' => {
                                     'GTM_TOUT7' => '1'
                                   },
                            'SENT' => {
                                      'SENT_SPC1' => '6'
                                    },
                            'SPI' => {
                                     'SPI3_SCLK' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '7',
              'Port' => '02'
            },
    '9' => {
              'HwConnector' => 'PORT_02_08',
              'HwPadNr' => '9',
              'Input' => {
                           'CCU' => 'CCU60_CC62INC,CCU60_CCPOS2A,CCU61_T12HRC,CCU61_T13HRC',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_DINB,DSADC3_ITRE',
                           'GPT' => 'GPT120_T4INA',
                           'GTM' => 'GTM_TIN8',
                           'SENT' => 'SENT_SENT0C'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC_EMUX02' => '5'
                                     },
                            'CCU' => {
                                       'CCU60_CC62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ETH' => {
                                       'ETH_MDC' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT8' => '1'
                                   },
                            'PSI' => {
                                       'PSI5_TX2' => '4'
                                     },
                            'SPI' => {
                                     'SPI3_SLSO5' => '2'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '8',
              'Port' => '02'
            },
    '140' => {
              'HwConnector' => 'PORT_10_01',
              'HwPadNr' => '140',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T5EUDB',
                           'GTM' => 'GTM_TIN103',
                           'SPI' => 'SPI1_MRSTA'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC3_BFL1' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT103' => '1'
                                   },
                            'MSC' => {
                                       'MSC0_EN1' => '4',
                                       'MSC0_END3' => '6'
                                     },
                            'SPI' => {
                                     'SPI1_MRST' => '3',
                                     'SPI1_MTSR' => '2'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '1',
              'Port' => '10'
            },
    '141' => {
              'HwConnector' => 'PORT_10_02',
              'HwPadNr' => '141',
              'Input' => {
                           'CAN' => 'CAN2_RXDE',
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T6INB',
                           'GTM' => 'GTM_TIN104',
                           'MSC' => 'MSC0_SDI1',
                           'SCU' => 'SCU_REQ2',
                           'SPI' => 'SPI1_SCLKA'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC3_BFL2' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT104' => '1'
                                   },
                            'MSC' => {
                                       'MSC0_EN0' => '4',
                                       'MSC0_END2' => '6'
                                     },
                            'SPI' => {
                                     'SPI1_SCLK' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '2',
              'Port' => '10'
            },
    '142' => {
              'HwConnector' => 'PORT_10_03',
              'HwPadNr' => '142',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T5INB',
                           'GTM' => 'GTM_TIN105',
                           'SCU' => 'SCU_REQ3',
                           'SPI' => 'SPI1_MTSRA'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC3_BFL3' => '2'
                                     },
                            'CAN' => {
                                       'CAN2_TXD' => '6'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT105' => '1'
                                   },
                            'MSC' => {
                                       'MSC0_EN0' => '4',
                                       'MSC0_END2' => '5'
                                     },
                            'SPI' => {
                                     'SPI1_MTSR' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '3',
              'Port' => '10'
            },
    '143' => {
              'HwConnector' => 'PORT_10_05',
              'HwPadNr' => '143',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN107',
                           'MSC' => 'MSC0_INJ1',
                           'SCU' => 'SCU_HWCFG4'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC2_SLSO' => '6',
                                       'ASC2_TX' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GPT' => {
                                       'GPT120_T6OUT' => '5'
                                     },
                            'GTM' => {
                                     'GTM_TOUT107' => '1'
                                   },
                            'SPI' => {
                                     'SPI1_SLSO9' => '4',
                                     'SPI3_SLSO8' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '5',
              'Port' => '10'
            },
    '144' => {
              'HwConnector' => 'PORT_10_06',
              'HwPadNr' => '144',
              'Input' => {
                           'ASC' => 'ASC2_RXD',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN108',
                           'SCU' => 'SCU_HWCFG5',
                           'SPI' => 'SPI3_MTSRB'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC3_BFL0' => '7'
                                     },
                            'ASC' => {
                                       'ASC2_SCLK' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GPT' => {
                                       'GPT120_T3OUT' => '4'
                                     },
                            'GTM' => {
                                     'GTM_TOUT108' => '1'
                                   },
                            'SPI' => {
                                     'SPI1_MRST' => '6',
                                     'SPI3_MTSR' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '6',
              'Port' => '10'
            },
    '132' => {
              'HwConnector' => 'PORT_11_02',
              'HwPadNr' => '132',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN95'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU60_COUT63' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ETH' => {
                                       'ETH_TXD1' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT95' => '1'
                                   },
                            'MSC' => {
                                       'MSC0_EN1' => '5',
                                       'MSC0_END3' => '2'
                                     },
                            'SPI' => {
                                     'SPI0_SLSO5' => '3',
                                     'SPI1_SLSO5' => '4'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '2',
              'Port' => '11'
            },
    '133' => {
              'HwConnector' => 'PORT_11_03',
              'HwPadNr' => '133',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN96',
                           'MSC' => 'MSC0_SDI3',
                           'SPI' => 'SPI1_MRSTB'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU60_COUT62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY_TXDA' => '4'
                                      },
                            'ETH' => {
                                       'ETH_TXD0' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT96' => '1'
                                   },
                            'SPI' => {
                                     'SPI1_MRST' => '3'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '3',
              'Port' => '11'
            },
    '134' => {
              'HwConnector' => 'PORT_11_06',
              'HwPadNr' => '134',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN97',
                           'SPI' => 'SPI1_SCLKB'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU60_COUT61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY_TXENA' => '4',
                                        'ERAY_TXENB' => '2'
                                      },
                            'ETH' => {
                                       'ETH_TXEN' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT97' => '1'
                                   },
                            'MSC' => {
                                       'MSC0_FCLP' => '5'
                                     },
                            'SPI' => {
                                     'SPI1_SCLK' => '3'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '6',
              'Port' => '11'
            },
    '135' => {
              'HwConnector' => 'PORT_11_09',
              'HwPadNr' => '135',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'ERAY' => 'ERAY_RXDA1',
                           'ETH' => 'ETH_RXD1',
                           'GTM' => 'GTM_TIN98',
                           'SPI' => 'SPI1_MTSRB'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU60_COUT60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT98' => '1'
                                   },
                            'MSC' => {
                                       'MSC0_SOP' => '5'
                                     },
                            'SPI' => {
                                     'SPI1_MTSR' => '3'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '9',
              'Port' => '11'
            },
    '137' => {
              'HwConnector' => 'PORT_11_10',
              'HwPadNr' => '137',
              'Input' => {
                           'ASC' => 'ASC1_RXE',
                           'CAN' => 'CAN3_RXDD',
                           'DIO' => 'DIO_IN',
                           'ERAY' => 'ERAY_RXDB1',
                           'ETH' => 'ETH_RXD0',
                           'GTM' => 'GTM_TIN99',
                           'MSC' => 'MSC0_SDI0',
                           'SCU' => 'SCU_REQ12',
                           'SPI' => 'SPI1_SLSIA'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU60_CC62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT99' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_SLSO3' => '3',
                                     'SPI1_SLSO3' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '10',
              'Port' => '11'
            },
    '138' => {
              'HwConnector' => 'PORT_11_11',
              'HwPadNr' => '138',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'ETH' => 'ETH_CRSDVA',
                           'GTM' => 'GTM_TIN100'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU60_CC61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY_TXENB' => '6'
                                      },
                            'GTM' => {
                                     'GTM_TOUT100' => '1'
                                   },
                            'MSC' => {
                                       'MSC0_EN0' => '5',
                                       'MSC0_END2' => '2'
                                     },
                            'SPI' => {
                                     'SPI0_SLSO4' => '3',
                                     'SPI1_SLSO4' => '4'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '11',
              'Port' => '11'
            },
    '139' => {
              'HwConnector' => 'PORT_11_12',
              'HwPadNr' => '139',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'ETH' => 'ETH_REFCLK,ETH_TXCLKB,ETH_RXCLKA',
                           'GTM' => 'GTM_TIN101'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_TX' => '2'
                                     },
                            'CAN' => {
                                       'CAN3_TXD' => '5'
                                     },
                            'CCU' => {
                                       'CCU60_CC60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY_TXDB' => '4'
                                      },
                            'GTM' => {
                                     'GTM_ECLK2' => '3',
                                     'GTM_TOUT101' => '1'
                                   },
                            'SCU' => {
                                       'SCU_EXTCLK1' => '6'
                                     }
                          },
              'PadType' => 'MP+',
              'Pin' => '12',
              'Port' => '11'
            },
    '128' => {
              'HwConnector' => 'PORT_13_00',
              'HwPadNr' => '128',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN91'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT91' => '1'
                                   },
                            'MSC' => {
                                       'MSC0_EN1' => '4',
                                       'MSC0_END3' => '2',
                                       'MSC0_FCLN' => '5',
                                       'MSC0_FCLND' => '6'
                                     },
                            'SPI' => {
                                     'SPI2_SCLKN' => '3'
                                   }
                          },
              'PadType' => 'LVDSM_N,MP',
              'Pin' => '0',
              'Port' => '13'
            },
    '129' => {
              'HwConnector' => 'PORT_13_01',
              'HwPadNr' => '129',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN92',
                           'I2C' => 'I2C0_SCLB'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT92' => '1'
                                   },
                            'I2C' => {
                                       'I2C0_SCL' => '6'
                                     },
                            'MSC' => {
                                       'MSC0_FCLP' => '5'
                                     },
                            'SPI' => {
                                     'SPI2_SCLKP' => '3'
                                   }
                          },
              'PadType' => 'LVDSM_P,MP',
              'Pin' => '1',
              'Port' => '13'
            },
    '130' => {
              'HwConnector' => 'PORT_13_02',
              'HwPadNr' => '130',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_CAPINA',
                           'GTM' => 'GTM_TIN93',
                           'I2C' => 'I2C0_SDAB'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT93' => '1'
                                   },
                            'I2C' => {
                                       'I2C0_SDA' => '6'
                                     },
                            'MSC' => {
                                       'MSC0_FCLP' => '4',
                                       'MSC0_SON' => '5',
                                       'MSC0_SOND' => '7'
                                     },
                            'SPI' => {
                                     'SPI2_MTSRN' => '3'
                                   }
                          },
              'PadType' => 'LVDSM_N,MP',
              'Pin' => '2',
              'Port' => '13'
            },
    '131' => {
              'HwConnector' => 'PORT_13_03',
              'HwPadNr' => '131',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN94'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT94' => '1'
                                   },
                            'MSC' => {
                                       'MSC0_SOP' => '5'
                                     },
                            'SPI' => {
                                     'SPI2_MTSRP' => '3'
                                   }
                          },
              'PadType' => 'LVDSM_P,MP',
              'Pin' => '3',
              'Port' => '13'
            },
    '118' => {
              'HwConnector' => 'PORT_14_00',
              'HwPadNr' => '118',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN80'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC0_SCLK' => '6',
                                       'ASC0_TX' => '2'
                                     },
                            'CAN' => {
                                       'CAN1_TXD' => '5'
                                     },
                            'CCU' => {
                                       'CCU60_COUT62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY_TXDA' => '3',
                                        'ERAY_TXDB' => '4'
                                      },
                            'GTM' => {
                                     'GTM_TOUT80' => '1'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '0',
              'Port' => '14'
            },
    '119' => {
              'HwConnector' => 'PORT_14_01',
              'HwPadNr' => '119',
              'Input' => {
                           'ASC' => 'ASC0_RXA',
                           'CAN' => 'CAN1_RXDB',
                           'DIO' => 'DIO_IN',
                           'ERAY' => 'ERAY_RXDA3,ERAY_RXDB3',
                           'GTM' => 'GTM_TIN81',
                           'SCU' => 'SCU_REQ15,SCU_EVRWUPA'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC0_TX' => '2'
                                     },
                            'CCU' => {
                                       'CCU60_COUT63' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT81' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '1',
              'Port' => '14'
            },
    '120' => {
              'HwConnector' => 'PORT_14_02',
              'HwPadNr' => '120',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN82',
                           'SCU' => 'SCU_HWCFG2EVR13'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC2_SCLK' => '6',
                                       'ASC2_TX' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT82' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_SLSO1' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '2',
              'Port' => '14'
            },
    '121' => {
              'HwConnector' => 'PORT_14_03',
              'HwPadNr' => '121',
              'Input' => {
                           'ASC' => 'ASC2_RXA',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN83',
                           'MSC' => 'MSC0_SDI2',
                           'SCU' => 'SCU_REQ10,SCU_HWCFG3_BMI'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_SLSO' => '4',
                                       'ASC2_TX' => '2',
                                       'ASC3_SLSO' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT83' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_SLSO3' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '3',
              'Port' => '14'
            },
    '122' => {
              'HwConnector' => 'PORT_14_04',
              'HwPadNr' => '122',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN84',
                           'SCU' => 'SCU_HWCFG6'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT84' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '4',
              'Port' => '14'
            },
    '123' => {
              'HwConnector' => 'PORT_14_05',
              'HwPadNr' => '123',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN85',
                           'SCU' => 'SCU_HWCFG1EVR33'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY_TXDB' => '6'
                                      },
                            'GTM' => {
                                     'GTM_TOUT85' => '1'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '5',
              'Port' => '14'
            },
    '124' => {
              'HwConnector' => 'PORT_14_06',
              'HwPadNr' => '124',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN86',
                           'SCU' => 'SCU_HWCFG0DCLDO'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY_TXENB' => '6'
                                      },
                            'GTM' => {
                                     'GTM_TOUT86' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_SLSO2' => '3'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '6',
              'Port' => '14'
            },
    '109' => {
              'HwConnector' => 'PORT_15_00',
              'HwPadNr' => '109',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN71'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_SCLK' => '6',
                                       'ASC1_TX' => '2'
                                     },
                            'CAN' => {
                                       'CAN2_TXD' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT71' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_SLSO13' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '0',
              'Port' => '15'
            },
    '110' => {
              'HwConnector' => 'PORT_15_01',
              'HwPadNr' => '110',
              'Input' => {
                           'ASC' => 'ASC1_RXA',
                           'CAN' => 'CAN2_RXDA',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN72',
                           'SCU' => 'SCU_REQ16,SCU_EVRWUPB',
                           'SPI' => 'SPI2_SLSIB'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_TX' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT72' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_SLSO5' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '1',
              'Port' => '15'
            },
    '111' => {
              'HwConnector' => 'PORT_15_02',
              'HwPadNr' => '111',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN73',
                           'SPI' => 'SPI2_SLSIA,SPI2_MRSTE,SPI2_HSICINA'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC0_SCLK' => '6',
                                       'ASC0_TX' => '2'
                                     },
                            'CAN' => {
                                       'CAN1_TXD' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT73' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_SLSO0' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '2',
              'Port' => '15'
            },
    '112' => {
              'HwConnector' => 'PORT_15_03',
              'HwPadNr' => '112',
              'Input' => {
                           'ASC' => 'ASC0_RXB',
                           'CAN' => 'CAN1_RXDA',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN74',
                           'SPI' => 'SPI2_SCLKA,SPI2_HSICINB'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC0_TX' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT74' => '1'
                                   },
                            'MSC' => {
                                       'MSC0_EN1' => '5',
                                       'MSC0_END3' => '4'
                                     },
                            'SPI' => {
                                     'SPI2_SCLK' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '3',
              'Port' => '15'
            },
    '113' => {
              'HwConnector' => 'PORT_15_04',
              'HwPadNr' => '113',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN75',
                           'I2C' => 'I2C0_SCLC',
                           'SCU' => 'SCU_REQ0',
                           'SPI' => 'SPI2_MRSTA'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_TX' => '2'
                                     },
                            'CCU' => {
                                       'CCU60_CC62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT75' => '1'
                                   },
                            'I2C' => {
                                       'I2C0_SCL' => '6'
                                     },
                            'SPI' => {
                                     'SPI2_MRST' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '4',
              'Port' => '15'
            },
    '114' => {
              'HwConnector' => 'PORT_15_05',
              'HwPadNr' => '114',
              'Input' => {
                           'ASC' => 'ASC1_RXB',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN76',
                           'I2C' => 'I2C0_SDAC',
                           'SCU' => 'SCU_REQ13',
                           'SPI' => 'SPI2_MTSRA'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_TX' => '2'
                                     },
                            'CCU' => {
                                       'CCU60_CC61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT76' => '1'
                                   },
                            'I2C' => {
                                       'I2C0_SDA' => '6'
                                     },
                            'MSC' => {
                                       'MSC0_EN0' => '5',
                                       'MSC0_END2' => '4'
                                     },
                            'SPI' => {
                                     'SPI2_MTSR' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '5',
              'Port' => '15'
            },
    '115' => {
              'HwConnector' => 'PORT_15_06',
              'HwPadNr' => '115',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN77',
                           'SPI' => 'SPI2_MTSRB'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SCLK' => '6',
                                       'ASC3_TX' => '2'
                                     },
                            'CCU' => {
                                       'CCU60_CC60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT77' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_MTSR' => '3',
                                     'SPI2_SCLK' => '5'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '6',
              'Port' => '15'
            },
    '116' => {
              'HwConnector' => 'PORT_15_07',
              'HwPadNr' => '116',
              'Input' => {
                           'ASC' => 'ASC3_RXA',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN78',
                           'SPI' => 'SPI2_MRSTB'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_TX' => '2'
                                     },
                            'CCU' => {
                                       'CCU60_COUT60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT78' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_MRST' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '7',
              'Port' => '15'
            },
    '117' => {
              'HwConnector' => 'PORT_15_08',
              'HwPadNr' => '117',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN79',
                           'SCU' => 'SCU_REQ1',
                           'SPI' => 'SPI2_SCLKB'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SCLK' => '6'
                                     },
                            'CCU' => {
                                       'CCU60_COUT61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT79' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_SCLK' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '8',
              'Port' => '15'
            },
    '93' => {
              'HwConnector' => 'PORT_20_00',
              'HwPadNr' => '93',
              'Input' => {
                           'CAN' => 'CAN3_RXDC',
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T6EUDA',
                           'GTM' => 'GTM_TIN59',
                           'HSCT' => 'HSCT_SYSCLK',
                           'SCU' => 'SCU_REQ9'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SCLK' => '3',
                                       'ASC3_TX' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT59' => '1'
                                   },
                            'HSCT' => {
                                        'HSCT_SYSCLK' => '5'
                                      }
                          },
              'PadType' => 'MP',
              'Pin' => '0',
              'Port' => '20'
            },
    '94' => {
              'HwConnector' => 'PORT_20_02',
              'HwPadNr' => '94',
              'Input' => {
                           'DIO' => 'DIO_IN'
                         },
              'Output' => {},
              'PadType' => 'LP',
              'Pin' => '2',
              'Port' => '20'
            },
    '95' => {
              'HwConnector' => 'PORT_20_03',
              'HwPadNr' => '95',
              'Input' => {
                           'ASC' => 'ASC3_RXC',
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T6INA',
                           'GTM' => 'GTM_TIN61'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_TX' => '2'
                                     },
                            'CAN' => {
                                       'CAN3_TXD' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT61' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_SLSO9' => '3',
                                     'SPI2_SLSO9' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '3',
              'Port' => '20'
            },
    '100' => {
              'HwConnector' => 'PORT_20_06',
              'HwPadNr' => '100',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN62'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_RTS' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT62' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_SLSO8' => '3',
                                     'SPI2_SLSO8' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '6',
              'Port' => '20'
            },
    '101' => {
              'HwConnector' => 'PORT_20_07',
              'HwPadNr' => '101',
              'Input' => {
                           'ASC' => 'ASC1_CTSA',
                           'CAN' => 'CAN0_RXDB',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN63'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU61_COUT63' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT63' => '1'
                                   },
                            'SCU' => {
                                       'SCU_WDT1LCK' => '6'
                                     }
                          },
              'PadType' => 'LP',
              'Pin' => '7',
              'Port' => '20'
            },
    '102' => {
              'HwConnector' => 'PORT_20_08',
              'HwPadNr' => '102',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN64'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_SLSO' => '2'
                                     },
                            'CAN' => {
                                       'CAN0_TXD' => '5'
                                     },
                            'CCU' => {
                                       'CCU61_CC60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT64' => '1'
                                   },
                            'SCU' => {
                                       'SCU_WDT0LCK' => '6'
                                     },
                            'SPI' => {
                                     'SPI0_SLSO0' => '3',
                                     'SPI1_SLSO0' => '4'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '8',
              'Port' => '20'
            },
    '103' => {
              'HwConnector' => 'PORT_20_09',
              'HwPadNr' => '103',
              'Input' => {
                           'ASC' => 'ASC1_RXC',
                           'CAN' => 'CAN3_RXDE',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN65',
                           'SCU' => 'SCU_REQ11',
                           'SPI' => 'SPI0_SLSIB'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU61_CC61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT65' => '1'
                                   },
                            'SCU' => {
                                       'SCU_WDTSLCK' => '6'
                                     },
                            'SPI' => {
                                     'SPI0_SLSO1' => '3',
                                     'SPI1_SLSO1' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '9',
              'Port' => '20'
            },
    '104' => {
              'HwConnector' => 'PORT_20_10',
              'HwPadNr' => '104',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN66'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_SCLK' => '6',
                                       'ASC1_TX' => '2'
                                     },
                            'CAN' => {
                                       'CAN3_TXD' => '5'
                                     },
                            'CCU' => {
                                       'CCU61_CC62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT66' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_SLSO6' => '3',
                                     'SPI2_SLSO7' => '4'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '10',
              'Port' => '20'
            },
    '105' => {
              'HwConnector' => 'PORT_20_11',
              'HwPadNr' => '105',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN67',
                           'SPI' => 'SPI0_SCLKA'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU61_COUT60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT67' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_SCLK' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '11',
              'Port' => '20'
            },
    '106' => {
              'HwConnector' => 'PORT_20_12',
              'HwPadNr' => '106',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN68',
                           'SPI' => 'SPI0_MRSTA'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU61_COUT61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT68' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_MRST' => '3',
                                     'SPI0_MTSR' => '4'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '12',
              'Port' => '20'
            },
    '107' => {
              'HwConnector' => 'PORT_20_13',
              'HwPadNr' => '107',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN69',
                           'SPI' => 'SPI0_SLSIA'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU61_COUT62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT69' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_SCLK' => '5',
                                     'SPI0_SLSO2' => '3',
                                     'SPI1_SLSO2' => '4'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '13',
              'Port' => '20'
            },
    '108' => {
              'HwConnector' => 'PORT_20_14',
              'HwPadNr' => '108',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN70',
                           'SPI' => 'SPI0_MTSRA'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT70' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_MTSR' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '14',
              'Port' => '20'
            },
    '84' => {
              'HwConnector' => 'PORT_21_02',
              'HwPadNr' => '84',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN53',
                           'HSCT' => 'HSCT_RXDN',
                           'SCU' => 'SCU_EMGSTOPB',
                           'SPI' => 'SPI2_MRSTCN,SPI3_MRSTFN'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SLSO' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ETH' => {
                                       'ETH_MDC' => '5'
                                     },
                            'GTM' => {
                                     'GTM_TOUT53' => '1'
                                   }
                          },
              'PadType' => 'LVDSH_N,F',
              'Pin' => '2',
              'Port' => '21'
            },
    '85' => {
              'HwConnector' => 'PORT_21_03',
              'HwPadNr' => '85',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN54',
                           'HSCT' => 'HSCT_RXDP',
                           'SPI' => 'SPI2_MRSTCP,SPI3_MRSTFP'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT54' => '1'
                                   }
                          },
              'PadType' => 'LVDSH_P,F',
              'Pin' => '3',
              'Port' => '21'
            },
    '86' => {
              'HwConnector' => 'PORT_21_04',
              'HwPadNr' => '86',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN55'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT55' => '1'
                                   }
                          },
              'PadType' => 'LVDSH_N,F',
              'Pin' => '4',
              'Port' => '21'
            },
    '87' => {
              'HwConnector' => 'PORT_21_05',
              'HwPadNr' => '87',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN56'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SCLK' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT56' => '1'
                                   }
                          },
              'PadType' => 'LVDSH_P,F',
              'Pin' => '5',
              'Port' => '21'
            },
    '88' => {
              'HwConnector' => 'PORT_21_06',
              'HwPadNr' => '88',
              'Input' => {
                           'ASC' => 'ASC3_RXF',
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T5EUDA',
                           'GTM' => 'GTM_TIN57'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SLSO' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GPT' => {
                                       'GPT120_T3OUT' => '7'
                                     },
                            'GTM' => {
                                     'GTM_TOUT57' => '1'
                                   },
                            'HSCT' => {
                                        'HSCT_SYSCLK' => '5'
                                      }
                          },
              'PadType' => 'A2',
              'Pin' => '6',
              'Port' => '21'
            },
    '90' => {
              'HwConnector' => 'PORT_21_07',
              'HwPadNr' => '90',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'ETH' => 'ETH_RXERB',
                           'GPT' => 'GPT120_T5INA',
                           'GTM' => 'GTM_TIN58'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SCLK' => '3',
                                       'ASC3_TX' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GPT' => {
                                       'GPT120_T6OUT' => '7'
                                     },
                            'GTM' => {
                                     'GTM_TOUT58' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '7',
              'Port' => '21'
            },
    '74' => {
              'HwConnector' => 'PORT_22_00',
              'HwPadNr' => '74',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN47',
                           'SPI' => 'SPI3_MTSRE'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT47' => '1'
                                   },
                            'MSC' => {
                                       'MSC1_FCLN' => '5',
                                       'MSC1_FCLND' => '6'
                                     },
                            'SPI' => {
                                     'SPI3_MTSR' => '3',
                                     'SPI3_SCLKN' => '4'
                                   }
                          },
              'PadType' => 'LVDSM_N,MP',
              'Pin' => '0',
              'Port' => '22'
            },
    '75' => {
              'HwConnector' => 'PORT_22_01',
              'HwPadNr' => '75',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN48',
                           'SPI' => 'SPI3_MRSTE'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT48' => '1'
                                   },
                            'MSC' => {
                                       'MSC1_FCLP' => '5'
                                     },
                            'SPI' => {
                                     'SPI3_MRST' => '3',
                                     'SPI3_SCLKP' => '4'
                                   }
                          },
              'PadType' => 'LVDSM_P,MP',
              'Pin' => '1',
              'Port' => '22'
            },
    '76' => {
              'HwConnector' => 'PORT_22_02',
              'HwPadNr' => '76',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN49',
                           'SPI' => 'SPI3_SLSID'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT49' => '1'
                                   },
                            'MSC' => {
                                       'MSC1_SON' => '5',
                                       'MSC1_SOND' => '6'
                                     },
                            'SPI' => {
                                     'SPI3_MTSRN' => '4',
                                     'SPI3_SLSO12' => '3'
                                   }
                          },
              'PadType' => 'LVDSM_N,MP',
              'Pin' => '2',
              'Port' => '22'
            },
    '77' => {
              'HwConnector' => 'PORT_22_03',
              'HwPadNr' => '77',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN50',
                           'SPI' => 'SPI3_SCLKE'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT50' => '1'
                                   },
                            'MSC' => {
                                       'MSC1_SOP' => '5'
                                     },
                            'SPI' => {
                                     'SPI3_MTSRP' => '4',
                                     'SPI3_SCLK' => '3'
                                   }
                          },
              'PadType' => 'LVDSM_P,MP',
              'Pin' => '3',
              'Port' => '22'
            },
    '73' => {
              'HwConnector' => 'PORT_23_01',
              'HwPadNr' => '73',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN42',
                           'MSC' => 'MSC1_SDI0'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_RTS' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_ECLK0' => '4',
                                     'GTM_TOUT42' => '1'
                                   },
                            'SCU' => {
                                       'SCU_EXTCLK0' => '6'
                                     },
                            'SPI' => {
                                     'SPI3_SLSO13' => '3'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '1',
              'Port' => '23'
            },
    '70' => {
              'HwConnector' => 'PORT_32_00',
              'HwPadNr' => '70',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN36'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT36' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '0',
              'Port' => '32'
            },
    '72' => {
              'HwConnector' => 'PORT_32_04',
              'HwPadNr' => '72',
              'Input' => {
                           'ASC' => 'ASC1_CTSB',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN40',
                           'MSC' => 'MSC1_SDI2'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU60_COUT63' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_ECLK1' => '4',
                                     'GTM_TOUT40' => '1'
                                   },
                            'MSC' => {
                                       'MSC1_EN0' => '5',
                                       'MSC1_END2' => '3'
                                     },
                            'SCU' => {
                                       'SCU_EXTCLK1' => '6'
                                     }
                          },
              'PadType' => 'MP+',
              'Pin' => '4',
              'Port' => '32'
            },
    '60' => {
              'HwConnector' => 'PORT_33_04',
              'HwPadNr' => '60',
              'Input' => {
                           'CCU' => 'CCU61_CTRAPC',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC0_ITRF',
                           'GTM' => 'GTM_TIN26'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC0_BFL0' => '6',
                                       'ADC_EMUX12' => '5'
                                     },
                            'ASC' => {
                                       'ASC2_RTS' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT26' => '1'
                                   },
                            'PSI' => {
                                       'PSI5_TX1' => '4'
                                     }
                          },
              'PadType' => 'LP',
              'Pin' => '4',
              'Port' => '33'
            },
    '61' => {
              'HwConnector' => 'PORT_33_05',
              'HwPadNr' => '61',
              'Input' => {
                           'ASC' => 'ASC2_CTSB',
                           'CCU' => 'CCU61_CCPOS2C',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC0_CINB',
                           'GPT' => 'GPT120_T4EUDB',
                           'GTM' => 'GTM_TIN27',
                           'PSI' => 'PSI5_RX2C,PSI5S_RXC',
                           'SENT' => 'SENT_SENT5C'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC0_BFL1' => '6',
                                       'ADC_EMUX11' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC0_COUT' => '4'
                                       },
                            'GTM' => {
                                     'GTM_TOUT27' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_SLSO7' => '2',
                                     'SPI1_SLSO7' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '5',
              'Port' => '33'
            },
    '62' => {
              'HwConnector' => 'PORT_33_06',
              'HwPadNr' => '62',
              'Input' => {
                           'CCU' => 'CCU61_CCPOS1C',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC0_DINB,DSADC2_ITRF',
                           'GPT' => 'GPT120_T2EUDB',
                           'GTM' => 'GTM_TIN28',
                           'SENT' => 'SENT_SENT4C'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC0_BFL2' => '6',
                                       'ADC_EMUX10' => '5'
                                     },
                            'ASC' => {
                                       'ASC2_SLSO' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT28' => '1'
                                   },
                            'PSI' => {
                                       'PSI5S_TX' => '7',
                                       'PSI5_TX2' => '4'
                                     }
                          },
              'PadType' => 'LP',
              'Pin' => '6',
              'Port' => '33'
            },
    '63' => {
              'HwConnector' => 'PORT_33_07',
              'HwPadNr' => '63',
              'Input' => {
                           'CAN' => 'CAN0_RXDE',
                           'CCU' => 'CCU61_CCPOS0C',
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T2INB',
                           'GTM' => 'GTM_TIN29',
                           'SCU' => 'SCU_REQ8'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC0_BFL3' => '6'
                                     },
                            'ASC' => {
                                       'ASC2_SCLK' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT29' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SLSO7' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '7',
              'Port' => '33'
            },
    '64' => {
              'HwConnector' => 'PORT_33_08',
              'HwPadNr' => '64',
              'Input' => {
                           'ASC' => 'ASC2_RXE',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN30',
                           'SCU' => 'SCU_EMGSTOPA'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC2_TX' => '2'
                                     },
                            'CAN' => {
                                       'CAN0_TXD' => '5'
                                     },
                            'CCU' => {
                                       'CCU61_COUT62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT30' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SLSO2' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '8',
              'Port' => '33'
            },
    '65' => {
              'HwConnector' => 'PORT_33_09',
              'HwPadNr' => '65',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN31',
                           'SPI' => 'SPI3_HSICINA'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC2_SCLK' => '4',
                                       'ASC2_TX' => '2'
                                     },
                            'CCU' => {
                                       'CCU61_CC62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT31' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SLSO1' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '9',
              'Port' => '33'
            },
    '66' => {
              'HwConnector' => 'PORT_33_10',
              'HwPadNr' => '66',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN32',
                           'SPI' => 'SPI3_SLSIC,SPI3_HSICINB'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_SLSO' => '4'
                                     },
                            'CCU' => {
                                       'CCU61_COUT61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT32' => '1'
                                   },
                            'PSI' => {
                                       'PSI5S_CLK' => '5'
                                     },
                            'SPI' => {
                                     'SPI1_SLSO6' => '2',
                                     'SPI3_SLSO11' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '10',
              'Port' => '33'
            },
    '67' => {
              'HwConnector' => 'PORT_33_11',
              'HwPadNr' => '67',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN33',
                           'SPI' => 'SPI3_SCLKD'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_SCLK' => '2'
                                     },
                            'CCU' => {
                                       'CCU61_CC61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC_CGPWMN' => '6'
                                       },
                            'GTM' => {
                                     'GTM_TOUT33' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SCLK' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '11',
              'Port' => '33'
            },
    '68' => {
              'HwConnector' => 'PORT_33_12',
              'HwPadNr' => '68',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN34',
                           'SPI' => 'SPI3_MTSRD'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_SCLK' => '4',
                                       'ASC1_TX' => '2'
                                     },
                            'CCU' => {
                                       'CCU61_COUT60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC_CGPWMP' => '6'
                                       },
                            'GTM' => {
                                     'GTM_TOUT34' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_MTSR' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '12',
              'Port' => '33'
            },
    '69' => {
              'HwConnector' => 'PORT_33_13',
              'HwPadNr' => '69',
              'Input' => {
                           'ASC' => 'ASC1_RXF',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC_SGNB',
                           'GTM' => 'GTM_TIN35',
                           'MSC' => 'MSC1_INJ1',
                           'SPI' => 'SPI3_MRSTD'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_TX' => '2'
                                     },
                            'CCU' => {
                                       'CCU61_CC60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT35' => '1'
                                   },
                            'SCU' => {
                                       'SCU_DCDCSYNC' => '6'
                                     },
                            'SPI' => {
                                     'SPI2_SLSO6' => '4',
                                     'SPI3_MRST' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '13',
              'Port' => '33'
            },
    '36' => {
              'HwConnector' => 'PORT_40_00',
              'HwPadNr' => '36',
              'Input' => {
                           'ADC' => 'ADC1_CH8',
                           'CCU' => 'CCU60_CCPOS0D',
                           'DIO' => 'DIO_IN',
                           'SENT' => 'SENT_SENT0A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '0',
              'Port' => '40'
            },
    '35' => {
              'HwConnector' => 'PORT_40_01',
              'HwPadNr' => '35',
              'Input' => {
                           'ADC' => 'ADC1_CH9',
                           'CCU' => 'CCU60_CCPOS1B',
                           'DIO' => 'DIO_IN',
                           'SENT' => 'SENT_SENT1A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '1',
              'Port' => '40'
            },
    '33' => {
              'HwConnector' => 'PORT_40_06',
              'HwPadNr' => '33',
              'Input' => {
                           'ADC' => 'ADC2_CH4',
                           'CCU' => 'CCU61_CCPOS1B',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_DSPA',
                           'SENT' => 'SENT_SENT2D'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '6',
              'Port' => '40'
            },
    '32' => {
              'HwConnector' => 'PORT_40_07',
              'HwPadNr' => '32',
              'Input' => {
                           'ADC' => 'ADC2_CH5',
                           'CCU' => 'CCU61_CCPOS1D',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_DSNA',
                           'SENT' => 'SENT_SENT3D'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '7',
              'Port' => '40'
            },
    '31' => {
              'HwConnector' => 'PORT_40_08',
              'HwPadNr' => '31',
              'Input' => {
                           'ADC' => 'ADC2_CH6',
                           'CCU' => 'CCU61_CCPOS2B',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_DSPB',
                           'SENT' => 'SENT_SENT4A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '8',
              'Port' => '40'
            },
    '30' => {
              'HwConnector' => 'PORT_40_09',
              'HwPadNr' => '30',
              'Input' => {
                           'ADC' => 'ADC2_CH7',
                           'CCU' => 'CCU61_CCPOS2D',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_DSNB',
                           'SENT' => 'SENT_SENT5A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '9',
              'Port' => '40'
            },
);
####################################################################################################
# Initialize()
#
# Initialize reference hash describing the abilities of IfxDev3.
#
# \retval  Port structure of TC27x in BGA package
####################################################################################################
sub Initialize
{
    # Initialization of reference hashes
    return (\%machineReg_h, \%machineDesc_h, \%machineBaseAddress_h, \%machineExtIntReq_h);
}

1;
