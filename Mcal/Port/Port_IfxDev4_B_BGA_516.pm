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
    "PDISC"  => { ID =>  8, OFFSET =>  0x60, RESETVALUE => 0x00007FFF },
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
    'PORT_10_07' => { 'ERS0' => '2' },

    'PORT_14_03' => { 'ERS1' => '0' },
    'PORT_10_08' => { 'ERS1' => '2' },

    'PORT_10_02' => { 'ERS2' => '0' },
  # 'PORT_02_01' => { 'ERS2' => '1' },        # not connected on JDP
  # 'PORT_00_04' => { 'ERS2' => '2' },        # not connected on JDP

  # 'PORT_10_03' => { 'ERS3' => '0' },        # not connected on JDP
  # 'PORT_14_01' => { 'ERS3' => '1' },        # not connected on JDP
  # 'PORT_02_00' => { 'ERS3' => '2' },        # not connected on JDP

  # 'PORT_33_07' => { 'ERS4' => '0' },        # not connected on JDP
    'PORT_15_05' => { 'ERS4' => '3' },

    'PORT_15_08' => { 'ERS5' => '0' },

    'PORT_20_00' => { 'ERS6' => '0' },
  # 'PORT_11_10' => { 'ERS6' => '3' },        # not connected on JDP

  # 'PORT_20_09' => { 'ERS7' => '0' },        # not connected on JDP
  # 'PORT_15_01' => { 'ERS7' => '2' },        # not connected on JDP
);

