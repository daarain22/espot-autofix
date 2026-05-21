#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#    __   __   ___  __
#   /_ / /  / /__  /    /__/
#  /__/ /__/ __ / /__  /  /
#
#  C O R E
#
####################################################################################################

####################################################################################################
# ST_DEV3PLUS_C1- Module Base Address
#
# This is an AUTO GENERATED FILE . Please Dont Edit!!!
#
# Author: Ranjith Kumar Venugopalan (RBEI/EBA2)
####################################################################################################

package rba_Reg_St_Dev3plus_C1;

use strict;

####################################################################################################
# Subroutine Name	: GetBaseAddress
#
# Description		: This routine will be called by rba_Reg_EcucProc.pm for getting base address
#					  info of ST_DEV3PLUS_C1 Controller Variant.
#
# Parameters		: None
####################################################################################################
sub GetBaseAddress
{
my $rba_Reg_BaseAddr_ph={
		'BaseAddr' =>
		 [
            {
              'AMU' => [
                         {
                           'AMU0' => '0xF40D0000'
                         },
                         {
                           'AMU1' => '0xF40D0100'
                         }
                       ]
            },
            {
              'BODY_CTU' => [
                              {
                                'BODY_CTU_0' => '0xF7C30000'
                              }
                            ]
            },
            {
              'CCCU' => [
                          {
                            'CCCU' => '0xF7F04000'
                          }
                        ]
            },
            {
              'CMU' => [
                         {
                           'CMU_PLL0_XOSC_IRCOSC' => '0xF7FB0200'
                         },
                         {
                           'CMU_CORE_XBAR_BD' => '0xFBFB0200'
                         },
                         {
                           'CMU_HPBM' => '0xFBFB0240'
                         },
                         {
                           'CMU_PBRIDGE' => '0xFBFB0280'
                         },
                         {
                           'CMU_GTM' => '0xFBFB02C0'
                         },
                         {
                           'CMU_ADCSD' => '0xFBFB0300'
                         },
                         {
                           'CMU_ADCSAR' => '0xFBFB0340'
                         },
                         {
                           'CMU_SENT' => '0xFBFB0380'
                         },
                         {
                           'CMU_PSI5_F189' => '0xFBFB03C0'
                         },
                         {
                           'CMU_PSI5_F125' => '0xFBFB0400'
                         },
                         {
                           'CMU_PSI5_1US' => '0xFBFB0440'
                         },
                         {
                           'CMU_FBRIDGE' => '0xFBFB0480'
                         },
                         {
                           'CMU_EMIOS' => '0xFBFB04C0'
                         },
                         {
                           'CMU_ECTU' => '0xFBFB0500'
                         }
                       ]
            },
            {
              'CRC' => [
                         {
                           'CRC_0' => '0xF7F64000'
                         },
                         {
                           'CRC_1' => '0xFBF64000'
                         }
                       ]
            },
            {
              'DMA' => [
                         {
                           'DMA' => '0xFC0A0000'
                         }
                       ]
            },
            {
              'DMAMUX' => [
                            {
                              'DMAMUX' => '0xF7F6C000'
                            },
                            {
                              'DMAMUX_0' => '0xF7F6C000'
                            },
                            {
                              'DMAMUX_1' => '0xFBF6C000'
                            },
                            {
                              'DMAMUX_2' => '0xF7F6C200'
                            },
                            {
                              'DMAMUX_3' => '0xFBF6C200'
                            },
                            {
                              'DMAMUX_4' => '0xF7F6C400'
                            },
                            {
                              'DMAMUX_5' => '0xFBF6C400'
                            }
                          ]
            },
            {
              'DSPI' => [
                          {
                            'DSPI_0' => '0xF7E70000'
                          },
                          {
                            'DSPI_1' => '0xFBE70000'
                          },
                          {
                            'DSPI_2' => '0xF7E74000'
                          },
                          {
                            'DSPI_3' => '0xFBE74000'
                          },
                          {
                            'DSPI_4' => '0xF7E78000'
                          },
                          {
                            'DSPI_5' => '0xFBE78000'
                          },
                          {
                            'DSPI_6' => '0xF7E7C000'
                          },
                          {
                            'DSPI_7' => '0xFBE7C000'
                          },
                          {
                            'DSPI_8' => '0xF7E80000'
                          },
                          {
                            'DSPI_9' => '0xFBE80000'
                          }
                        ]
            },
            {
              'DTS' => [
                         {
                           'DTS' => '0xF7F38000'
                         }
                       ]
            },
            {
              'FCCU' => [
                          {
                            'FCCU' => '0xFBF58000'
                          }
                        ]
            },
            {
              'EMIOS' => [
                           {
                             'EMIOS_0' => '0xF7C38000'
                           },
                           {
                             'EMIOS_1' => '0xFBC38000'
                           }
                         ]
            },
            {
              'FEC' => [
                         {
                           'FEC' => '0xF7C54000'
                         },
                         {
                           'FEC_0' => '0xF7C54000'
                         },
                         {
                           'FEC_1' => '0xFBC54000'
                         }
                       ]
            },
            {
              'FLASH' => [
                           {
                             'FLASH' => '0xF7FE0000'
                           }
                         ]
            },
            {
              'FR' => [
                        {
                          'FR0' => '0xF7E50000'
                        },
                        {
                          'FR1' => '0xFBE50000'
                        }
                      ]
            },
            {
              'GTM' => [
                         {
                           'GTM' => '0xF7D00000'
                         }
                       ]
            },
            {
              'I2C' => [
                         {
                           'I2C0' => '0xF7E68000'
                         }
                       ]
            },
            {
              'IMA' => [
                         {
                           'IMA' => '0xF7F54000'
                         }
                       ]
            },
            {
              'INTC' => [
                          {
                            'INTC0' => '0xFC040000'
                          },
                          {
                            'INTC1' => '0xF4044000'
                          }
                        ]
            },
            {
              'IRCOSC' => [
                            {
                              'IRCOSC' => '0xF7FB0000'
                            }
                          ]
            },
            {
              'JDC' => [
                         {
                           'JDC' => '0xF7F3C000'
                         }
                       ]
            },
            {
              'JTAGM' => [
                           {
                             'JTAGM' => '0xF7F48000'
                           }
                         ]
            },
            {
              'LFAST' => [
                           {
                             'LFAST_0' => '0xF7FD8000'
                           },
                           {
                             'LFAST_1' => '0xFBFD8000'
                           }
                         ]
            },
            {
              'LINFLEXD' => [
                              {
                                'LINFLEXD_0' => '0xF7E8C000'
                              },
                              {
                                'LINFLEXD_1' => '0xFBE8C000'
                              },
                              {
                                'LINFLEXD_2' => '0xF7E90000'
                              },
                              {
                                'LINFLEXD_3' => '0xFBE90000'
                              },
                              {
                                'LINFLEXD_4' => '0xF7E94000'
                              },
                              {
                                'LINFLEXD_5' => '0xFBE94000'
                              },
                              {
                                'LINFLEXD_6' => '0xF7E98000'
                              },
                              {
                                'LINFLEXD_7' => '0xFBE98000'
                              },
                              {
                                'LINFLEXD_8' => '0xF7E9C000'
                              },
                              {
                                'LINFLEXD_9' => '0xFBE9C000'
                              },
                              {
                                'LINFLEXD_10' => '0xF7EA0000'
                              },
                              {
                                'LINFLEXD_11' => '0xFBEA0000'
                              },
                              {
                                'LINFLEXD_12' => '0xF7EA4000'
                              },
                              {
                                'LINFLEXD_13' => '0xFBEA4000'
                              },
                              {
                                'LINFLEXD_14' => '0xF7EA8000'
                              },
                              {
                                'LINFLEXD_15' => '0xFBEA8000'
                              }
                            ]
            },
            {
              'LPRCOSC' => [
                             {
                               'LPRCOSC' => '0xF7FB0040'
                             }
                           ]
            },
            {
              'MC_CGM' => [
                            {
                              'MC_CGM' => '0xF7FB0600'
                            }
                          ]
            },
            {
              'MC_ME' => [
                           {
                             'MC_ME' => '0xF7FB8000'
                           }
                         ]
            },
            {
              'MC_PCU' => [
                            {
                              'MC_PCU' => '0xF7FA0000'
                            }
                          ]
            },
            {
              'MC_RGM' => [
                            {
                              'MC_RGM' => '0xF7FA8000'
                            }
                          ]
            },
            {
              'MCAN' => [
                          {
                            'MCAN_1' => '0xFBEE4000'
                          },
                          {
                            'MCAN_2' => '0xFBEE8000'
                          },
                          {
                            'MCAN_3' => '0xFBEEC000'
                          },
                          {
                            'MCAN_4' => '0xFBEF0000'
                          },
                          {
                            'MCAN0_1' => '0xF7EE8000'
                          },
                          {
                            'MCAN0_2' => '0xF7EEC000'
                          },
                          {
                            'MCAN0_3' => '0xF7EF0000'
                          }
                        ]
            },
            {
              'MEMU' => [
                          {
                            'MEMU' => '0xF7F50000'
                          }
                        ]
            },
            {
              'PASS' => [
                          {
                            'PASS' => '0xF7FF4000'
                          }
                        ]
            },
            {
              'PBRIDGE' => [
                             {
                               'PBRIDGE_C' => '0xF4000000'
                             },
                             {
                               'PBRIDGE_B' => '0xF8000000'
                             },
                             {
                               'PBRIDGE_A' => '0xFC000000'
                             }
                           ]
            },
            {
              'PCM' => [
                         {
                           'PCM' => '0xF4028000'
                         }
                       ]
            },
            {
              'PFLASH' => [
                            {
                              'PFLASH' => '0xF4030000'
                            },
                            {
                              'PFLASH_0' => '0xF4030000'
                            },
                            {
                              'PFLASH_1' => '0xF4034000'
                            }
                          ]
            },
            {
              'PMCDIG' => [
                            {
                              'PMCDIG' => '0xF7FA0400'
                            }
                          ]
            },
            {
              'PIT' => [
                         {
                           'PIT0' => '0xF7F84000'
                         },
                         {
                           'PIT1' => '0xFBF84000'
                         }
                       ]
            },
            {
              'PLLDIG' => [
                            {
                              'PLLDIG' => '0xF7FB0100'
                            }
                          ]
            },
            {
              'PRAM' => [
                          {
                            'PRAM0' => '0xF4020000'
                          },
                          {
                            'PRAM1' => '0xF4024000'
                          },
                          {
                            'PRAM2' => '0xF40A8000'
                          },
                          {
                            'PRAM3' => '0xF40AC000'
                          }
                        ]
            },
            {
              'PSI5' => [
                          {
                            'PSI5_1' => '0xFBE40000'
                          },
                          {
                            'PSI5_0' => '0xF7E40000'
                          }
                        ]
            },
            {
              'PSI5S' => [
                           {
                             'PSI5S' => '0xF7F78000'
                           }
                         ]
            },
            {
              'RTC_API' => [
                             {
                               'RTC_API' => '0xF7F94000'
                             }
                           ]
            },
            {
              'SARADC' => [
                            {
                              'SARADC_1' => '0xFBE00000'
                            },
                            {
                              'SARADC_2' => '0xF7E04000'
                            },
                            {
                              'SARADC_3' => '0xFBE04000'
                            },
                            {
                              'SARADC_0' => '0xF7E00000'
                            },
                            {
                              'SARADC_B' => '0xF7E3C000'
                            },
                            {
                               'SARADC_10BIT_0'       => '0xF7DE0000'
                            },
                            {
                               'SARADC_10BIT_1'       => '0xFBDE0000'
                            },
                            {
                               'SARADC_10BIT_STDBY'   => '0xF7DF4000'
                            }
                          ]
            },
            {
              'SDADC' => [
                           {
                             'SDADC_0' => '0xF7F0C000'
                           },
                           {
                             'SDADC_1' => '0xFBF0C000'
                           },
                           {
                             'SDADC_2' => '0xF7F10000'
                           },
                           {
                             'SDADC_3' => '0xFBF10000'
                           },
                           {
                             'SDADC_4' => '0xF7F14000'
                           },
                           {
                             'SDADC_5' => '0xFBF14000'
                           }
                         ]
            },
            {
              'SEMA42' => [
                            {
                              'SEMA42' => '0xFC03C000'
                            }
                          ]
            },
            {
              'SIPI' => [
                          {
                            'SIPI0' => '0xF7FD0000'
                          },
                          {
                            'SIPI1' => '0xFBFD0000'
                          }
                        ]
            },
            {
              'SIUL2' => [
                           {
                             'SIUL2_PD' => '0xF7FC0000'
                           }
                         ]
            },
            {
              'SMPU' => [
                          {
                            'SMPU0' => '0xFC010000'
                          },
                          {
                            'SMPU1' => '0xF4014000'
                          }
                        ]
            },
            {
              'SRX' => [
                         {
                           'SRX_0' => '0xF7E5C000'
                         },
                         {
                           'SRX_1' => '0xFBE5C000'
                         }
                       ]
            },
            {
              'SSCM' => [
                          {
                            'SSCM' => '0xF7FF8000'
                          }
                        ]
            },
            {
              'STCU' => [
                          {
                            'STCU2' => '0xF7F44000'
                          }
                        ]
            },
            {
              'STDBY_CTU' => [
                               {
                                 'STDBY_CTU' => '0xF7C34000'
                               }
                             ]
            },
            {
              'STM' => [
                         {
                           'STM_0' => '0xFC068000'
                         },
                         {
                           'STM_1' => '0xFC06C000'
                         },
                         {
                           'STM_2' => '0xF4070000'
                         }
                       ]
            },
            {
              'SWT' => [
                         {
                           'SWT_0' => '0xFC050000'
                         },
                         {
                           'SWT_1' => '0xFC054000'
                         },
                         {
                           'SWT_2' => '0xF4058000'
                         },
                         {
                           'SWT_3' => '0xF405C000'
                         },
                         {
                           'SWT_4' => '0xFC060000'
                         }
                       ]
            },
            {
              'TDM' => [
                         {
                           'TDM' => '0xF40E4000'
                         }
                       ]
            },
            {
              'TTCAN' => [
                           {
                             'TTCAN' => '0xF7EDC000'
                           }
                         ]
            },
            {
              'WKPU' => [
                          {
                            'WKPU' => '0xF7F98000'
                          }
                        ]
            },
            {
              'XBAR' => [
                          {
                            'XBAR_0' => '0xF4004000'
                          },
                          {
                            'XBAR_1' => '0xF4008000'
                          }
                        ]
            },
            {
              'XBIC' => [
                          {
                            'XBIC0' => '0xF4018000'
                          },
                          {
                            'XBIC1' => '0xF401C000'
                          },
                          {
                            'XBIC2' => '0xF40B0000'
                          }
                        ]
            },
            {
              'XOSC' => [
                          {
                            'XOSC' => '0xF7FB0080'
                          }
                        ]
            }
          ]
	};
return $rba_Reg_BaseAddr_ph;
}

{
1;
}