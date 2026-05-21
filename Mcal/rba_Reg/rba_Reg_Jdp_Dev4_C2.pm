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
# JDP_DEV4_C2- Module Base Address
#
# This is an AUTO GENERATED FILE . Please Dont Edit!!!
#
# Author: Shanmuga Velan Nagarathinam (RBEI/EAR4Z)
####################################################################################################

package rba_Reg_Jdp_Dev4_C2;

use strict;

####################################################################################################
# Subroutine Name   : GetBaseAddress
#
# Description       : This routine will be called by rba_Reg_EcucProc.pm for getting base address
#                     info of JDP_DEV4_C2 Controller Variant.
#
# Parameters        : None
####################################################################################################
sub GetBaseAddress
{
  my $rba_Reg_BaseAddr_ph =
  {
    'BaseAddr' =>
    [
      {
        'AMU' => [
                   {
                     'AMU0' => '0xFC0D0000'
                   },
                   {
                     'AMU1' => '0xFC0D0100'
                   }
                 ]
      },
      {
        'C3' => [
                  {
                    'C3' => '0xA3F80000'
                  }
                ]
      },
      {
        'CMU' => [
                   {
                     'CMU_FXBAR' => '0xFBFB0200'
                   },
                   {
                     'CMU_SXBAR' => '0xFBFB0240'
                   },
                   {
                     'CMU_PBRIDGE' => '0xFBFB0280'
                   },
                   {
                     'CMU_PER' => '0xFBFB02C0'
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
                     'CMU_CORE' => '0xFBFB0480'
                   },
                   {
                     'CMU_CLKOUT' => '0xFBFB04C0'
                   },
                   {
                     'CMU_PLL' => '0xFFFB0200'
                   },
                   {
                     'CMU_HSM' => '0xA3F8C000'
                   }
                 ]
      },
      {
        'CRC' => [
                   {
                     'CRC_0' => '0xFFF64000'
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
                        'DMAMUX' => '0xFFF6C000'
                      },
                      {
                        'DMAMUX_0' => '0xFFF6C000'
                      },
                      {
                        'DMAMUX_1' => '0xFFF6C200'
                      },
                      {
                        'DMAMUX_2' => '0xFFF6C400'
                      },
                      {
                        'DMAMUX_3' => '0xFFF6C600'
                      },
                      {
                        'DMAMUX_4' => '0xFFF6C800'
                      },
                      {
                        'DMAMUX_5' => '0xFFF6CA00'
                      },
                      {
                        'DMAMUX_6' => '0xFFF6CC00'
                      },
                      {
                        'DMAMUX_7' => '0xFFF6CE00'
                      },
                      {
                        'DMAMUX_8' => '0xFFF6D000'
                      },
                      {
                        'DMAMUX_9' => '0xFFF6D200'
                      }
                    ]
      },
      {
        'DSPI' => [
                    {
                      'DSPI_2' => '0xFBE70000'
                    },
                    {
                      'DSPI_3' => '0xFBE74000'
                    },
                    {
                      'DSPI_5' => '0xFBE78000'
                    },
                    {
                      'DSPI_0' => '0xFFE70000'
                    },
                    {
                      'DSPI_1' => '0xFFE74000'
                    },
                    {
                      'DSPI_4' => '0xFFE78000'
                    },
                    {
                      'DSPI_6' => '0xFFE7C000'
                    },
                    {
                      'DSPI_12' => '0xFFE88000'
                    }
                  ]
      },
      {
        'DTS' => [
                   {
                     'DTS' => '0xFFF38000'
                   }
                 ]
      },
      {
        'DWPU' => [
                    {
                      'DWPU' => '0xC80C000'
                    }
                  ]
      },
      {
        'EBI' => [
                   {
                     'EBI' => '0xFFFF0000'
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
        'FEC' => [
                   {
                     'FEC' => '0xFC0B0004'
                   }
                 ]
      },
      {
        'FLASH' => [
                     {
                       'FLASH' => '0xFFFE0000'
                     }
                   ]
      },
      {
        'FR' => [
                  {
                    'FR0' => '0xFFE50000'
                  },
                  {
                    'FR1' => '0xFBE50000'
                  }
                ]
      },
      {
        'GTM' => [
                   {
                     'GTM' => '0xFFD00000'
                   }
                 ]
      },
      {
        'HSBI' => [
                    {
                      'HSBI' => '0xFEED0000'
                    }
                  ]
      },
      {
        'HSM2HOST' => [
                        {
                          'HSM2HOST' => '0xA3F88000'
                        }
                      ]
      },
      {
        'HSM' => [
                   {
                     'HSM' => '0xA3F84000'
                   }
                 ]
      },
      {
        'I2C' => [
                   {
                     'I2C1' => '0xFBE68000'
                   },
                   {
                     'I2C0' => '0xFFE68000'
                   }
                 ]
      },
      {
        'IMA' => [
                   {
                     'IMA' => '0xFFF54000'
                   }
                 ]
      },
      {
        'INTC' => [
                    {
                      'INTC' => '0xFC040000'
                    },
                    {
                      'INTC_HSM' => '0xA3F48000'
                    }
                  ]
      },
      {
        'IRCOSC' => [
                      {
                        'IRCOSC' => '0xFFFB0000'
                      }
                    ]
      },
      {
        'JDC' => [
                   {
                     'JDC' => '0xFFF3C000'
                   }
                 ]
      },
      {
        'JTAGM' => [
                     {
                       'JTAGM' => '0xFFF48000'
                     }
                   ]
      },
      {
        'LFAST' => [
                     {
                       'LFAST_0' => '0xFFFD8000'
                     },
                     {
                       'LFAST_1' => '0xFFFDC000'
                     }
                   ]
      },
      {
        'LINFLEXD' => [
                        {
                          'LINFLEXD_2' => '0xFBE8C000'
                        },
                        {
                          'LINFLEXD_15' => '0xFBEA8000'
                        },
                        {
                          'LINFLEXD_0' => '0xFFE8C000'
                        },
                        {
                          'LINFLEXD_1' => '0xFFE90000'
                        },
                        {
                          'LINFLEXD_14' => '0xFFEA8000'
                        },
                        {
                          'LINFLEXD_16' => '0xFFEAC000'
                        }
                      ]
      },
      {
        'MC_CGM' => [
                      {
                        'MC_CGM' => '0xFFFB0680'
                      }
                    ]
      },
      {
        'MC_ME' => [
                     {
                       'MC_ME' => '0xFFFB8000'
                     }
                   ]
      },
      {
        'MC_PCU' => [
                      {
                        'MC_PCU' => '0xFFFA0040'
                      }
                    ]
      },
      {
        'MC_RGM' => [
                      {
                        'MC_RGM' => '0xFFFA8000'
                      }
                    ]
      },
      {
        'MCAN' => [
                    {
                      'MCAN_1' => '0xFFEE4000'
                    },
                    {
                      'MCAN_2' => '0xFFEE8000'
                    },
                    {
                      'MCAN_3' => '0xFFEEC000'
                    },
                    {
                      'MCAN_4' => '0xFFEF0000'
                    }
                  ]
      },
      {
        'MEMU' => [
                    {
                      'MEMU' => '0xFFF50000'
                    }
                  ]
      },
      {
        'PASS' => [
                    {
                      'PASS' => '0xFFFF4000'
                    }
                  ]
      },
      {
        'PBRIDGE' => [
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
                     'PCM' => '0xFC028000'
                   }
                 ]
      },
      {
        'PFLASH' => [
                      {
                        'PFLASH' => '0xFC030000'
                      }
                    ]
      },
      {
        'PIT' => [
                   {
                     'PIT0' => '0xFFF84000'
                   },
                   {
                     'PIT1' => '0xFFF80000'
                   },
                   {
                     'PIT_HSM' => '0xA3F18000'
                   }
                 ]
      },
      {
        'PMCDIG' => [
                      {
                        'PMCDIG' => '0xFFFA0400'
                      }
                    ]
      },
      {
        'PLLDIG' => [
                      {
                        'PLLDIG' => '0xFFFB0100'
                      }
                    ]
      },
      {
        'PRAM' => [
                    {
                      'PRAM' => '0xFC020000'
                    }
                  ]
      },
      {
        'PSI5' => [
                    {
                      'PSI5_1' => '0xFBE40000'
                    },
                    {
                      'PSI5_0' => '0xFFE40000'
                    }
                  ]
      },
      {
        'PSI5S' => [
                     {
                       'PSI5S' => '0xFBF74000'
                     }
                   ]
      },
      {
        'RCOSC' => [
                     {
                       'RCOSC' => '0xFFFB0000'
                     }
                   ]
      },
      {
        'REG_PROT' => [
                        {
                          'REG_PROT' => '0x3800'
                        }
                      ]
      },
      {
        'SARADC' => [
                      {
                        'SARADC_1' => '0xFBE04000'
                      },
                      {
                        'SARADC_2' => '0xFBE08000'
                      },
                      {
                        'SARADC_3' => '0xFBE0C000'
                      },
                      {
                        'SARADC_5' => '0xFBE14000'
                      },
                      {
                        'SARADC_6' => '0xFBE18000'
                      },
                      {
                        'SARADC_7' => '0xFBE1C000'
                      },
                      {
                        'SARADC_8' => '0xFBE20000'
                      },
                      {
                        'SARADC_9' => '0xFBE24000'
                      },
                      {
                        'SARADC_10' => '0xFBE28000'
                      },
                      {
                        'SARADC_0' => '0xFFE00000'
                      },
                      {
                        'SARADC_4' => '0xFFE10000'
                      },
                      {
                        'SARADC_B' => '0xFFE3C000'
                      }
                    ]
      },
      {
        'SDADC' => [
                     {
                       'SDADC_0' => '0xFFF0C000'
                     },
                     {
                       'SDADC_1' => '0xFBF0C000'
                     },
                     {
                       'SDADC_3' => '0xFBF10000'
                     },
                     {
                       'SDADC_5' => '0xFBF14000'
                     },
                     {
                       'SDADC_7' => '0xFBF18000'
                     },
                     {
                       'SDADC_9' => '0xFBF1C000'
                     },
                     {
                       'SDADC_2' => '0xFFF10000'
                     },
                     {
                       'SDADC_4' => '0xFFF14000'
                     },
                     {
                       'SDADC_6' => '0xFFF18000'
                     },
                     {
                       'SDADC_8' => '0xFFF1C000'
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
                      'SIPI0' => '0xFFFD0000'
                    },
					{
                      'SIPI1' => '0xFFFD4000'
                    }
                  ]
      },
      {
        'SIUL2' => [
                     {
                       'SIUL2_PD' => '0xFFFC0004'
                     },
                     {
                       'SIUL2_BD' => '0x0C800000'
                     }
                   ]
      },
      {
        'SMPU' => [
                    {
                      'SMPU0' => '0xFC010000'
                    },
                    {
                      'SMPU1' => '0xFC014000'
                    },
                    {
                      'SMPU_HSM' => '0xA3F10000'
                    }
                  ]
      },
      {
        'SRX' => [
                   {
                     'SRX_0' => '0xFFE5C000'
                   },
                   {
                     'SRX_1' => '0xFBE5C000'
                   }
                 ]
      },
      {
        'SSCM' => [
                    {
                      'SSCM' => '0xFFFF8000'
                    }
                  ]
      },
      {
        'STCU' => [
                    {
                      'STCU2' => '0xFFF44000'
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
                     'STM_2' => '0xFC070000'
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
                     'SWT_2' => '0xFC058000'
                   },
                   {
                     'SWT_3' => '0xFC05C000'
                   }
                 ]
      },
      {
        'TDM' => [
                   {
                     'TDM' => '0xFFF34000'
                   }
                 ]
      },
      {
        'TTCAN' => [
                     {
                       'TTCAN' => '0xFFEDC000'
                     }
                   ]
      },
      {
        'WKPU' => [
                    {
                      'WKPU' => '0xFFF98000'
                    }
                  ]
      },
      {
        'XBAR' => [
                    {
                      'XBAR_0' => '0xFC004000'
                    },
                    {
                      'XBAR_1' => '0xFC008000'
                    }
                  ]
      },
      {
        'XBIC' => [
                    {
                      'XBIC0' => '0xFC018000'
                    },
                    {
                      'XBIC1' => '0xFC01C000'
                    }
                  ]
      },
      {
        'XOSC' => [
                    {
                      'XOSC' => '0xFFFB0080'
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