# !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
# !!! Manual patched P11_02, P11_03, P11_06, P11_12 from MP+ to MPR !!!
# !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
# Source file used to generate this data: TC29x_DS_v0.6_BGA516_IO_Spirit.xml
# 2013-08-08T07:18:52Z
my %machineDesc_h =
(
    'M6' => {
              'HwConnector' => 'PORT_00_00',
              'HwPadNr' => 'M6',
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
    'M7' => {
              'HwConnector' => 'PORT_00_01',
              'HwPadNr' => 'M7',
              'Input' => {
                           'ADC' => 'ADC7_CH5',
                           'ASC' => 'ASC3_RXE',
                           'CAN' => 'CAN1_RXDD',
                           'CCU' => 'CCU60_CC60INB,CCU61_CC60INA',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC5_CINA,DSADC5_DSNA,DSADC7_CINB',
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
                                         'DSADC5_COUT' => '4',
                                         'DSADC7_COUT' => '5'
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
    'N6' => {
              'HwConnector' => 'PORT_00_02',
              'HwPadNr' => 'N6',
              'Input' => {
                           'ADC' => 'ADC7_CH4',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC5_DINA,DSADC7_DINB,DSADC5_DSPA',
                           'GTM' => 'GTM_TIN11',
                           'SENT' => 'SENT_SENT1B'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SCLK' => '2'
                                     },
                            'CAN' => {
                                       'CAN3_TXD' => '5',
                                       'CANR1_TXD' => '3'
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
                                     },
                            'SPI' => {
                                     'SPI3_SLSO4' => '6'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '2',
              'Port' => '00'
            },
    'N7' => {
              'HwConnector' => 'PORT_00_03',
              'HwPadNr' => 'N7',
              'Input' => {
                           'ADC' => 'ADC7_CH3',
                           'CAN' => 'CAN3_RXDA,CANR1_RXDA',
                           'CCU' => 'CCU60_CC61INB,CCU61_CC61INA',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_CINA,DSADC5_ITRF',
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
    'P6' => {
              'HwConnector' => 'PORT_00_04',
              'HwPadNr' => 'P6',
              'Input' => {
                           'ADC' => 'ADC7_CH2',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_DINA,DSADC_SGNA',
                           'GTM' => 'GTM_TIN13',
                           'SCU' => 'SCU_REQ7',
                           'SENT' => 'SENT_SENT3B'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC4_BFL0' => '5'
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
    'P7' => {
              'HwConnector' => 'PORT_00_05',
              'HwPadNr' => 'P7',
              'Input' => {
                           'ADC' => 'ADC7_CH1',
                           'CCU' => 'CCU60_CC62INB,CCU61_CC62INA',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC2_CINA',
                           'GTM' => 'GTM_TIN14',
                           'PSI' => 'PSI5_RX2A',
                           'SENT' => 'SENT_SENT4B'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC4_BFL1' => '5'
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
                                    },
                            'SPI' => {
                                     'SPI3_SLSO3' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '5',
              'Port' => '00'
            },
    'P9' => {
              'HwConnector' => 'PORT_00_06',
              'HwPadNr' => 'P9',
              'Input' => {
                           'ADC' => 'ADC7_CH0',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC2_DINA,DSADC4_ITRF',
                           'GTM' => 'GTM_TIN15',
                           'SENT' => 'SENT_SENT5B'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC4_BFL2' => '3',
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
    'R6' => {
              'HwConnector' => 'PORT_00_07',
              'HwPadNr' => 'R6',
              'Input' => {
                           'ADC' => 'ADC6_CH5',
                           'CCU' => 'CCU61_CC60INC,CCU61_CCPOS0A,CCU60_T12HRB',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC4_CINA,DSADC4_DSNA',
                           'GPT' => 'GPT120_T2INA',
                           'GTM' => 'GTM_TIN16',
                           'SENT' => 'SENT_SENT6B'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC4_BFL3' => '3',
                                       'ADC_EMUX11' => '5'
                                     },
                            'CCU' => {
                                       'CCU61_CC60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC4_COUT' => '4'
                                       },
                            'GTM' => {
                                     'GTM_TOUT16' => '1'
                                   },
                            'SENT' => {
                                      'SENT_SPC6' => '6'
                                    }
                          },
              'PadType' => 'LP',
              'Pin' => '7',
              'Port' => '00'
            },
    'R9' => {
              'HwConnector' => 'PORT_00_08',
              'HwPadNr' => 'R9',
              'Input' => {
                           'ADC' => 'ADC6_CH4',
                           'CCU' => 'CCU61_CC61INC,CCU61_CCPOS1A,CCU60_T13HRB',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC4_DINA,DSADC4_DSPA',
                           'GPT' => 'GPT120_T2EUDA',
                           'GTM' => 'GTM_TIN17',
                           'SENT' => 'SENT_SENT7B'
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
                            'SENT' => {
                                      'SENT_SPC7' => '6'
                                    },
                            'SPI' => {
                                     'SPI3_SLSO6' => '2'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '8',
              'Port' => '00'
            },
    'R7' => {
              'HwConnector' => 'PORT_00_09',
              'HwPadNr' => 'R7',
              'Input' => {
                           'ADC' => 'ADC6_CH3',
                           'CCU' => 'CCU61_CC62INC,CCU61_CCPOS2A,CCU60_T13HRC,CCU60_T12HRC',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC1_CINA,DSADC3_ITRF',
                           'GPT' => 'GPT120_T4EUDA',
                           'GTM' => 'GTM_TIN18',
                           'SENT' => 'SENT_SENT8B'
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
                            'DSADC' => {
                                         'DSADC1_COUT' => '4'
                                       },
                            'GTM' => {
                                     'GTM_TOUT18' => '1'
                                   },
                            'SENT' => {
                                      'SENT_SPC8' => '6'
                                    },
                            'SPI' => {
                                     'SPI3_SLSO7' => '2'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '9',
              'Port' => '00'
            },
    'R10' => {
              'HwConnector' => 'PORT_00_10',
              'HwPadNr' => 'R10',
              'Input' => {
                           'ADC' => 'ADC6_CH2',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC1_DINA',
                           'GTM' => 'GTM_TIN19',
                           'SENT' => 'SENT_SENT9B'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU61_COUT63' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT19' => '1'
                                   },
                            'SENT' => {
                                      'SENT_SPC9' => '6'
                                    }
                          },
              'PadType' => 'LP',
              'Pin' => '10',
              'Port' => '00'
            },
    'T6' => {
              'HwConnector' => 'PORT_00_11',
              'HwPadNr' => 'T6',
              'Input' => {
                           'ADC' => 'ADC6_CH1',
                           'CCU' => 'CCU60_CTRAPA,CCU61_T12HRE',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC0_CINA',
                           'GTM' => 'GTM_TIN20'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC0_COUT' => '4'
                                       },
                            'GTM' => {
                                     'GTM_TOUT20' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '11',
              'Port' => '00'
            },
    'T7' => {
              'HwConnector' => 'PORT_00_12',
              'HwPadNr' => 'T7',
              'Input' => {
                           'ADC' => 'ADC6_CH0',
                           'ASC' => 'ASC3_CTSA',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC0_DINA',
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
    'T2' => {
              'HwConnector' => 'PORT_00_13',
              'HwPadNr' => 'T2',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC6_DINA',
                           'GTM' => 'GTM_TIN167'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT167' => '1'
                                   },
                            'SCU' => {
                                       'SCU_EXTCLK1' => '4'
                                     }
                          },
              'PadType' => 'MP+',
              'Pin' => '13',
              'Port' => '00'
            },
    'U2' => {
              'HwConnector' => 'PORT_00_14',
              'HwPadNr' => 'U2',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC6_CINA',
                           'GTM' => 'GTM_TIN166'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC6_COUT' => '4'
                                       },
                            'GTM' => {
                                     'GTM_TOUT166' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '14',
              'Port' => '00'
            },
    'U1' => {
              'HwConnector' => 'PORT_00_15',
              'HwPadNr' => 'U1',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC6_ITRF',
                           'GTM' => 'GTM_TIN168'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT168' => '1'
                                   },
                            'SCU' => {
                                       'SCU_EXTCLK0' => '4'
                                     }
                          },
              'PadType' => 'MP+',
              'Pin' => '15',
              'Port' => '00'
            },
    'J2' => {
              'HwConnector' => 'PORT_01_00',
              'HwPadNr' => 'J2',
              'Input' => {
                           'CAN' => 'CAN3_RXDF,CANR1_RXDE',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC6_ITRE',
                           'GTM' => 'GTM_TIN155'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT155' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '0',
              'Port' => '01'
            },
    'K1' => {
              'HwConnector' => 'PORT_01_01',
              'HwPadNr' => 'K1',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC8_ITRE',
                           'ERAY' => 'ERAY1_RXDA1',
                           'GTM' => 'GTM_TIN159',
                           'SENT' => 'SENT_SENT10B'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT159' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '1',
              'Port' => '01'
            },
    'K2' => {
              'HwConnector' => 'PORT_01_02',
              'HwPadNr' => 'K2',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC7_CINA',
                           'GTM' => 'GTM_TIN156'
                         },
              'Output' => {
                            'CAN' => {
                                       'CAN3_TXD' => '3',
                                       'CANR1_TXD' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC7_COUT' => '6'
                                       },
                            'GTM' => {
                                     'GTM_TOUT156' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '2',
              'Port' => '01'
            },
    'M10' => {
              'HwConnector' => 'PORT_01_03',
              'HwPadNr' => 'M10',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC7_ITRF',
                           'GTM' => 'GTM_TIN111',
                           'SPI' => 'SPI3_SLSIB'
                         },
              'Output' => {
                            'CAN' => {
                                       'CAN1_TXD' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT111' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SLSO9' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '3',
              'Port' => '01'
            },
    'M9' => {
              'HwConnector' => 'PORT_01_04',
              'HwPadNr' => 'M9',
              'Input' => {
                           'CAN' => 'CAN1_RXDC',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC7_ITRE',
                           'GTM' => 'GTM_TIN112'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT112' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SLSO10' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '4',
              'Port' => '01'
            },
    'N10' => {
              'HwConnector' => 'PORT_01_05',
              'HwPadNr' => 'N10',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC8_CINA',
                           'GTM' => 'GTM_TIN113',
                           'SPI' => 'SPI3_MRSTC'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC8_COUT' => '6'
                                       },
                            'GTM' => {
                                     'GTM_TOUT113' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_MRST' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '5',
              'Port' => '01'
            },
    'N9' => {
              'HwConnector' => 'PORT_01_06',
              'HwPadNr' => 'N9',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC8_DINA',
                           'GTM' => 'GTM_TIN114',
                           'SPI' => 'SPI3_MTSRC'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT114' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_MTSR' => '4'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '6',
              'Port' => '01'
            },
    'P10' => {
              'HwConnector' => 'PORT_01_07',
              'HwPadNr' => 'P10',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC8_ITRF',
                           'GTM' => 'GTM_TIN115',
                           'SPI' => 'SPI3_SCLKC'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT115' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SCLK' => '4'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '7',
              'Port' => '01'
            },
    'L1' => {
              'HwConnector' => 'PORT_01_08',
              'HwPadNr' => 'L1',
              'Input' => {
                           'ASC' => 'ASC0_RXC',
                           'CAN' => 'CAN0_RXDF,CANR0_RXDE',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC9_DINA',
                           'ERAY' => 'ERAY1_RXDB1',
                           'GTM' => 'GTM_TIN162',
                           'SENT' => 'SENT_SENT12B'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT162' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '8',
              'Port' => '01'
            },
    'L2' => {
              'HwConnector' => 'PORT_01_09',
              'HwPadNr' => 'L2',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC9_CINA',
                           'GTM' => 'GTM_TIN160',
                           'SENT' => 'SENT_SENT11B'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC9_COUT' => '6'
                                       },
                            'GTM' => {
                                     'GTM_TOUT160' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '9',
              'Port' => '01'
            },
    'M2' => {
              'HwConnector' => 'PORT_01_10',
              'HwPadNr' => 'M2',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC9_ITRF',
                           'GTM' => 'GTM_TIN163',
                           'SENT' => 'SENT_SENT13B'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT163' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '10',
              'Port' => '01'
            },
    'M1' => {
              'HwConnector' => 'PORT_01_11',
              'HwPadNr' => 'M1',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC9_ITRE',
                           'GTM' => 'GTM_TIN165',
                           'SENT' => 'SENT_SENT14B'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT165' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '11',
              'Port' => '01'
            },
    'N2' => {
              'HwConnector' => 'PORT_01_12',
              'HwPadNr' => 'N2',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN158'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY1_TXDA' => '6'
                                      },
                            'GTM' => {
                                     'GTM_TOUT158' => '1'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '12',
              'Port' => '01'
            },
    'N1' => {
              'HwConnector' => 'PORT_01_13',
              'HwPadNr' => 'N1',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN161'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC0_TX' => '2'
                                     },
                            'CAN' => {
                                       'CAN0_TXD' => '4',
                                       'CANR0_TXD' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY1_TXDB' => '6'
                                      },
                            'GTM' => {
                                     'GTM_TOUT161' => '1'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '13',
              'Port' => '01'
            },
    'P2' => {
              'HwConnector' => 'PORT_01_14',
              'HwPadNr' => 'P2',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN164'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY1_TXENA' => '6'
                                      },
                            'GTM' => {
                                     'GTM_TOUT164' => '1'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '14',
              'Port' => '01'
            },
    'P1' => {
              'HwConnector' => 'PORT_01_15',
              'HwPadNr' => 'P1',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC7_DINA',
                           'GTM' => 'GTM_TIN157'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT157' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '15',
              'Port' => '01'
            },
    'G6' => {
              'HwConnector' => 'PORT_02_00',
              'HwPadNr' => 'G6',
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
                                        'ERAY0_TXDA' => '6'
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
    'H7' => {
              'HwConnector' => 'PORT_02_01',
              'HwPadNr' => 'H7',
              'Input' => {
                           'ASC' => 'ASC2_RXB',
                           'CAN' => 'CAN0_RXDA',
                           'DIO' => 'DIO_IN',
                           'ERAY' => 'ERAY0_RXDA2',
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
                                     'SPI3_SLSO2' => '3',
                                     'SPI4_SLSO7' => '2'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '1',
              'Port' => '02'
            },
    'H6' => {
              'HwConnector' => 'PORT_02_02',
              'HwPadNr' => 'H6',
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
                                        'ERAY0_TXDB' => '6'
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
    'J7' => {
              'HwConnector' => 'PORT_02_03',
              'HwPadNr' => 'J7',
              'Input' => {
                           'ASC' => 'ASC1_RXG',
                           'CAN' => 'CAN2_RXDB',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC5_CINB',
                           'ERAY' => 'ERAY0_RXDB2',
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
                            'DSADC' => {
                                         'DSADC5_COUT' => '4'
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
    'J6' => {
              'HwConnector' => 'PORT_02_04',
              'HwPadNr' => 'J6',
              'Input' => {
                           'CAN' => 'CAN_ECTT1,CAN0_RXDD',
                           'CCU' => 'CCU60_CC62INA,CCU61_CC62INB',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC5_DINB',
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
                                        'ERAY0_TXENA' => '6'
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
    'K7' => {
              'HwConnector' => 'PORT_02_05',
              'HwPadNr' => 'K7',
              'Input' => {
                           'CAN' => 'CAN_ECTT2',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC4_CINB',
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
                            'DSADC' => {
                                         'DSADC4_COUT' => '4'
                                       },
                            'ERAY' => {
                                        'ERAY0_TXENB' => '6'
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
    'K6' => {
              'HwConnector' => 'PORT_02_06',
              'HwPadNr' => 'K6',
              'Input' => {
                           'CCU' => 'CCU60_CC60INC,CCU60_CCPOS0A,CCU61_T12HRB',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC4_DINB,DSADC5_ITRE',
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
    'L7' => {
              'HwConnector' => 'PORT_02_07',
              'HwPadNr' => 'L7',
              'Input' => {
                           'CCU' => 'CCU60_CC61INC,CCU60_CCPOS1A,CCU61_T13HRB',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_CINB,DSADC4_ITRE',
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
    'L6' => {
              'HwConnector' => 'PORT_02_08',
              'HwPadNr' => 'L6',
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
    'K9' => {
              'HwConnector' => 'PORT_02_09',
              'HwPadNr' => 'K9',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN116'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC2_TX' => '2'
                                     },
                            'CAN' => {
                                       'CAN1_TXD' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT116' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '9',
              'Port' => '02'
            },
    'L10' => {
              'HwConnector' => 'PORT_02_10',
              'HwPadNr' => 'L10',
              'Input' => {
                           'ASC' => 'ASC2_RXC',
                           'CAN' => 'CAN1_RXDE',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN117'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT117' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '10',
              'Port' => '02'
            },
    'L9' => {
              'HwConnector' => 'PORT_02_11',
              'HwPadNr' => 'L9',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN118'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT118' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '11',
              'Port' => '02'
            },
    'F2' => {
              'HwConnector' => 'PORT_02_12',
              'HwPadNr' => 'F2',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN151'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT151' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SLSO5' => '2',
                                     'SPI4_SLSO4' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '12',
              'Port' => '02'
            },
    'F1' => {
              'HwConnector' => 'PORT_02_13',
              'HwPadNr' => 'F1',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN153'
                         },
              'Output' => {
                            'CAN' => {
                                       'CAN0_TXD' => '4',
                                       'CANR0_TXD' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT153' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SLSO7' => '2',
                                     'SPI4_SLSO6' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '13',
              'Port' => '02'
            },
    'G2' => {
              'HwConnector' => 'PORT_02_14',
              'HwPadNr' => 'G2',
              'Input' => {
                           'CAN' => 'CAN0_RXDH,CANR0_RXDD',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN154'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT154' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '14',
              'Port' => '02'
            },
    'G1' => {
              'HwConnector' => 'PORT_02_15',
              'HwPadNr' => 'G1',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN152'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY1_TXENB' => '6'
                                      },
                            'GTM' => {
                                     'GTM_TOUT152' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SLSO6' => '2',
                                     'SPI4_SLSO5' => '3'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '15',
              'Port' => '02'
            },
    'F12' => {
              'HwConnector' => 'PORT_10_00',
              'HwPadNr' => 'F12',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T6EUDB',
                           'GTM' => 'GTM_TIN102'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC6_BFL0' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT102' => '1'
                                   },
                            'SPI' => {
                                     'SPI1_SLSO10' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '0',
              'Port' => '10'
            },
    'G12' => {
              'HwConnector' => 'PORT_10_01',
              'HwPadNr' => 'G12',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T5EUDB',
                           'GTM' => 'GTM_TIN103',
                           'SPI' => 'SPI1_MRSTA'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC6_BFL1' => '5'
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
    'F10' => {
              'HwConnector' => 'PORT_10_02',
              'HwPadNr' => 'F10',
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
                                       'ADC6_BFL2' => '5'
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
    'F11' => {
              'HwConnector' => 'PORT_10_03',
              'HwPadNr' => 'F11',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T5INB',
                           'GTM' => 'GTM_TIN105',
                           'SCU' => 'SCU_REQ3',
                           'SPI' => 'SPI1_MTSRA'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC6_BFL3' => '2'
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
    'G11' => {
              'HwConnector' => 'PORT_10_04',
              'HwPadNr' => 'G11',
              'Input' => {
                           'CCU' => 'CCU60_CCPOS0C',
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T3INB',
                           'GTM' => 'GTM_TIN106',
                           'SPI' => 'SPI1_MTSRC'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT106' => '1'
                                   },
                            'MSC' => {
                                       'MSC0_EN0' => '5',
                                       'MSC0_END2' => '6'
                                     },
                            'SPI' => {
                                     'SPI1_MTSR' => '4',
                                     'SPI1_SLSO8' => '3'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '4',
              'Port' => '10'
            },
    'G10' => {
              'HwConnector' => 'PORT_10_05',
              'HwPadNr' => 'G10',
              'Input' => {
                           'CAN' => 'CANR0_RXDA',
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
                            'PSI' => {
                                       'PSI5_TX3' => '7'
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
    'F9' => {
              'HwConnector' => 'PORT_10_06',
              'HwPadNr' => 'F9',
              'Input' => {
                           'ASC' => 'ASC2_RXD',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN108',
                           'PSI' => 'PSI5_RX3C',
                           'SCU' => 'SCU_HWCFG5',
                           'SPI' => 'SPI3_MTSRB'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC7_BFL0' => '7'
                                     },
                            'ASC' => {
                                       'ASC2_SCLK' => '2'
                                     },
                            'CAN' => {
                                       'CANR0_TXD' => '5'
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
    'F8' => {
              'HwConnector' => 'PORT_10_07',
              'HwPadNr' => 'F8',
              'Input' => {
                           'ASC' => 'ASC2_CTSA',
                           'CCU' => 'CCU60_CCPOS1C',
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T3EUDB',
                           'GTM' => 'GTM_TIN109',
                           'SCU' => 'SCU_REQ4',
                           'SPI' => 'SPI3_MRSTB'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC7_BFL1' => '4'
                                     },
                            'CAN' => {
                                       'CANR0_TXD' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT109' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_MRST' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '7',
              'Port' => '10'
            },
    'G9' => {
              'HwConnector' => 'PORT_10_08',
              'HwPadNr' => 'G9',
              'Input' => {
                           'CAN' => 'CANR0_RXDB',
                           'CCU' => 'CCU60_CCPOS2C',
                           'DIO' => 'DIO_IN',
                           'GPT' => 'GPT120_T4INB',
                           'GTM' => 'GTM_TIN110',
                           'SCU' => 'SCU_REQ5',
                           'SPI' => 'SPI3_SCLKB'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC2_RTS' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT110' => '1'
                                   },
                            'SPI' => {
                                     'SPI3_SCLK' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '8',
              'Port' => '10'
            },
    'B8' => {
              'HwConnector' => 'PORT_10_09',
              'HwPadNr' => 'B8',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN265',
                           'SENT' => 'SENT_SENT10C'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT265' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '9',
              'Port' => '10'
            },
    'B7' => {
              'HwConnector' => 'PORT_10_10',
              'HwPadNr' => 'B7',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN266',
                           'SENT' => 'SENT_SENT11C'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT266' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '10',
              'Port' => '10'
            },
    'A7' => {
              'HwConnector' => 'PORT_10_11',
              'HwPadNr' => 'A7',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN269',
                           'SENT' => 'SENT_SENT14C'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT269' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '11',
              'Port' => '10'
            },
    'A6' => {
              'HwConnector' => 'PORT_10_13',
              'HwPadNr' => 'A6',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN268',
                           'SENT' => 'SENT_SENT13C'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT268' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '13',
              'Port' => '10'
            },
    'B5' => {
              'HwConnector' => 'PORT_10_14',
              'HwPadNr' => 'B5',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN267',
                           'SENT' => 'SENT_SENT12C'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT267' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '14',
              'Port' => '10'
            },
    'A5' => {
              'HwConnector' => 'PORT_10_15',
              'HwPadNr' => 'A5',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN270'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT270' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '15',
              'Port' => '10'
            },
    'K15' => {
              'HwConnector' => 'PORT_11_00',
              'HwPadNr' => 'K15',
              'Input' => {
                           'ASC' => 'ASC3_RXB',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN119'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_TX' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ETH' => {
                                       'ETH_TXD3' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT119' => '1'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '0',
              'Port' => '11'
            },
    'K14' => {
              'HwConnector' => 'PORT_11_01',
              'HwPadNr' => 'K14',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN120'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SCLK' => '2',
                                       'ASC3_TX' => '3'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ETH' => {
                                       'ETH_TXD2' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT120' => '1'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '1',
              'Port' => '11'
            },
    'F15' => {
              'HwConnector' => 'PORT_11_02',
              'HwPadNr' => 'F15',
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
              'PadType' => 'MPR',
              'Pin' => '2',
              'Port' => '11'
            },
    'G15' => {
              'HwConnector' => 'PORT_11_03',
              'HwPadNr' => 'G15',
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
                                        'ERAY0_TXDA' => '4'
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
              'PadType' => 'MPR',
              'Pin' => '3',
              'Port' => '11'
            },
    'J15' => {
              'HwConnector' => 'PORT_11_04',
              'HwPadNr' => 'J15',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'ETH' => 'ETH_RXCLKB',
                           'GTM' => 'GTM_TIN121'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SCLK' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ETH' => {
                                       'ETH_TXER' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT121' => '1'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '4',
              'Port' => '11'
            },
    'J13' => {
              'HwConnector' => 'PORT_11_05',
              'HwPadNr' => 'J13',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'ETH' => 'ETH_TXCLKA',
                           'GTM' => 'GTM_TIN122'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT122' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '5',
              'Port' => '11'
            },
    'J14' => {
              'HwConnector' => 'PORT_11_06',
              'HwPadNr' => 'J14',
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
                                        'ERAY0_TXENA' => '4',
                                        'ERAY0_TXENB' => '2'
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
              'PadType' => 'MPR',
              'Pin' => '6',
              'Port' => '11'
            },
    'K13' => {
              'HwConnector' => 'PORT_11_07',
              'HwPadNr' => 'K13',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'ETH' => 'ETH_RXD3',
                           'GTM' => 'GTM_TIN123'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT123' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '7',
              'Port' => '11'
            },
    'K12' => {
              'HwConnector' => 'PORT_11_08',
              'HwPadNr' => 'K12',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'ETH' => 'ETH_RXD2',
                           'GTM' => 'GTM_TIN124'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT124' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '8',
              'Port' => '11'
            },
    'F14' => {
              'HwConnector' => 'PORT_11_09',
              'HwPadNr' => 'F14',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'ERAY' => 'ERAY0_RXDA1',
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
    'G14' => {
              'HwConnector' => 'PORT_11_10',
              'HwPadNr' => 'G14',
              'Input' => {
                           'ASC' => 'ASC1_RXE',
                           'CAN' => 'CAN3_RXDD',
                           'DIO' => 'DIO_IN',
                           'ERAY' => 'ERAY0_RXDB1',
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
    'F13' => {
              'HwConnector' => 'PORT_11_11',
              'HwPadNr' => 'F13',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'ETH' => 'ETH_CRSDVA,ETH_RXDVA,ETH_CRSB',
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
                                        'ERAY0_TXENB' => '6'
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
    'G13' => {
              'HwConnector' => 'PORT_11_12',
              'HwPadNr' => 'G13',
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
                                        'ERAY0_TXDB' => '4'
                                      },
                            'GTM' => {
                                     'GTM_ECLK2' => '3',
                                     'GTM_TOUT101' => '1'
                                   },
                            'SCU' => {
                                       'SCU_EXTCLK1' => '6'
                                     }
                          },
              'PadType' => 'MPR',
              'Pin' => '12',
              'Port' => '11'
            },
    'K11' => {
              'HwConnector' => 'PORT_11_13',
              'HwPadNr' => 'K11',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'ETH' => 'ETH_RXERA',
                           'GTM' => 'GTM_TIN125',
                           'I2C' => 'I2C1_SDAA'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT125' => '1'
                                   },
                            'I2C' => {
                                       'I2C1_SDA' => '6'
                                     }
                          },
              'PadType' => 'LP',
              'Pin' => '13',
              'Port' => '11'
            },
    'J12' => {
              'HwConnector' => 'PORT_11_14',
              'HwPadNr' => 'J12',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'ETH' => 'ETH_CRSDVB,ETH_RXDVB,ETH_CRSA',
                           'GTM' => 'GTM_TIN126',
                           'I2C' => 'I2C1_SCLA'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT126' => '1'
                                   },
                            'I2C' => {
                                       'I2C1_SCL' => '6'
                                     }
                          },
              'PadType' => 'LP',
              'Pin' => '14',
              'Port' => '11'
            },
    'J11' => {
              'HwConnector' => 'PORT_11_15',
              'HwPadNr' => 'J11',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'ETH' => 'ETH_COL',
                           'GTM' => 'GTM_TIN127'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT127' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '15',
              'Port' => '11'
            },
    'K17' => {
              'HwConnector' => 'PORT_12_00',
              'HwPadNr' => 'K17',
              'Input' => {
                           'CAN' => 'CAN0_RXDC',
                           'DIO' => 'DIO_IN',
                           'ETH' => 'ETH_RXCLKC',
                           'GTM' => 'GTM_TIN128'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ETH' => {
                                       'ETH_MDC' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT128' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '0',
              'Port' => '12'
            },
    'K16' => {
              'HwConnector' => 'PORT_12_01',
              'HwPadNr' => 'K16',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN129'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SLSO' => '2'
                                     },
                            'CAN' => {
                                       'CAN0_TXD' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT129' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '1',
              'Port' => '12'
            },
    'G17' => {
              'HwConnector' => 'PORT_13_00',
              'HwPadNr' => 'G17',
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
    'F17' => {
              'HwConnector' => 'PORT_13_01',
              'HwPadNr' => 'F17',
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
    'G16' => {
              'HwConnector' => 'PORT_13_02',
              'HwPadNr' => 'G16',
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
    'F16' => {
              'HwConnector' => 'PORT_13_03',
              'HwPadNr' => 'F16',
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
    'B16' => {
              'HwConnector' => 'PORT_13_04',
              'HwPadNr' => 'B16',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN253',
                           'PSI' => 'PSI5_RX4A'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT253' => '1'
                                   },
                            'MSC' => {
                                       'MSC2_EN0' => '4',
                                       'MSC2_END2' => '2',
                                       'MSC2_FCLN' => '5',
                                       'MSC2_FCLND' => '6'
                                     }
                          },
              'PadType' => 'LVDSM_N,MP',
              'Pin' => '4',
              'Port' => '13'
            },
    'A16' => {
              'HwConnector' => 'PORT_13_05',
              'HwPadNr' => 'A16',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN254'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT254' => '1'
                                   },
                            'MSC' => {
                                       'MSC2_FCLP' => '5'
                                     }
                          },
              'PadType' => 'LVDSM_P,MP',
              'Pin' => '5',
              'Port' => '13'
            },
    'B15' => {
              'HwConnector' => 'PORT_13_06',
              'HwPadNr' => 'B15',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN255'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT255' => '1'
                                   },
                            'MSC' => {
                                       'MSC2_SON' => '5',
                                       'MSC2_SOND' => '6'
                                     }
                          },
              'PadType' => 'LVDSM_N,MP',
              'Pin' => '6',
              'Port' => '13'
            },
    'A15' => {
              'HwConnector' => 'PORT_13_07',
              'HwPadNr' => 'A15',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN256'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT256' => '1'
                                   },
                            'MSC' => {
                                       'MSC2_SOP' => '5'
                                     }
                          },
              'PadType' => 'LVDSM_P,MP',
              'Pin' => '7',
              'Port' => '13'
            },
    'A14' => {
              'HwConnector' => 'PORT_13_09',
              'HwPadNr' => 'A14',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN248',
                           'I2C' => 'I2C1_SCLB'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_TX' => '2'
                                     },
                            'CAN' => {
                                       'CANR1_TXD' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT248' => '1'
                                   },
                            'I2C' => {
                                       'I2C1_SCL' => '6'
                                     },
                            'SPI' => {
                                     'SPI5_SLSO5' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '9',
              'Port' => '13'
            },
    'B13' => {
              'HwConnector' => 'PORT_13_10',
              'HwPadNr' => 'B13',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN251',
                           'PSI' => 'PSI5_RX3A'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC0_TX' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT251' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '10',
              'Port' => '13'
            },
    'A13' => {
              'HwConnector' => 'PORT_13_11',
              'HwPadNr' => 'A13',
              'Input' => {
                           'ASC' => 'ASC0_RXE',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN250'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT250' => '1'
                                   },
                            'PSI' => {
                                       'PSI5_TX3' => '5'
                                     }
                          },
              'PadType' => 'LP',
              'Pin' => '11',
              'Port' => '13'
            },
    'B12' => {
              'HwConnector' => 'PORT_13_12',
              'HwPadNr' => 'B12',
              'Input' => {
                           'ASC' => 'ASC3_RXH',
                           'CAN' => 'CANR1_RXDB',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN249',
                           'I2C' => 'I2C1_SDAB'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT249' => '1'
                                   },
                            'I2C' => {
                                       'I2C1_SDA' => '6'
                                     }
                          },
              'PadType' => 'LP',
              'Pin' => '12',
              'Port' => '13'
            },
    'A12' => {
              'HwConnector' => 'PORT_13_13',
              'HwPadNr' => 'A12',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN262',
                           'MSC' => 'MSC2_INJ0',
                           'PSI' => 'PSI5_RX3B'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT262' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '13',
              'Port' => '13'
            },
    'B11' => {
              'HwConnector' => 'PORT_13_14',
              'HwPadNr' => 'B11',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN252'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT252' => '1'
                                   },
                            'SPI' => {
                                     'SPI5_SLSO4' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '14',
              'Port' => '13'
            },
    'A11' => {
              'HwConnector' => 'PORT_13_15',
              'HwPadNr' => 'A11',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN264'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT264' => '1'
                                   },
                            'PSI' => {
                                       'PSI5_TX3' => '4'
                                     }
                          },
              'PadType' => 'LP',
              'Pin' => '15',
              'Port' => '13'
            },
    'G21' => {
              'HwConnector' => 'PORT_14_00',
              'HwPadNr' => 'G21',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN80',
                           'SENT' => 'SENT_SENT12D'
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
                                        'ERAY0_TXDA' => '3',
                                        'ERAY0_TXDB' => '4'
                                      },
                            'GTM' => {
                                     'GTM_TOUT80' => '1'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '0',
              'Port' => '14'
            },
    'F20' => {
              'HwConnector' => 'PORT_14_01',
              'HwPadNr' => 'F20',
              'Input' => {
                           'ASC' => 'ASC0_RXA',
                           'CAN' => 'CAN1_RXDB',
                           'DIO' => 'DIO_IN',
                           'ERAY' => 'ERAY0_RXDA3,ERAY0_RXDB3',
                           'GTM' => 'GTM_TIN81',
                           'SCU' => 'SCU_REQ15,SCU_EVRWUPA',
                           'SENT' => 'SENT_SENT13D'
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
    'K18' => {
              'HwConnector' => 'PORT_14_02',
              'HwPadNr' => 'K18',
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
    'G19' => {
              'HwConnector' => 'PORT_14_03',
              'HwPadNr' => 'G19',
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
    'G20' => {
              'HwConnector' => 'PORT_14_04',
              'HwPadNr' => 'G20',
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
    'F19' => {
              'HwConnector' => 'PORT_14_05',
              'HwPadNr' => 'F19',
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
                                        'ERAY0_TXDB' => '6',
                                        'ERAY1_TXDB' => '7'
                                      },
                            'GTM' => {
                                     'GTM_TOUT85' => '1'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '5',
              'Port' => '14'
            },
    'G18' => {
              'HwConnector' => 'PORT_14_06',
              'HwPadNr' => 'G18',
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
                                        'ERAY0_TXENB' => '6',
                                        'ERAY1_TXENB' => '7'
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
    'J18' => {
              'HwConnector' => 'PORT_14_07',
              'HwPadNr' => 'J18',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'ERAY' => 'ERAY0_RXDB0,ERAY1_RXDB0',
                           'GTM' => 'GTM_TIN87'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC0_RTS' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT87' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_SLSO4' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '7',
              'Port' => '14'
            },
    'F18' => {
              'HwConnector' => 'PORT_14_08',
              'HwPadNr' => 'F18',
              'Input' => {
                           'ASC' => 'ASC1_RXD',
                           'CAN' => 'CAN2_RXDD',
                           'DIO' => 'DIO_IN',
                           'ERAY' => 'ERAY0_RXDA0,ERAY1_RXDA0',
                           'GTM' => 'GTM_TIN88'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT88' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '8',
              'Port' => '14'
            },
    'J17' => {
              'HwConnector' => 'PORT_14_09',
              'HwPadNr' => 'J17',
              'Input' => {
                           'ASC' => 'ASC0_CTSA',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN89'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY0_TXENA' => '6',
                                        'ERAY0_TXENB' => '5',
                                        'ERAY1_TXENA' => '7'
                                      },
                            'GTM' => {
                                     'GTM_TOUT89' => '1'
                                   },
                            'MSC' => {
                                       'MSC0_EN1' => '3',
                                       'MSC0_END3' => '2'
                                     }
                          },
              'PadType' => 'MP+',
              'Pin' => '9',
              'Port' => '14'
            },
    'J16' => {
              'HwConnector' => 'PORT_14_10',
              'HwPadNr' => 'J16',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN90'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_TX' => '4'
                                     },
                            'CAN' => {
                                       'CAN2_TXD' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'ERAY' => {
                                        'ERAY0_TXDA' => '6',
                                        'ERAY1_TXDA' => '7'
                                      },
                            'GTM' => {
                                     'GTM_TOUT90' => '1'
                                   },
                            'MSC' => {
                                       'MSC0_EN0' => '3',
                                       'MSC0_END2' => '2'
                                     }
                          },
              'PadType' => 'MP+',
              'Pin' => '10',
              'Port' => '14'
            },
    'A20' => {
              'HwConnector' => 'PORT_14_11',
              'HwPadNr' => 'A20',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN258'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT258' => '1'
                                   },
                            'MSC' => {
                                       'MSC2_EN2' => '4',
                                       'MSC2_END0' => '2',
                                       'MSC2_SOP' => '5'
                                     },
                            'PSI' => {
                                       'PSI5_TX4' => '3'
                                     }
                          },
              'PadType' => 'LP',
              'Pin' => '11',
              'Port' => '14'
            },
    'B19' => {
              'HwConnector' => 'PORT_14_12',
              'HwPadNr' => 'B19',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN261',
                           'MSC' => 'MSC2_SDI0'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT261' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '12',
              'Port' => '14'
            },
    'A19' => {
              'HwConnector' => 'PORT_14_13',
              'HwPadNr' => 'A19',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN260'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT260' => '1'
                                   },
                            'MSC' => {
                                       'MSC2_EN1' => '4',
                                       'MSC2_END3' => '2'
                                     }
                          },
              'PadType' => 'MP+',
              'Pin' => '13',
              'Port' => '14'
            },
    'B18' => {
              'HwConnector' => 'PORT_14_14',
              'HwPadNr' => 'B18',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN259'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT259' => '1'
                                   },
                            'MSC' => {
                                       'MSC2_EN0' => '4',
                                       'MSC2_END2' => '2'
                                     }
                          },
              'PadType' => 'MP+',
              'Pin' => '14',
              'Port' => '14'
            },
    'A18' => {
              'HwConnector' => 'PORT_14_15',
              'HwPadNr' => 'A18',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN263',
                           'MSC' => 'MSC2_INJ1'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC1_TX' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT263' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '15',
              'Port' => '14'
            },
    'G25' => {
              'HwConnector' => 'PORT_15_00',
              'HwPadNr' => 'G25',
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
    'F23' => {
              'HwConnector' => 'PORT_15_01',
              'HwPadNr' => 'F23',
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
    'H24' => {
              'HwConnector' => 'PORT_15_02',
              'HwPadNr' => 'H24',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN73',
                           'SENT' => 'SENT_SENT10D',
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
    'G22' => {
              'HwConnector' => 'PORT_15_03',
              'HwPadNr' => 'G22',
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
    'F22' => {
              'HwConnector' => 'PORT_15_04',
              'HwPadNr' => 'F22',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN75',
                           'I2C' => 'I2C0_SCLC',
                           'SCU' => 'SCU_REQ0',
                           'SENT' => 'SENT_SENT11D',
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
    'K19' => {
              'HwConnector' => 'PORT_15_05',
              'HwPadNr' => 'K19',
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
    'F21' => {
              'HwConnector' => 'PORT_15_06',
              'HwPadNr' => 'F21',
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
                                     'SPI2_SCLK' => '5',
                                     'SPI5_SLSO3' => '4'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '6',
              'Port' => '15'
            },
    'J20' => {
              'HwConnector' => 'PORT_15_07',
              'HwPadNr' => 'J20',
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
    'J19' => {
              'HwConnector' => 'PORT_15_08',
              'HwPadNr' => 'J19',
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
    'B24' => {
              'HwConnector' => 'PORT_15_10',
              'HwPadNr' => 'B24',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN242',
                           'SPI' => 'SPI5_MRSTA'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT242' => '1'
                                   },
                            'SPI' => {
                                     'SPI5_MRST' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '10',
              'Port' => '15'
            },
    'A24' => {
              'HwConnector' => 'PORT_15_11',
              'HwPadNr' => 'A24',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN243',
                           'SPI' => 'SPI5_SLSIA'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT243' => '1'
                                   },
                            'SPI' => {
                                     'SPI5_SLSO2' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '11',
              'Port' => '15'
            },
    'B23' => {
              'HwConnector' => 'PORT_15_12',
              'HwPadNr' => 'B23',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN244'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT244' => '1'
                                   },
                            'SPI' => {
                                     'SPI5_SLSO1' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '12',
              'Port' => '15'
            },
    'A23' => {
              'HwConnector' => 'PORT_15_13',
              'HwPadNr' => 'A23',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN245'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT245' => '1'
                                   },
                            'SPI' => {
                                     'SPI5_SLSO0' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '13',
              'Port' => '15'
            },
    'B22' => {
              'HwConnector' => 'PORT_15_14',
              'HwPadNr' => 'B22',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN246',
                           'SPI' => 'SPI5_MTSRA'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT246' => '1'
                                   },
                            'SPI' => {
                                     'SPI5_MTSR' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '14',
              'Port' => '15'
            },
    'A22' => {
              'HwConnector' => 'PORT_15_15',
              'HwPadNr' => 'A22',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN247',
                           'SPI' => 'SPI5_SCLKA'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT247' => '1'
                                   },
                            'SPI' => {
                                     'SPI5_SCLK' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '15',
              'Port' => '15'
            },
    'N25' => {
              'HwConnector' => 'PORT_20_00',
              'HwPadNr' => 'N25',
              'Input' => {
                           'CAN' => 'CAN3_RXDC,CANR1_RXDC',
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
    'M24' => {
              'HwConnector' => 'PORT_20_01',
              'HwPadNr' => 'M24',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN60'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT60' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '1',
              'Port' => '20'
            },
    'N24' => {
              'HwConnector' => 'PORT_20_02',
              'HwPadNr' => 'N24',
              'Input' => {
                           'DIO' => 'DIO_IN'
                         },
              'Output' => {},
              'PadType' => 'LP',
              'Pin' => '2',
              'Port' => '20'
            },
    'M25' => {
              'HwConnector' => 'PORT_20_03',
              'HwPadNr' => 'M25',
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
                                       'CAN3_TXD' => '5',
                                       'CANR1_TXD' => '6'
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
    'L22' => {
              'HwConnector' => 'PORT_20_06',
              'HwPadNr' => 'L22',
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
                            'SCU' => {
                                       'SCU_WDT2LCK' => '6'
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
    'L24' => {
              'HwConnector' => 'PORT_20_07',
              'HwPadNr' => 'L24',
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
    'L25' => {
              'HwConnector' => 'PORT_20_08',
              'HwPadNr' => 'L25',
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
    'K22' => {
              'HwConnector' => 'PORT_20_09',
              'HwPadNr' => 'K22',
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
    'K24' => {
              'HwConnector' => 'PORT_20_10',
              'HwPadNr' => 'K24',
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
    'K25' => {
              'HwConnector' => 'PORT_20_11',
              'HwPadNr' => 'K25',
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
    'J24' => {
              'HwConnector' => 'PORT_20_12',
              'HwPadNr' => 'J24',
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
    'J25' => {
              'HwConnector' => 'PORT_20_13',
              'HwPadNr' => 'J25',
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
    'H25' => {
              'HwConnector' => 'PORT_20_14',
              'HwPadNr' => 'H25',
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
    'R22' => {
              'HwConnector' => 'PORT_21_00',
              'HwPadNr' => 'R22',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'EBU' => 'EBU_HOLD',
                           'GTM' => 'GTM_TIN51',
                           'SPI' => 'SPI4_MRSTDN'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'EBU' => {
                                       'EBU_BAABA0' => '7'
                                     },
                            'ETH' => {
                                       'ETH_MDC' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT51' => '1'
                                   }
                          },
              'PadType' => 'LVDSH_N,F',
              'Pin' => '0',
              'Port' => '21'
            },
    'P22' => {
              'HwConnector' => 'PORT_21_01',
              'HwPadNr' => 'P22',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'EBU' => 'EBU_WAIT',
                           'ETH' => 'ETH_MDIOB',
                           'GTM' => 'GTM_TIN52',
                           'SPI' => 'SPI4_MRSTDP'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'EBU' => {
                                       'EBU_BREQBA1' => '7'
                                     },
                            'ETH' => {
                                       'ETH_MDIO' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT52' => '1'
                                   }
                          },
              'PadType' => 'LVDSH_P,F',
              'Pin' => '1',
              'Port' => '21'
            },
    'R24' => {
              'HwConnector' => 'PORT_21_02',
              'HwPadNr' => 'R24',
              'Input' => {
                           'ASC' => 'ASC3_RX3GN',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN53',
                           'HSCT' => 'HSCT_RXDN',
                           'SCU' => 'SCU_EMGSTOPB',
                           'SPI' => 'SPI2_MRSTCN,SPI4_MRSTCN'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SLSO' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'EBU' => {
                                       'EBU_SDRAMA8' => '6'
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
    'P24' => {
              'HwConnector' => 'PORT_21_03',
              'HwPadNr' => 'P24',
              'Input' => {
                           'ASC' => 'ASC3_RX3GP',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN54',
                           'HSCT' => 'HSCT_RXDP',
                           'SPI' => 'SPI2_MRSTCP,SPI4_MRSTCP'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'EBU' => {
                                       'EBU_SDRAMA9' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT54' => '1'
                                   }
                          },
              'PadType' => 'LVDSH_P,F',
              'Pin' => '3',
              'Port' => '21'
            },
    'R25' => {
              'HwConnector' => 'PORT_21_04',
              'HwPadNr' => 'R25',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN55'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'EBU' => {
                                       'EBU_SDRAMA10' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT55' => '1'
                                   }
                          },
              'PadType' => 'LVDSH_N,F',
              'Pin' => '4',
              'Port' => '21'
            },
    'P25' => {
              'HwConnector' => 'PORT_21_05',
              'HwPadNr' => 'P25',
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
                            'EBU' => {
                                       'EBU_SDRAMA11' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT56' => '1'
                                   }
                          },
              'PadType' => 'LVDSH_P,F',
              'Pin' => '5',
              'Port' => '21'
            },
    'N22' => {
              'HwConnector' => 'PORT_21_06',
              'HwPadNr' => 'N22',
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
                            'EBU' => {
                                       'EBU_SDRAMA12' => '6'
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
    'N21' => {
              'HwConnector' => 'PORT_21_07',
              'HwPadNr' => 'N21',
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
                            'EBU' => {
                                       'EBU_SDRAMA13' => '6'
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
    'W25' => {
              'HwConnector' => 'PORT_22_00',
              'HwPadNr' => 'W25',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN47',
                           'SPI' => 'SPI4_MTSRB'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_TXN' => '2'
                                     },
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
                                     'SPI4_MTSR' => '3',
                                     'SPI4_SCLKN' => '4'
                                   }
                          },
              'PadType' => 'LVDSM_N,MP',
              'Pin' => '0',
              'Port' => '22'
            },
    'W24' => {
              'HwConnector' => 'PORT_22_01',
              'HwPadNr' => 'W24',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN48',
                           'SPI' => 'SPI4_MRSTB'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_TXP' => '2'
                                     },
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
                                     'SPI4_MRST' => '3',
                                     'SPI4_SCLKP' => '4'
                                   }
                          },
              'PadType' => 'LVDSM_P,MP',
              'Pin' => '1',
              'Port' => '22'
            },
    'Y25' => {
              'HwConnector' => 'PORT_22_02',
              'HwPadNr' => 'Y25',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN49',
                           'SPI' => 'SPI4_SLSIB'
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
                                     'SPI4_MTSRN' => '4',
                                     'SPI4_SLSO3' => '3'
                                   }
                          },
              'PadType' => 'LVDSM_N,MP',
              'Pin' => '2',
              'Port' => '22'
            },
    'Y24' => {
              'HwConnector' => 'PORT_22_03',
              'HwPadNr' => 'Y24',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN50',
                           'SPI' => 'SPI4_SCLKB'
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
                                     'SPI4_MTSRP' => '4',
                                     'SPI4_SCLK' => '3'
                                   }
                          },
              'PadType' => 'LVDSM_P,MP',
              'Pin' => '3',
              'Port' => '22'
            },
    'W21' => {
              'HwConnector' => 'PORT_22_04',
              'HwPadNr' => 'W21',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN130'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT130' => '1'
                                   },
                            'PSI' => {
                                       'PSI5_TX4' => '5'
                                     },
                            'SPI' => {
                                     'SPI0_SLSO12' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '4',
              'Port' => '22'
            },
    'W22' => {
              'HwConnector' => 'PORT_22_05',
              'HwPadNr' => 'W22',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN131',
                           'PSI' => 'PSI5_RX4B',
                           'SPI' => 'SPI0_MTSRC'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT131' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_MTSR' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '5',
              'Port' => '22'
            },
    'V21' => {
              'HwConnector' => 'PORT_22_06',
              'HwPadNr' => 'V21',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN132',
                           'SPI' => 'SPI0_MRSTC'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT132' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_MRST' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '6',
              'Port' => '22'
            },
    'V22' => {
              'HwConnector' => 'PORT_22_07',
              'HwPadNr' => 'V22',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN133',
                           'SPI' => 'SPI0_SCLKC'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT133' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_SCLK' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '7',
              'Port' => '22'
            },
    'U21' => {
              'HwConnector' => 'PORT_22_08',
              'HwPadNr' => 'U21',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN134',
                           'SPI' => 'SPI0_SCLKB'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT134' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_SCLK' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '8',
              'Port' => '22'
            },
    'U22' => {
              'HwConnector' => 'PORT_22_09',
              'HwPadNr' => 'U22',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN135',
                           'SPI' => 'SPI0_MRSTB'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT135' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_MRST' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '9',
              'Port' => '22'
            },
    'T21' => {
              'HwConnector' => 'PORT_22_10',
              'HwPadNr' => 'T21',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN136',
                           'SPI' => 'SPI0_MTSRB'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT136' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_MTSR' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '10',
              'Port' => '22'
            },
    'T22' => {
              'HwConnector' => 'PORT_22_11',
              'HwPadNr' => 'T22',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN137'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT137' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_SLSO10' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '11',
              'Port' => '22'
            },
    'AC25' => {
              'HwConnector' => 'PORT_23_00',
              'HwPadNr' => 'AC25',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN41'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT41' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '0',
              'Port' => '23'
            },
    'AB24' => {
              'HwConnector' => 'PORT_23_01',
              'HwPadNr' => 'AB24',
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
                                     'SPI4_SLSO6' => '3'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '1',
              'Port' => '23'
            },
    'AB25' => {
              'HwConnector' => 'PORT_23_02',
              'HwPadNr' => 'AB25',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN43'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT43' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '2',
              'Port' => '23'
            },
    'AA24' => {
              'HwConnector' => 'PORT_23_03',
              'HwPadNr' => 'AA24',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN44',
                           'MSC' => 'MSC1_INJ0'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT44' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '3',
              'Port' => '23'
            },
    'AA25' => {
              'HwConnector' => 'PORT_23_04',
              'HwPadNr' => 'AA25',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN45'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT45' => '1'
                                   },
                            'MSC' => {
                                       'MSC1_EN0' => '5',
                                       'MSC1_END2' => '4'
                                     },
                            'SPI' => {
                                     'SPI4_SLSO5' => '3'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '4',
              'Port' => '23'
            },
    'AA22' => {
              'HwConnector' => 'PORT_23_05',
              'HwPadNr' => 'AA22',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN46'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT46' => '1'
                                   },
                            'MSC' => {
                                       'MSC1_EN1' => '5',
                                       'MSC1_END3' => '4'
                                     },
                            'SPI' => {
                                     'SPI4_SLSO4' => '3'
                                   }
                          },
              'PadType' => 'MP+',
              'Pin' => '5',
              'Port' => '23'
            },
    'Y22' => {
              'HwConnector' => 'PORT_23_06',
              'HwPadNr' => 'Y22',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN138'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT138' => '1'
                                   },
                            'SPI' => {
                                     'SPI0_SLSO11' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '6',
              'Port' => '23'
            },
    'Y21' => {
              'HwConnector' => 'PORT_23_07',
              'HwPadNr' => 'Y21',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN139'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT139' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '7',
              'Port' => '23'
            },
    'U29' => {
              'HwConnector' => 'PORT_24_00',
              'HwPadNr' => 'U29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN222'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT222' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '0',
              'Port' => '24'
            },
    'U30' => {
              'HwConnector' => 'PORT_24_01',
              'HwPadNr' => 'U30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN223'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT223' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '1',
              'Port' => '24'
            },
    'T29' => {
              'HwConnector' => 'PORT_24_02',
              'HwPadNr' => 'T29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN224'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT224' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '2',
              'Port' => '24'
            },
    'T30' => {
              'HwConnector' => 'PORT_24_03',
              'HwPadNr' => 'T30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN225'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT225' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '3',
              'Port' => '24'
            },
    'R29' => {
              'HwConnector' => 'PORT_24_04',
              'HwPadNr' => 'R29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN226'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT226' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '4',
              'Port' => '24'
            },
    'R30' => {
              'HwConnector' => 'PORT_24_05',
              'HwPadNr' => 'R30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN227'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT227' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '5',
              'Port' => '24'
            },
    'P29' => {
              'HwConnector' => 'PORT_24_06',
              'HwPadNr' => 'P29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN228'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT228' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '6',
              'Port' => '24'
            },
    'P30' => {
              'HwConnector' => 'PORT_24_07',
              'HwPadNr' => 'P30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN229'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT229' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '7',
              'Port' => '24'
            },
    'N29' => {
              'HwConnector' => 'PORT_24_08',
              'HwPadNr' => 'N29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN230'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT230' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '8',
              'Port' => '24'
            },
    'N30' => {
              'HwConnector' => 'PORT_24_09',
              'HwPadNr' => 'N30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN231'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT231' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '9',
              'Port' => '24'
            },
    'M29' => {
              'HwConnector' => 'PORT_24_10',
              'HwPadNr' => 'M29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN232'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT232' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '10',
              'Port' => '24'
            },
    'M30' => {
              'HwConnector' => 'PORT_24_11',
              'HwPadNr' => 'M30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN233'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT233' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '11',
              'Port' => '24'
            },
    'L29' => {
              'HwConnector' => 'PORT_24_12',
              'HwPadNr' => 'L29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN234'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT234' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '12',
              'Port' => '24'
            },
    'L30' => {
              'HwConnector' => 'PORT_24_13',
              'HwPadNr' => 'L30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN235'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT235' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '13',
              'Port' => '24'
            },
    'K29' => {
              'HwConnector' => 'PORT_24_14',
              'HwPadNr' => 'K29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN236'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT236' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '14',
              'Port' => '24'
            },
    'K30' => {
              'HwConnector' => 'PORT_24_15',
              'HwPadNr' => 'K30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN237'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT237' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '15',
              'Port' => '24'
            },
    'AG30' => {
              'HwConnector' => 'PORT_25_00',
              'HwPadNr' => 'AG30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'EBU' => 'EBU_SDCLKI',
                           'GTM' => 'GTM_TIN206'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT206' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '0',
              'Port' => '25'
            },
    'AF30' => {
              'HwConnector' => 'PORT_25_01',
              'HwPadNr' => 'AF30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN207'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT207' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '1',
              'Port' => '25'
            },
    'AF29' => {
              'HwConnector' => 'PORT_25_02',
              'HwPadNr' => 'AF29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN208'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT208' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '2',
              'Port' => '25'
            },
    'AE30' => {
              'HwConnector' => 'PORT_25_03',
              'HwPadNr' => 'AE30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'EBU' => 'EBU_HOLDA',
                           'GTM' => 'GTM_TIN209'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'EBU' => {
                                       'EBU_BAABA0' => '7'
                                     },
                            'GTM' => {
                                     'GTM_TOUT209' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '3',
              'Port' => '25'
            },
    'AE29' => {
              'HwConnector' => 'PORT_25_04',
              'HwPadNr' => 'AE29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN210'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT210' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '4',
              'Port' => '25'
            },
    'AD30' => {
              'HwConnector' => 'PORT_25_05',
              'HwPadNr' => 'AD30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN211'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT211' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '5',
              'Port' => '25'
            },
    'W29' => {
              'HwConnector' => 'PORT_25_06',
              'HwPadNr' => 'W29',
              'Input' => {
                           'DIO' => 'DIO_IN'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT212' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '6',
              'Port' => '25'
            },
    'AD29' => {
              'HwConnector' => 'PORT_25_07',
              'HwPadNr' => 'AD29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN213'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT213' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '7',
              'Port' => '25'
            },
    'AC29' => {
              'HwConnector' => 'PORT_25_08',
              'HwPadNr' => 'AC29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN214'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'EBU' => {
                                       'EBU_A23' => '5',
                                       'EBU_SDRAMA0' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT214' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '8',
              'Port' => '25'
            },
    'AC30' => {
              'HwConnector' => 'PORT_25_09',
              'HwPadNr' => 'AC30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN215'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'EBU' => {
                                       'EBU_A22' => '5',
                                       'EBU_SDRAMA1' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT215' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '9',
              'Port' => '25'
            },
    'AB29' => {
              'HwConnector' => 'PORT_25_10',
              'HwPadNr' => 'AB29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN216'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'EBU' => {
                                       'EBU_A21' => '5',
                                       'EBU_SDRAMA2' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT216' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '10',
              'Port' => '25'
            },
    'AB30' => {
              'HwConnector' => 'PORT_25_11',
              'HwPadNr' => 'AB30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN217'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'EBU' => {
                                       'EBU_A20' => '5',
                                       'EBU_SDRAMA3' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT217' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '11',
              'Port' => '25'
            },
    'AA29' => {
              'HwConnector' => 'PORT_25_12',
              'HwPadNr' => 'AA29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN218'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'EBU' => {
                                       'EBU_SDRAMA4' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT218' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '12',
              'Port' => '25'
            },
    'AA30' => {
              'HwConnector' => 'PORT_25_13',
              'HwPadNr' => 'AA30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN219'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'EBU' => {
                                       'EBU_SDRAMA5' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT219' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '13',
              'Port' => '25'
            },
    'Y29' => {
              'HwConnector' => 'PORT_25_14',
              'HwPadNr' => 'Y29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN220'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'EBU' => {
                                       'EBU_SDRAMA6' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT220' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '14',
              'Port' => '25'
            },
    'Y30' => {
              'HwConnector' => 'PORT_25_15',
              'HwPadNr' => 'Y30',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN221'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'EBU' => {
                                       'EBU_SDRAMA7' => '6'
                                     },
                            'GTM' => {
                                     'GTM_TOUT221' => '1'
                                   }
                          },
              'PadType' => 'A2',
              'Pin' => '15',
              'Port' => '25'
            },
    'AG29' => {
              'HwConnector' => 'PORT_26_00',
              'HwPadNr' => 'AG29',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'EBU' => 'EBU_BFCLKI',
                           'GTM' => 'GTM_TIN212'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT212' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '0',
              'Port' => '26'
            },
    'AJ21' => {
              'HwConnector' => 'PORT_30_00',
              'HwPadNr' => 'AJ21',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN190'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT190' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '0',
              'Port' => '30'
            },
    'AK21' => {
              'HwConnector' => 'PORT_30_01',
              'HwPadNr' => 'AK21',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN191'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT191' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '1',
              'Port' => '30'
            },
    'AJ22' => {
              'HwConnector' => 'PORT_30_02',
              'HwPadNr' => 'AJ22',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN192'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT192' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '2',
              'Port' => '30'
            },
    'AK22' => {
              'HwConnector' => 'PORT_30_03',
              'HwPadNr' => 'AK22',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN193'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT193' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '3',
              'Port' => '30'
            },
    'AJ23' => {
              'HwConnector' => 'PORT_30_04',
              'HwPadNr' => 'AJ23',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN194'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT194' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '4',
              'Port' => '30'
            },
    'AK23' => {
              'HwConnector' => 'PORT_30_05',
              'HwPadNr' => 'AK23',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN195'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT195' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '5',
              'Port' => '30'
            },
    'AJ24' => {
              'HwConnector' => 'PORT_30_06',
              'HwPadNr' => 'AJ24',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN196'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT196' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '6',
              'Port' => '30'
            },
    'AK24' => {
              'HwConnector' => 'PORT_30_07',
              'HwPadNr' => 'AK24',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN197'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT197' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '7',
              'Port' => '30'
            },
    'AJ25' => {
              'HwConnector' => 'PORT_30_08',
              'HwPadNr' => 'AJ25',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN198'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT198' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '8',
              'Port' => '30'
            },
    'AK25' => {
              'HwConnector' => 'PORT_30_09',
              'HwPadNr' => 'AK25',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN199'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT199' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '9',
              'Port' => '30'
            },
    'AJ26' => {
              'HwConnector' => 'PORT_30_10',
              'HwPadNr' => 'AJ26',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN200'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT200' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '10',
              'Port' => '30'
            },
    'AK26' => {
              'HwConnector' => 'PORT_30_11',
              'HwPadNr' => 'AK26',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN201'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT201' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '11',
              'Port' => '30'
            },
    'AJ27' => {
              'HwConnector' => 'PORT_30_12',
              'HwPadNr' => 'AJ27',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN202'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT202' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '12',
              'Port' => '30'
            },
    'AK27' => {
              'HwConnector' => 'PORT_30_13',
              'HwPadNr' => 'AK27',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN203'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT203' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '13',
              'Port' => '30'
            },
    'AJ28' => {
              'HwConnector' => 'PORT_30_14',
              'HwPadNr' => 'AJ28',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN204'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT204' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '14',
              'Port' => '30'
            },
    'AK28' => {
              'HwConnector' => 'PORT_30_15',
              'HwPadNr' => 'AK28',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN205'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT205' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '15',
              'Port' => '30'
            },
    'AJ12' => {
              'HwConnector' => 'PORT_31_00',
              'HwPadNr' => 'AJ12',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN174'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT174' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '0',
              'Port' => '31'
            },
    'AK12' => {
              'HwConnector' => 'PORT_31_01',
              'HwPadNr' => 'AK12',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN175'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT175' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '1',
              'Port' => '31'
            },
    'AJ13' => {
              'HwConnector' => 'PORT_31_02',
              'HwPadNr' => 'AJ13',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN176'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT176' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '2',
              'Port' => '31'
            },
    'AK13' => {
              'HwConnector' => 'PORT_31_03',
              'HwPadNr' => 'AK13',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN177'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT177' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '3',
              'Port' => '31'
            },
    'AJ14' => {
              'HwConnector' => 'PORT_31_04',
              'HwPadNr' => 'AJ14',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN178'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT178' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '4',
              'Port' => '31'
            },
    'AK14' => {
              'HwConnector' => 'PORT_31_05',
              'HwPadNr' => 'AK14',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN179'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT179' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '5',
              'Port' => '31'
            },
    'AJ15' => {
              'HwConnector' => 'PORT_31_06',
              'HwPadNr' => 'AJ15',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN180'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT180' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '6',
              'Port' => '31'
            },
    'AK15' => {
              'HwConnector' => 'PORT_31_07',
              'HwPadNr' => 'AK15',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN181'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT181' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '7',
              'Port' => '31'
            },
    'AJ16' => {
              'HwConnector' => 'PORT_31_08',
              'HwPadNr' => 'AJ16',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN182'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT182' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '8',
              'Port' => '31'
            },
    'AK16' => {
              'HwConnector' => 'PORT_31_09',
              'HwPadNr' => 'AK16',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN183'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT183' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '9',
              'Port' => '31'
            },
    'AJ17' => {
              'HwConnector' => 'PORT_31_10',
              'HwPadNr' => 'AJ17',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN184'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT184' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '10',
              'Port' => '31'
            },
    'AK17' => {
              'HwConnector' => 'PORT_31_11',
              'HwPadNr' => 'AK17',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN185'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT185' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '11',
              'Port' => '31'
            },
    'AJ18' => {
              'HwConnector' => 'PORT_31_12',
              'HwPadNr' => 'AJ18',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN186'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT186' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '12',
              'Port' => '31'
            },
    'AK18' => {
              'HwConnector' => 'PORT_31_13',
              'HwPadNr' => 'AK18',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN187'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT187' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '13',
              'Port' => '31'
            },
    'AJ19' => {
              'HwConnector' => 'PORT_31_14',
              'HwPadNr' => 'AJ19',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN188'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT188' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '14',
              'Port' => '31'
            },
    'AK19' => {
              'HwConnector' => 'PORT_31_15',
              'HwPadNr' => 'AK19',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN189'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT189' => '1'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '15',
              'Port' => '31'
            },
    'AE22' => {
              'HwConnector' => 'PORT_32_00',
              'HwPadNr' => 'AE22',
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
    'AE23' => {
              'HwConnector' => 'PORT_32_02',
              'HwPadNr' => 'AE23',
              'Input' => {
                           'ASC' => 'ASC3_RXD',
                           'CAN' => 'CAN3_RXDB,CANR1_RXDD',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN38'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_TX' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT38' => '1'
                                   },
                            'SCU' => {
                                       'SCU_DCDCSYNC' => '6'
                                     }
                          },
              'PadType' => 'LP',
              'Pin' => '2',
              'Port' => '32'
            },
    'AE24' => {
              'HwConnector' => 'PORT_32_03',
              'HwPadNr' => 'AE24',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN39'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC3_SCLK' => '4',
                                       'ASC3_TX' => '2'
                                     },
                            'CAN' => {
                                       'CAN3_TXD' => '5',
                                       'CANR1_TXD' => '6'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT39' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '3',
              'Port' => '32'
            },
    'AD23' => {
              'HwConnector' => 'PORT_32_04',
              'HwPadNr' => 'AD23',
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
    'AA20' => {
              'HwConnector' => 'PORT_32_05',
              'HwPadNr' => 'AA20',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN140'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC2_TX' => '2'
                                     },
                            'CAN' => {
                                       'CAN2_TXD' => '6'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT140' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '5',
              'Port' => '32'
            },
    'AB20' => {
              'HwConnector' => 'PORT_32_06',
              'HwPadNr' => 'AB20',
              'Input' => {
                           'ASC' => 'ASC2_RXF',
                           'CAN' => 'CAN2_RXDC',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN141'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT141' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_SLSO12' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '6',
              'Port' => '32'
            },
    'AB21' => {
              'HwConnector' => 'PORT_32_07',
              'HwPadNr' => 'AB21',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN142'
                         },
              'Output' => {
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT142' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '7',
              'Port' => '32'
            },
    'AD15' => {
              'HwConnector' => 'PORT_33_00',
              'HwPadNr' => 'AD15',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC0_ITRE',
                           'GTM' => 'GTM_TIN22'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC2_BFL0' => '6'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT22' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '0',
              'Port' => '33'
            },
    'AE15' => {
              'HwConnector' => 'PORT_33_01',
              'HwPadNr' => 'AE15',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC2_CINB,DSADC1_ITRE',
                           'GTM' => 'GTM_TIN23',
                           'PSI' => 'PSI5_RX0C',
                           'SENT' => 'SENT_SENT9C'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC2_BFL1' => '6',
                                       'ADC_EMUX02' => '5'
                                     },
                            'ASC' => {
                                       'ASC3_SLSO' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC2_COUT' => '4'
                                       },
                            'GTM' => {
                                     'GTM_TOUT23' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_SCLK' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '1',
              'Port' => '33'
            },
    'AD16' => {
              'HwConnector' => 'PORT_33_02',
              'HwPadNr' => 'AD16',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC2_DINB,DSADC2_ITRE',
                           'GTM' => 'GTM_TIN24',
                           'SENT' => 'SENT_SENT8C'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC2_BFL2' => '6',
                                       'ADC_EMUX01' => '5'
                                     },
                            'ASC' => {
                                       'ASC3_SCLK' => '2'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT24' => '1'
                                   },
                            'PSI' => {
                                       'PSI5_TX0' => '4'
                                     },
                            'SPI' => {
                                     'SPI2_SLSO10' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '2',
              'Port' => '33'
            },
    'AE16' => {
              'HwConnector' => 'PORT_33_03',
              'HwPadNr' => 'AE16',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC1_CINB',
                           'GTM' => 'GTM_TIN25',
                           'PSI' => 'PSI5_RX1C',
                           'SENT' => 'SENT_SENT7C'
                         },
              'Output' => {
                            'ADC' => {
                                       'ADC2_BFL3' => '6',
                                       'ADC_EMUX00' => '5'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'DSADC' => {
                                         'DSADC1_COUT' => '4'
                                       },
                            'GTM' => {
                                     'GTM_TOUT25' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '3',
              'Port' => '33'
            },
    'AD17' => {
              'HwConnector' => 'PORT_33_04',
              'HwPadNr' => 'AD17',
              'Input' => {
                           'CCU' => 'CCU61_CTRAPC',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC1_DINB,DSADC0_ITRF',
                           'GTM' => 'GTM_TIN26',
                           'SENT' => 'SENT_SENT6C'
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
                                     },
                            'SPI' => {
                                     'SPI2_SLSO12' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '4',
              'Port' => '33'
            },
    'AE17' => {
              'HwConnector' => 'PORT_33_05',
              'HwPadNr' => 'AE17',
              'Input' => {
                           'ASC' => 'ASC2_CTSB',
                           'CCU' => 'CCU61_CCPOS2C',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC0_CINB,DSADC1_ITRF',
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
    'AD18' => {
              'HwConnector' => 'PORT_33_06',
              'HwPadNr' => 'AD18',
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
                                       'ADC1_BFL0' => '6',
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
                                     },
                            'SPI' => {
                                     'SPI2_SLSO11' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '6',
              'Port' => '33'
            },
    'AE18' => {
              'HwConnector' => 'PORT_33_07',
              'HwPadNr' => 'AE18',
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
                                       'ADC1_BFL1' => '6'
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
                                     'SPI4_SLSO7' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '7',
              'Port' => '33'
            },
    'AD19' => {
              'HwConnector' => 'PORT_33_08',
              'HwPadNr' => 'AD19',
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
                                     'SPI4_SLSO2' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '8',
              'Port' => '33'
            },
    'AE19' => {
              'HwConnector' => 'PORT_33_09',
              'HwPadNr' => 'AE19',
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
                                     'SPI4_SLSO1' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '9',
              'Port' => '33'
            },
    'AD20' => {
              'HwConnector' => 'PORT_33_10',
              'HwPadNr' => 'AD20',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN32',
                           'SPI' => 'SPI4_SLSIA,SPI3_HSICINB'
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
                                     'SPI4_SLSO0' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '10',
              'Port' => '33'
            },
    'AE20' => {
              'HwConnector' => 'PORT_33_11',
              'HwPadNr' => 'AE20',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN33',
                           'SPI' => 'SPI4_SCLKA'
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
                                     'SPI4_SCLK' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '11',
              'Port' => '33'
            },
    'AD21' => {
              'HwConnector' => 'PORT_33_12',
              'HwPadNr' => 'AD21',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN34',
                           'SPI' => 'SPI4_MTSRA'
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
                                     'SPI4_MTSR' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '12',
              'Port' => '33'
            },
    'AE21' => {
              'HwConnector' => 'PORT_33_13',
              'HwPadNr' => 'AE21',
              'Input' => {
                           'ASC' => 'ASC1_RXF',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC_SGNB',
                           'GTM' => 'GTM_TIN35',
                           'MSC' => 'MSC1_INJ1',
                           'SPI' => 'SPI4_MRSTA'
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
                                     'SPI4_MRST' => '3'
                                   }
                          },
              'PadType' => 'MP',
              'Pin' => '13',
              'Port' => '33'
            },
    'AA19' => {
              'HwConnector' => 'PORT_33_14',
              'HwPadNr' => 'AA19',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN143',
                           'SPI' => 'SPI2_SCLKD'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU60_CC62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT143' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_SCLK' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '14',
              'Port' => '33'
            },
    'AB19' => {
              'HwConnector' => 'PORT_33_15',
              'HwPadNr' => 'AB19',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN144'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU60_COUT62' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT144' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_SLSO11' => '3'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '15',
              'Port' => '33'
            },
    'AB16' => {
              'HwConnector' => 'PORT_34_01',
              'HwPadNr' => 'AB16',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN146'
                         },
              'Output' => {
                            'ASC' => {
                                       'ASC0_TX' => '2'
                                     },
                            'CAN' => {
                                       'CAN0_TXD' => '4',
                                       'CANR0_TXD' => '5'
                                     },
                            'CCU' => {
                                       'CCU60_COUT63' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT146' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '1',
              'Port' => '34'
            },
    'AA17' => {
              'HwConnector' => 'PORT_34_02',
              'HwPadNr' => 'AA17',
              'Input' => {
                           'ASC' => 'ASC0_RXD',
                           'CAN' => 'CAN0_RXDG,CANR0_RXDC',
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN147'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU60_CC60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT147' => '1'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '2',
              'Port' => '34'
            },
    'AB17' => {
              'HwConnector' => 'PORT_34_03',
              'HwPadNr' => 'AB17',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN148'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU60_COUT60' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT148' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_SLSO10' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '3',
              'Port' => '34'
            },
    'AA18' => {
              'HwConnector' => 'PORT_34_04',
              'HwPadNr' => 'AA18',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN149',
                           'SPI' => 'SPI2_MRSTD'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU60_CC61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT149' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_MRST' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '4',
              'Port' => '34'
            },
    'AB18' => {
              'HwConnector' => 'PORT_34_05',
              'HwPadNr' => 'AB18',
              'Input' => {
                           'DIO' => 'DIO_IN',
                           'GTM' => 'GTM_TIN150',
                           'SPI' => 'SPI2_MTSRD'
                         },
              'Output' => {
                            'CCU' => {
                                       'CCU60_COUT61' => '7'
                                     },
                            'DIO' => {
                                       'DIO_OUT' => 0
                                     },
                            'GTM' => {
                                     'GTM_TOUT150' => '1'
                                   },
                            'SPI' => {
                                     'SPI2_MTSR' => '4'
                                   }
                          },
              'PadType' => 'LP',
              'Pin' => '5',
              'Port' => '34'
            },
    'AD7' => {
              'HwConnector' => 'PORT_40_00',
              'HwPadNr' => 'AD7',
              'Input' => {
                           'ADC' => 'ADC3_CH0',
                           'CCU' => 'CCU60_CCPOS0D',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC2_DSPB',
                           'SENT' => 'SENT_SENT0A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '0',
              'Port' => '40'
            },
    'AD6' => {
              'HwConnector' => 'PORT_40_01',
              'HwPadNr' => 'AD6',
              'Input' => {
                           'ADC' => 'ADC3_CH1',
                           'CCU' => 'CCU60_CCPOS1B',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC2_DSNB',
                           'SENT' => 'SENT_SENT1A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '1',
              'Port' => '40'
            },
    'AC7' => {
              'HwConnector' => 'PORT_40_02',
              'HwPadNr' => 'AC7',
              'Input' => {
                           'ADC' => 'ADC3_CH2',
                           'CCU' => 'CCU60_CCPOS1D',
                           'DIO' => 'DIO_IN',
                           'SENT' => 'SENT_SENT2A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '2',
              'Port' => '40'
            },
    'AC6' => {
              'HwConnector' => 'PORT_40_03',
              'HwPadNr' => 'AC6',
              'Input' => {
                           'ADC' => 'ADC3_CH3',
                           'CCU' => 'CCU60_CCPOS2B',
                           'DIO' => 'DIO_IN',
                           'SENT' => 'SENT_SENT3A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '3',
              'Port' => '40'
            },
    'W9' => {
              'HwConnector' => 'PORT_40_04',
              'HwPadNr' => 'W9',
              'Input' => {
                           'ADC' => 'ADC4_CH0',
                           'CCU' => 'CCU60_CCPOS2D',
                           'DIO' => 'DIO_IN',
                           'SENT' => 'SENT_SENT4A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '4',
              'Port' => '40'
            },
    'Y6' => {
              'HwConnector' => 'PORT_40_05',
              'HwPadNr' => 'Y6',
              'Input' => {
                           'ADC' => 'ADC4_CH1',
                           'CCU' => 'CCU61_CCPOS0D',
                           'DIO' => 'DIO_IN',
                           'SENT' => 'SENT_SENT5A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '5',
              'Port' => '40'
            },
    'V9' => {
              'HwConnector' => 'PORT_40_06',
              'HwPadNr' => 'V9',
              'Input' => {
                           'ADC' => 'ADC4_CH4',
                           'CCU' => 'CCU61_CCPOS1B',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_DSPA',
                           'SENT' => 'SENT_SENT6A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '6',
              'Port' => '40'
            },
    'W7' => {
              'HwConnector' => 'PORT_40_07',
              'HwPadNr' => 'W7',
              'Input' => {
                           'ADC' => 'ADC4_CH5',
                           'CCU' => 'CCU61_CCPOS1D',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_DSNA',
                           'SENT' => 'SENT_SENT7A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '7',
              'Port' => '40'
            },
    'V10' => {
              'HwConnector' => 'PORT_40_08',
              'HwPadNr' => 'V10',
              'Input' => {
                           'ADC' => 'ADC4_CH6',
                           'CCU' => 'CCU61_CCPOS2B',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_DSPB',
                           'SENT' => 'SENT_SENT8A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '8',
              'Port' => '40'
            },
    'W6' => {
              'HwConnector' => 'PORT_40_09',
              'HwPadNr' => 'W6',
              'Input' => {
                           'ADC' => 'ADC4_CH7',
                           'CCU' => 'CCU61_CCPOS2D',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC3_DSNB',
                           'SENT' => 'SENT_SENT9A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '9',
              'Port' => '40'
            },
    'AA1' => {
              'HwConnector' => 'PORT_40_10',
              'HwPadNr' => 'AA1',
              'Input' => {
                           'ADC' => 'ADC10_CH3',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC8_DSNB',
                           'SENT' => 'SENT_SENT10A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '10',
              'Port' => '40'
            },
    'Y1' => {
              'HwConnector' => 'PORT_40_11',
              'HwPadNr' => 'Y1',
              'Input' => {
                           'ADC' => 'ADC10_CH4',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC8_DSPA',
                           'SENT' => 'SENT_SENT11A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '11',
              'Port' => '40'
            },
    'Y2' => {
              'HwConnector' => 'PORT_40_12',
              'HwPadNr' => 'Y2',
              'Input' => {
                           'ADC' => 'ADC10_CH5',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC8_DSNA',
                           'SENT' => 'SENT_SENT12A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '12',
              'Port' => '40'
            },
    'W1' => {
              'HwConnector' => 'PORT_40_13',
              'HwPadNr' => 'W1',
              'Input' => {
                           'ADC' => 'ADC10_CH6',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC9_DSPA',
                           'SENT' => 'SENT_SENT13A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '13',
              'Port' => '40'
            },
    'W2' => {
              'HwConnector' => 'PORT_40_14',
              'HwPadNr' => 'W2',
              'Input' => {
                           'ADC' => 'ADC10_CH7',
                           'DIO' => 'DIO_IN',
                           'DSADC' => 'DSADC9_DSNA',
                           'SENT' => 'SENT_SENT14A'
                         },
              'Output' => {},
              'PadType' => 'S',
              'Pin' => '14',
              'Port' => '40'
            },
);
####################################################################################################
# Initialize()
#
# Initialize reference hash describing the abilities of IfxDev4.
#
# \retval  Port structure
####################################################################################################
sub Initialize
{
    # Initialization of reference hashes
    return (\%machineReg_h, \%machineDesc_h, \%machineBaseAddress_h, \%machineExtIntReq_h);
}

1;
