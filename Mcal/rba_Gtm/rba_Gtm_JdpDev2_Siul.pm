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
# JDP Device 2 GTM I/O matrix
#
# Author: CDG-SMT/ESS2 - Geﬂ
####################################################################################################

package rba_Gtm_ActMachineType_Siul;

use strict;
use warnings;


sub GetIoTable()
{
  my $xIoTable_s = <<'EOT';
                                                                      D2 - K2 (JPC5744M) Rev1.0
                                                                      I/O Signal Table
                                                                      Freescale / ST Microelectronics Confidential Proprietary
                                                                      24-Aug-12

                                                                                                    Pad Strength(6)                          Packages
Port (BoscPort (JDP)LVDS Pair SIUL MSCR# MSCR SSS  Function   Module  Descriptio      tag Direction VERYSTRONG  STRONG    MEDIUM     WEAK     QFP144    FQ172     QFP176    FQ216
   15.4   PA[0]                   0     0000_0000 GPIO0     SIUL2-GPIOGeneral Pu        -    I/O        -        2,0%      0,6%      0,2%      113       113       137       137
                                        0000_0010 TXD       LINFlexD_1LINFlexD 1SGC_IO.142    O
                                        0000_0100 SOUT      DSPI_2    DSPI 2 SerSGC_IO.142   I/O
                                        0000_1000 TOM1_7    GTM       GTM OutputSGC_IO.142    O
                                        0000_1001 TOM0_15   GTM       GTM OutputSGC_IO.142    O
                                        0000_1010 ATOM1_7   GTM       GTM ARU OuSGC_IO.142    O
                                        0000_1011 ATOM2_7   GTM       GTM ARU OuSGC_IO.142    O
                                 527    0000_1101 TIM1_7    GTM       GTM Input SGC_IO.188    I
                                 535    0000_0100 TIM2_7    GTM       GTM Input SGC_IO.264    I
                                 608    0000_0001 IND_INJECTADCSAR_DIGSAR ADC0 iSGC_IO.515    I
                                 610    0000_0001 IND_INJECTADCSAR_DIGSAR ADC2 iSGC_IO.535    I
                                 612    0000_0001 IND_INJECTADCSAR_DIGSAR ADC4 iSGC_IO.555    I
                                 614    0000_0001 IND_INJECTADCSAR_DIGSAR ADC6 iSGC_IO.575    I
                                 624    0000_0001 IND_START_ADCSAR_DIGSAR ADC0 nSGC_IO.615    I
                                 626    0000_0001 IND_START_ADCSAR_DIGSAR ADC2 nSGC_IO.635    I
                                 628    0000_0001 IND_START_ADCSAR_DIGSAR ADC4 nSGC_IO.655    I
                                 630    0000_0001 IND_START_ADCSAR_DIGSAR ADC6 nSGC_IO.675    I
                                 638    0000_0001 IND_INJECTADCSAR_DIGSAR ADCB iSGC_IO.705    I
                                 639    0000_0001 IND_START_ADCSAR_DIGSAR ADCB nSGC_IO.716    I
                                 886    0000_0010 SIN       DSPI_2    DSPI2 SeriSGC_IO.204    I
                                 968    0000_0001 REQ0      SIUL      interrupt SGC_IO.267    I
                                 969    0000_0001 REQ1      SIUL      interrupt SGC_IO.268    I
                                 970    0000_0001 REQ2      SIUL      interrupt SGC_IO.269    I
                                 971    0000_0001 REQ3      SIUL      interrupt SGC_IO.270    I
   15.1   PA[1]                   1     0000_0000 GPIO1     SIUL2-GPIOGeneral Pu        -    I/O        -         -        0,5%      0,2%      110       110       134       134
                                        0000_0010 TXD       LINFlexD_1LINFlexD 1        -     O
                                        0000_1000 TOM1_4    GTM       GTM OutputSGC_IO.139    O
                                        0000_1001 TOM0_12   GTM       GTM OutputSGC_IO.139    O
                                        0000_1010 ATOM1_4   GTM       GTM ARU OuSGC_IO.139    O
                                        0000_1011 ATOM2_4   GTM       GTM ARU OuSGC_IO.139    O
                                 524    0000_1101 TIM1_4    GTM       GTM Input SGC_IO.158    I
                                 532    0000_0100 TIM2_4    GTM       GTM Input SGC_IO.234    I
                                 759    0000_0100 M_CAN_2_RXCANSUBSYS MCAN2 ReceSGC_IO.151    I
                                 849    0000_0010 RXD       LINFlexD_1LinFlexD 1SGC_IO.191    I
                                  -     -         INT4      WKPU      Wake-up Ch        -     I
   15.0   PA[2]                   2     0000_0000 GPIO2     SIUL2-GPIOGeneral Pu        -    I/O        -         -        0,4%      0,1%      109       109       133       133
                                        0000_0001 M_CAN_2_TXCANSUBSYS CAN_2 TranSGC_IO.138    O
                                        0000_0010 TXD       LINFlexD_1LINFlexD 1SGC_IO.138    O
                                        0000_1000 TOM1_3    GTM       GTM OutputSGC_IO.138    O
                                        0000_1001 TOM0_11   GTM       GTM OutputSGC_IO.138    O
                                        0000_1010 ATOM1_3   GTM       GTM ARU OuSGC_IO.138    O
                                        0000_1011 ATOM2_3   GTM       GTM ARU OuSGC_IO.138    O
                                 523    0000_1101 TIM1_3    GTM       GTM Input SGC_IO.148    I
                                 531    0000_0100 TIM2_3    GTM       GTM Input SGC_IO.224    I
  33.12   PA[3]                   3     0000_0000 GPIO3     SIUL2-GPIOGeneral Pu        -    I/O        -       10,5%      3,2%      1,1%       68        68        82        82
                                        0000_0010 TXD       LINFlexD_1LINFlexD 1SGC_IO.722    O
                                        0000_0011 SOUT      DSPI_5    DSPI 5 SerSGC_IO.723   I/O
                                        0000_0100 SOUT      DSPI_2    DSPI 2 SerSGC_IO.723   I/O
                                        0000_1000 TOM1_12   GTM       GTM OutputSGC_IO.728    O
                                        0000_1001 TOM0_12   GTM       GTM OutputSGC_IO.729    O
                                        0000_1010 ATOM2_4   GTM       GTM ARU OuSGC_IO.721    O
                                        0000_1011 ATOM3_4   GTM       GTM ARU OuSGC_IO.721    O
                                 512    0000_1011 TIM0_0    GTM       GTM Input SGC_IO.377    I
                                 528    0000_0011 TIM2_0    GTM       GTM Input         -     I
                                 528    0000_1110 TIM2_0    GTM       GTM Input SGC_IO.198    I
                                 886    0000_1001 SIN       DSPI_2    DSPI2 SeriSGC_IO.213    I
                                 895    0000_0001 SIN       DSPI_5    DSPI5 SeriSGC_IO.213    I
   21.6   PA[8]                   8     0000_0000 GPIO8     SIUL2-GPIOGeneral PuSGC_IO.105   I/O        -         -        4,0%      1,3%       88        88       111       111
                                        0000_0011 EVTO_B0   DCI        Nexus Eve    O         O
                                        0000_0100 EVTI_B01  DCI        Nexus EveSGC_IO.769    I
                                        0000_0101 TDI       DCI        JTAG Test        -     I
                      PA[7]             0000_0110 DEBUG_TXN DEBUG      High-Spee        -     O
                                        0000_1000 TOM0_4    GTM       GTM OutputSGC_IO.105    O
                                        0000_1001 TOM1_4    GTM       GTM OutputSGC_IO.105    O
                                        0000_1010 ATOM0_4   GTM       GTM ARU OuSGC_IO.105    O
                                        0000_1011 ATOM1_4   GTM       GTM ARU OuSGC_IO.105    O
                                 516    0000_0110 TIM0_4    GTM       GTM Input SGC_IO.769    I
                                 524    0000_0110 TIM1_4    GTM       GTM Input SGC_IO.157    I
   21.7   PA[9]                   9     0000_0000 GPIO9     SIUL2-GPIOGeneral PuSGC_IO.111   I/O      21,2%     17,7%      5,3%      1,8%       90        90       113       113
                                        0000_0011 EVTO_B1   DCI        Nexus Eve    O         O
                                        0000_0100 EVTI_B13  DCI        Nexus EveSGC_IO.769    I
                                        0000_0101 TDO       DCI        JTAG Test        -     O
                      PA[5]             0000_0110 DEBUG_RXP DEBUG     High-Speed        -     I
                                        0000_1000 TOM0_5    GTM       GTM OutputSGC_IO.111    O
                                        0000_1001 TOM1_5    GTM       GTM OutputSGC_IO.111    O
                                        0000_1010 ATOM0_5   GTM       GTM ARU OuSGC_IO.111    O
                                        0000_1011 ATOM1_5   GTM       GTM ARU OuSGC_IO.111    O
                                 517    0000_0101 TIM0_5    GTM       GTM Input SGC_IO.855    I
                                 525    0000_0101 TIM1_5    GTM       GTM Input SGC_IO.165    I
   14.0   PA[10]                  10    0000_0000 GPIO10    SIUL2-GPIOGeneral Pu        -    I/O       3,2%      2,7%      0,8%      0,3%      118       118       142       142
                                        0000_0001 M_CAN_1_TXCANSUBSYS CAN_1 TranSGC_IO.146    O
                                        0000_0010 TXD       LINFlexD_0LINFlexD 0SGC_IO.146    O
                                        0000_0011 MCAN1TX_ANCANSUBSYS CAN_1/CAN_        -     O
                                        0000_0101 TXD_A     FLEXRAY_0 FlexRay ChSGC_IO.146    O
                                        0000_0110 TXD_B     FLEXRAY_0 FlexRay ChSGC_IO.146    O
                                        0000_1000 TOM0_3    GTM       GTM OutputSGC_IO.146    O
                                        0000_1001 TOM1_3    GTM       GTM OutputSGC_IO.146    O
                                        0000_1010 ATOM1_2   GTM       GTM ARU OuSGC_IO.146    O
                                        0000_1011 ATOM3_2   GTM       GTM ARU OuSGC_IO.146    O
                                 515    0000_0111 TIM0_3    GTM       GTM Input SGC_IO.671    I
                                 523    0000_0111 TIM1_3    GTM       GTM Input SGC_IO.147    I
   14.1   PA[11]                  11    0000_0000 GPIO11    SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,0%      0,3%      119       119       143       143
                                        0000_0010 TXD       LINFlexD_0LINFlexD 0        -     O
                                        0000_1000 TOM0_4    GTM       GTM OutputSGC_IO.147    O
                                        0000_1001 TOM1_4    GTM       GTM OutputSGC_IO.147    O
                                        0000_1010 ATOM0_4   GTM       GTM ARU OuSGC_IO.147    O
                                        0000_1011 ATOM3_4   GTM       GTM ARU OuSGC_IO.147    O
                                 516    0000_0111 TIM0_4    GTM       GTM Input SGC_IO.771    I
                                 524    0000_0111 TIM1_4    GTM       GTM Input SGC_IO.157    I
                                 758    0000_0010 M_CAN_1_RXCANSUBSYS MCAN1 ReceSGC_IO.150    I
                                 759    0000_0010 M_CAN_2_RXCANSUBSYS MCAN2 Rece        -     I
                                 772    0000_0010 RXD_A     FLEXRAY_0 Flexray ReSGC_IO.155    I
                                 773    0000_0010 RXD_B     FLEXRAY_0 Flexray ReSGC_IO.156    I
                                 848    0000_0010 RXD       LINFlexD_0LinFlexD 0SGC_IO.190    I
                                  -     -         INT5      WKPU      Wake-up Ch        -     I
   15.2   PA[12]                  12    0000_0000 GPIO12    SIUL2-GPIOGeneral Pu        -    I/O        -        1,9%      0,6%      0,2%      111       111       135       135
                                        0000_0001 M_CAN_1_TXCANSUBSYS CAN_1 TranSGC_IO.140    O
                                        0000_0010 TXD       LINFlexD_0LINFlexD 0SGC_IO.140    O
                                        0000_0011 MCAN1TX_ANCANSUBSYS CAN_1/CAN_        -     O
                                        0000_0100 CS0       DSPI_2    DSPI 2 ChiSGC_IO.140   I/O
                                        0000_1000 TOM1_5    GTM       GTM OutputSGC_IO.140    O
                                        0000_1001 TOM0_13   GTM       GTM OutputSGC_IO.140    O
                                        0000_1010 ATOM1_5   GTM       GTM ARU OuSGC_IO.140    O
                                        0000_1011 ATOM2_5   GTM       GTM ARU OuSGC_IO.140    O
                                 888    0000_0001 CS0       DSPI_2    DSPI2 SlavSGC_IO.206    I
                                 525    0000_1101 TIM1_5    GTM       GTM Input SGC_IO.168    I
                                 533    0000_0100 TIM2_5    GTM       GTM Input SGC_IO.244    I
                                 894    0000_0010 CS0       DSPI_4    DSPI4 Slav        -     I
                                  -     -         INT6      WKPU      Wake-up Ch        -     I
   15.3   PA[13]                  13    0000_0000 GPIO13    SIUL2-GPIOGeneral Pu        -    I/O        -        2,0%      0,6%      0,2%      112       112       136       136
                                        0000_0010 TXD       LINFlexD_0LINFlexD 0        -     O
                                        0000_0011 CS1       DSPI_4    DSPI 4 ChiSGC_IO.154    O
                                        0000_0100 SCK       DSPI_2    DSPI 2 SerSGC_IO.141   I/O
                                        0000_1000 TOM1_6    GTM       GTM OutputSGC_IO.141    O
                                        0000_1001 TOM0_14   GTM       GTM OutputSGC_IO.141    O
                                        0000_1010 ATOM1_6   GTM       GTM ARU OuSGC_IO.141    O
                                        0000_1011 ATOM2_6   GTM       GTM ARU OuSGC_IO.141    O
                                 758    0000_0001 M_CAN_1_RXCANSUBSYS MCAN1 ReceSGC_IO.150    I
                                 759    0000_0001 M_CAN_2_RXCANSUBSYS MCAN2 Rece        -     I
                                 848    0000_0001 RXD       LINFlexD_0LinFlexD 0SGC_IO.190    I
                                 887    0000_0001 SCK       DSPI_2    DSPI2 SeriSGC_IO.205    I
                                 526    0000_1101 TIM1_6    GTM       GTM Input SGC_IO.178    I
                                 534    0000_0100 TIM2_6    GTM       GTM Input SGC_IO.254    I
                                  -     -         INT7      WKPU      Wake-up Ch        -     I
   21.5   PA[14]                  14    0000_0000 GPIO14    SIUL2-GPIOGeneral Pu        -    I/O        -         -        3,4%      1,1%       87        87       110       110
                      PD[6]             0000_0001 LFAST_TXP LFAST_0   InterproceSGC_IO.104    O
                                        0000_1000 TOM0_3    GTM       GTM OutputSGC_IO.104    O
                                        0000_1001 TOM1_3    GTM       GTM OutputSGC_IO.104    O
                                        0000_1010 ATOM0_3   GTM       GTM ARU OuSGC_IO.104    O
                                        0000_1011 ATOM1_3   GTM       GTM ARU OuSGC_IO.104    O
                                 515    0000_0110 TIM0_3    GTM       GTM Input SGC_IO.669    I
                                 523    0000_0110 TIM1_3    GTM       GTM Input SGC_IO.146    I
   32.4   PA[15]                  15    0000_0000 GPIO15    SIUL2-GPIOGeneral Pu        -    I/O      15,8%     13,2%      3,9%      1,3%       72        72        88        88
                                        0000_0001 CLKOUT1   MC_CGL    Generated SGC_IO.781    O
                                        0000_0010 CS0       DSPI_5    DSPI 5 ChiSGC_IO.782   I/O
                                        0000_0100 GTM_EXTCLKGTM       GTM Timer SGC_IO.784    O
                                        0000_1000 TOM0_5    GTM       GTM OutputSGC_IO.788    O
                                        0000_1001 TOM1_5    GTM       GTM OutputSGC_IO.789    O
                                        0000_1010 ATOM0_5   GTM       GTM ARU OuSGC_IO.781    O
                                        0000_1011 ATOM1_5   GTM       GTM ARU OuSGC_IO.781    O
                                 517    0000_0011 TIM0_5    GTM       GTM Input SGC_IO.827    I
                                 525    0000_0011 TIM1_5    GTM       GTM Input SGC_IO.162    I
                                 897    0000_0100 CS0       DSPI_5    DSPI5 Slav        -     I
                                 863    0000_0010 RXD       LINFlexD_1LinFlexD 1SGC_IO.195    I
                                 849    0000_0111 RXD       LINFlexD_1LinFlexD 1        -     I
  33.11   PB[8]                   24    0000_0000 GPIO24    SIUL2-GPIOGeneral Pu        -    I/O        -       10,0%      3,0%      1,0%       67        67        81        81
                                        0000_0011 SCK       DSPI_5    DSPI 5 SerSGC_IO.713   I/O
                                        0000_0100 SCK       DSPI_2    DSPI 2 SerSGC_IO.713   I/O
                                        0000_1000 TOM0_2    GTM       GTM OutputSGC_IO.718    O
                                        0000_1001 TOM1_2    GTM       GTM OutputSGC_IO.719    O
                                        0000_1010 ATOM0_2   GTM       GTM ARU OuSGC_IO.711    O
                                        0000_1011 ATOM1_2   GTM       GTM ARU OuSGC_IO.711    O
                                 887    0000_0100 SCK       DSPI_2    DSPI2 SeriSGC_IO.214    I
                                 896    0000_0001 SCK       DSPI_5    DSPI5 SeriSGC_IO.214    I
                                 530    0000_1101 TIM2_2    GTM       GTM Input SGC_IO.218    I
                                 514    0000_0100 TIM0_2    GTM       GTM Input SGC_IO.541    I
                                 522    0000_0100 TIM1_2    GTM       GTM Input         -     I
                                  -     -         INT8      WKPU      Wake-up Ch        -     I
  33.10   PB[9]                   25    0000_0000 GPIO25    SIUL2-GPIOGeneral Pu        -    I/O        -        9,7%      2,9%      1,0%       66        66        80        80
                                        0000_0011 CS0       DSPI_5    DSPI 5 ChiSGC_IO.703   I/O
                                        0000_0100 CS6       DSPI_1    DSPI 1 ChiSGC_IO.704    O
                                        0000_0110 CS0       DSPI_2    DSPI 2 ChiSGC_IO.703   I/O
                                        0000_1000 TOM0_0    GTM       GTM OutputSGC_IO.708    O
                                        0000_1001 TOM1_0    GTM       GTM OutputSGC_IO.709    O
                                        0000_1010 ATOM2_0   GTM       GTM ARU OuSGC_IO.701    O
                                        0000_1011 ATOM3_0   GTM       GTM ARU OuSGC_IO.701    O
                                 888    0000_0100 CS0       DSPI_2    DSPI2 SlavSGC_IO.215    I
                                 897    0000_0001 CS0       DSPI_5    DSPI5 SlavSGC_IO.215    I
                                 528    0000_1101 TIM2_0    GTM       GTM Input SGC_IO.198    I
                                 512    0000_0100 TIM0_0    GTM       GTM Input SGC_IO.341    I
                                 520    0000_0100 TIM1_0    GTM       GTM Input         -     I
   33.9   PB[10]                  26    0000_0000 GPIO26    SIUL2-GPIOGeneral Pu        -    I/O        -         -        2,8%      0,9%       65        65        79        79
                                        0000_0010 TXD       LINFlexD_2LINFlexD 2SGC_IO.692    O
                                        0000_0011 CS1       DSPI_5    DSPI 5 ChiSGC_IO.693    O
                                        0000_0100 SOUT      DSPI_5    DSPI 5 SerSGC_IO.694    O
                                        0000_0110 CS1       DSPI_2    DSPI 2 ChiSGC_IO.693    O
                                        0000_1000 TOM0_1    GTM       GTM OutputSGC_IO.698    O
                                        0000_1001 TOM1_1    GTM       GTM OutputSGC_IO.699    O
                                        0000_1010 ATOM0_1   GTM       GTM ARU OuSGC_IO.691    O
                                        0000_1011 ATOM1_1   GTM       GTM ARU OuSGC_IO.691    O
                                 529    0000_1101 TIM2_1    GTM       GTM Input SGC_IO.208    I
                                 513    0000_0100 TIM0_1    GTM       GTM Input SGC_IO.441    I
                                 521    0000_0100 TIM1_1    GTM       GTM Input         -     I
   33.8   PB[11]                  27    0000_0000 GPIO27    SIUL2-GPIOGeneral PuSGC_IO.680   I/O        -        8,8%      2,7%      0,9%       64        64        78        78
                                        0000_0001 F0        FCCU      FCCU ErrorSGC_IO.681   I/O
                                        0000_0010 SOUT      DSPI_5    DSPI 5 Chi        -     O
                                        0000_0011 CS2       DSPI_5    DSPI 5 ChiSGC_IO.683    O
                                        0000_0100 F0        FCCU      FCCU ErrorSGC_IO.684   I/O
                                        0000_0101 F0        FCCU      FCCU ErrorSGC_IO.685   I/O
                                        0000_0110 CS2       DSPI_2    DSPI 2 ChiSGC_IO.693    O
                                        0000_0111 F0        FCCU      FCCU ErrorSGC_IO.687   I/O
                                        0000_1000 TOM0_4    GTM       GTM OutputSGC_IO.688    O
                                        0000_1001 TOM1_4    GTM       GTM OutputSGC_IO.689    O
                                        0000_1010 ATOM2_4   GTM       GTM ARU OuSGC_IO.681    O
                                        0000_1011 ATOM3_4   GTM       GTM ARU OuSGC_IO.681    O
                                        0000_1101 F0        FCCU      FCCU ErrorSGC_IO.681   I/O
                                 850    0000_0101 RXD       LINFlexD_2LinFlexD 2SGC_IO.192    I
                                 532    0000_1100 TIM2_4    GTM       GTM Input SGC_IO.238    I
                                 516    0000_0011 TIM0_4    GTM       GTM Input SGC_IO.727    I
                                 524    0000_0011 TIM1_4    GTM       GTM Input         -     I
                                 895    0000_1101 SIN       DSPI_5    DSPI5 SeriSGC_IO.213    I
   00.2   PC[0]                   32    0000_0000 GPIO32    SIUL2-GPIOGeneral Pu        -    I/O        -         -        4,6%      1,5%       13        13        13        13
                                        0000_0010 CS3       DSPI_4    DSPI 4 Chi        -     O
                                        0000_0101 SDOUT_PSI5PSI5_0    PSI5 channSGC_IO.135    O
                                        0000_1000 TOM0_9    GTM       GTM OutputSGC_IO.138    O
                                        0000_1001 TOM1_1    GTM       GTM OutputSGC_IO.139    O
                                        0000_1010 ATOM0_1   GTM       GTM ARU OuSGC_IO.131    O
                                        0000_1011 ATOM1_1   GTM       GTM ARU OuSGC_IO.131    O
                                 576    0000_0101 BSEXT     ADCSD_ANA_SD0 ADC ExSGC_IO.375    I
                                 513    0000_1100 TIM0_1    GTM       GTM Input SGC_IO.481    I
                                 521    0000_1100 TIM1_1    GTM       GTM Input SGC_IO.128    I
                                 789    0000_0001 SENT1     SENT_0    SENT ReceiSGC_IO.161    I
                                 529    0000_0010 TIM2_1    GTM       GTM Input SGC_IO.201    I
                                  -     -         ANP[60]   ADCSAR_DIGSARB ADC c        -     I
                                  -     -         ANP[60]   ADCSAR_DIGSAR6 ADC c        -     I
   00.1   PC[1]                   33    0000_0000 GPIO33    SIUL2-GPIOGeneral Pu        -    I/O        -         -        4,6%      1,5%       12        12        12        12
                                        0000_0010 CS2       DSPI_4    DSPI 4 ChiSGC_IO.122    O
                                        0000_0101 CLKOUT_ADCMC_CGL    Sigma-Delt        -    I/O
                                        0000_1000 TOM0_9    GTM       GTM OutputSGC_IO.128    O
                                        0000_1001 TOM1_1    GTM       GTM OutputSGC_IO.129    O
                                        0000_1010 ATOM0_1   GTM       GTM ARU OuSGC_IO.121    O
                                        0000_1011 ATOM1_1   GTM       GTM ARU OuSGC_IO.121    O
                                 577    0000_0101 CLKEXT    ADCSD_ANA_SD0 ADC ExSGC_IO.385    I
                                 529    0000_0001 TIM2_1    GTM       GTM Input SGC_IO.203    I
                                 788    0000_0001 SENT0     SENT_0    SENT ReceiSGC_IO.160    I
                                 863    0000_0110 RXD       LINFlexD_1LinFlexD 1SGC_IO.195    I
                                 513    0000_1101 TIM0_1    GTM       GTM Input SGC_IO.484    I
                                 521    0000_1011 TIM1_1    GTM       GTM Input SGC_IO.127    I
                                 816    0000_0010 SDIN_PSI5_PSI5_0    PSI5 0 SenSGC_IO.176    I
                                  -     -         ANP[61]   ADCSAR_DIGSARB ADC c        -     I
                                  -     -         ANP[61]   ADCSAR_DIGSAR6 ADC c        -     I
                                  -     -         INT9      WKPU      Wake-up Ch        -     I
   00.0   PC[2]                   34    0000_0000 GPIO34    SIUL2-GPIOGeneral PuSGC_IO.110   I/O        -         -        4,7%      1,6%       11        11        11        11
                                        0000_0001 F1        FCCU      FCCU ErrorSGC_IO.111    O
                                        0000_0010 CS1       DSPI_4    FCCU ErrorSGC_IO.112    O
                                        0000_0011 FEC_MDIO  ETHERNET  Ethernet (SGC_IO.113   I/O
                                        0000_0100 F1        FCCU      FCCU ErrorSGC_IO.114    O
                                        0000_0101 F1        FCCU      FCCU ErrorSGC_IO.115    O
                                        0000_0110 TXD       LINFlexD_1LINFlexD 1SGC_IO.116    O
                                        0000_0111 F1        FCCU      FCCU ErrorSGC_IO.117    O
                                        0000_1000 TOM0_8    GTM       GTM OutputSGC_IO.118    O
                                        0000_1001 TOM1_0    GTM       GTM OutputSGC_IO.119    O
                                        0000_1010 ATOM0_0   GTM       GTM ARU OuSGC_IO.111    O
                                        0000_1011 ATOM1_0   GTM       GTM ARU OuSGC_IO.111    O
                                        0000_1101 F1        FCCU      FCCU ErrorSGC_IO.111    O
                                 520    0000_1100 TIM1_0    GTM       GTM Input SGC_IO.118    I
                                 924    0000_0001 FEC_MDIO  ETHERNET  Ethernet (SGC_IO.223    I
                                 512    0000_1101 TIM0_0    GTM       GTM Input SGC_IO.384    I
                                 528    0000_0010 TIM2_0    GTM       GTM Input SGC_IO.191    I
                                 656    0000_0010 DSI0      DSPI_4    DSPI 4 DesSGC_IO.801    I
                                 657    0000_0010 DSI1      DSPI_4    DSPI 4 DesSGC_IO.811    I
                                 658    0000_0010 DSI2      DSPI_4    DSPI 4 DesSGC_IO.821    I
                                 659    0000_0010 DSI3      DSPI_4    DSPI 4 DesSGC_IO.831    I
                                 660    0000_0010 DSI4      DSPI_4    DSPI 4 DesSGC_IO.841    I
                                 661    0000_0010 DSI5      DSPI_4    DSPI 4 DesSGC_IO.851    I
                                 662    0000_0010 DSI6      DSPI_4    DSPI 4 DesSGC_IO.861    I
                                 663    0000_0010 DSI7      DSPI_4    DSPI 4 DesSGC_IO.871    I
                                 664    0000_0010 DSI8      DSPI_4    DSPI 4 DesSGC_IO.881    I
                                 665    0000_0010 DSI9      DSPI_4    DSPI 4 DesSGC_IO.891    I
                                 666    0000_0010 DSI10     DSPI_4    DSPI 4 DesSGC_IO.901    I
                                 667    0000_0010 DSI11     DSPI_4    DSPI 4 DesSGC_IO.911    I
                                 668    0000_0010 DSI12     DSPI_4    DSPI 4 DesSGC_IO.921    I
                                 669    0000_0010 DSI13     DSPI_4    DSPI 4 DesSGC_IO.931    I
                                 670    0000_0010 DSI14     DSPI_4    DSPI 4 DesSGC_IO.941    I
                                 671    0000_0010 DSI15     DSPI_4    DSPI 4 DesSGC_IO.951    I
                                 672    0000_0010 DSI16     DSPI_4    DSPI 4 DesSGC_IO.961    I
                                 673    0000_0010 DSI17     DSPI_4    DSPI 4 DesSGC_IO.971    I
                                 674    0000_0010 DSI18     DSPI_4    DSPI 4 DesSGC_IO.981    I
                                 675    0000_0010 DSI19     DSPI_4    DSPI 4 DesSGC_IO.991    I
                                 676    0000_0010 DSI20     DSPI_4    DSPI 4 DesSGC_IO.100    I
                                 677    0000_0010 DSI21     DSPI_4    DSPI 4 DesSGC_IO.101    I
                                 678    0000_0010 DSI22     DSPI_4    DSPI 4 DesSGC_IO.102    I
                                 679    0000_0010 DSI23     DSPI_4    DSPI 4 DesSGC_IO.103    I
                                 680    0000_0010 DSI24     DSPI_4    DSPI 4 DesSGC_IO.104    I
                                 681    0000_0010 DSI25     DSPI_4    DSPI 4 DesSGC_IO.105    I
                                 682    0000_0010 DSI26     DSPI_4    DSPI 4 DesSGC_IO.106    I
                                 683    0000_0010 DSI27     DSPI_4    DSPI 4 DesSGC_IO.107    I
                                 684    0000_0010 DSI28     DSPI_4    DSPI 4 DesSGC_IO.108    I
                                 685    0000_0010 DSI29     DSPI_4    DSPI 4 DesSGC_IO.109    I
                                 686    0000_0010 DSI30     DSPI_4    DSPI 4 DesSGC_IO.110    I
                                 687    0000_0010 DSI31     DSPI_4    DSPI 4 DesSGC_IO.111    I
                                 688    0000_0010 DSI0      DSPI_5    DSPI 5 DesSGC_IO.112    I
                                 689    0000_0010 DSI1      DSPI_5    DSPI 5 DesSGC_IO.113    I
                                 690    0000_0010 DSI2      DSPI_5    DSPI 5 DesSGC_IO.114    I
                                 691    0000_0010 DSI3      DSPI_5    DSPI 5 DesSGC_IO.115    I
                                 692    0000_0010 DSI4      DSPI_5    DSPI 5 DesSGC_IO.116    I
                                 693    0000_0010 DSI5      DSPI_5    DSPI 5 DesSGC_IO.117    I
                                 694    0000_0010 DSI6      DSPI_5    DSPI 5 DesSGC_IO.118    I
                                 695    0000_0010 DSI7      DSPI_5    DSPI 5 DesSGC_IO.119    I
                                 696    0000_0010 DSI8      DSPI_5    DSPI 5 DesSGC_IO.120    I
                                 697    0000_0010 DSI9      DSPI_5    DSPI 5 DesSGC_IO.121    I
                                 698    0000_0010 DSI10     DSPI_5    DSPI 5 DesSGC_IO.122    I
                                 699    0000_0010 DSI11     DSPI_5    DSPI 5 DesSGC_IO.123    I
                                 700    0000_0010 DSI12     DSPI_5    DSPI 5 DesSGC_IO.124    I
                                 701    0000_0010 DSI13     DSPI_5    DSPI 5 DesSGC_IO.125    I
                                 702    0000_0010 DSI14     DSPI_5    DSPI 5 DesSGC_IO.126    I
                                 703    0000_0010 DSI15     DSPI_5    DSPI 5 DesSGC_IO.127    I
                                 704    0000_0010 DSI16     DSPI_5    DSPI 5 DesSGC_IO.128    I
                                 705    0000_0010 DSI17     DSPI_5    DSPI 5 DesSGC_IO.129    I
                                 706    0000_0010 DSI18     DSPI_5    DSPI 5 DesSGC_IO.130    I
                                 707    0000_0010 DSI19     DSPI_5    DSPI 5 DesSGC_IO.131    I
                                 708    0000_0010 DSI20     DSPI_5    DSPI 5 DesSGC_IO.132    I
                                 709    0000_0010 DSI21     DSPI_5    DSPI 5 DesSGC_IO.133    I
                                 710    0000_0010 DSI22     DSPI_5    DSPI 5 DesSGC_IO.134    I
                                 711    0000_0010 DSI23     DSPI_5    DSPI 5 DesSGC_IO.135    I
                                 712    0000_0010 DSI24     DSPI_5    DSPI 5 DesSGC_IO.136    I
                                 713    0000_0010 DSI25     DSPI_5    DSPI 5 DesSGC_IO.137    I
                                 714    0000_0010 DSI26     DSPI_5    DSPI 5 DesSGC_IO.138    I
                                 715    0000_0010 DSI27     DSPI_5    DSPI 5 DesSGC_IO.139    I
                                 716    0000_0010 DSI28     DSPI_5    DSPI 5 DesSGC_IO.140    I
                                 717    0000_0010 DSI29     DSPI_5    DSPI 5 DesSGC_IO.141    I
                                 718    0000_0010 DSI30     DSPI_5    DSPI 5 DesSGC_IO.142    I
                                 719    0000_0010 DSI31     DSPI_5    DSPI 5 DesSGC_IO.143    I
                                 936    0000_0010 DSI32     DSPI_4    DSPI 4 DesSGC_IO.234    I
                                 937    0000_0010 DSI33     DSPI_4    DSPI 4 DesSGC_IO.235    I
                                 938    0000_0010 DSI34     DSPI_4    DSPI 4 DesSGC_IO.236    I
                                 939    0000_0010 DSI35     DSPI_4    DSPI 4 DesSGC_IO.237    I
                                 940    0000_0010 DSI36     DSPI_4    DSPI 4 DesSGC_IO.238    I
                                 941    0000_0010 DSI37     DSPI_4    DSPI 4 DesSGC_IO.239    I
                                 942    0000_0010 DSI38     DSPI_4    DSPI 4 DesSGC_IO.240    I
                                 943    0000_0010 DSI39     DSPI_4    DSPI 4 DesSGC_IO.241    I
                                 944    0000_0010 DSI40     DSPI_4    DSPI 4 DesSGC_IO.242    I
                                 945    0000_0010 DSI41     DSPI_4    DSPI 4 DesSGC_IO.243    I
                                 946    0000_0010 DSI42     DSPI_4    DSPI 4 DesSGC_IO.244    I
                                 947    0000_0010 DSI43     DSPI_4    DSPI 4 DesSGC_IO.245    I
                                 948    0000_0010 DSI44     DSPI_4    DSPI 4 DesSGC_IO.246    I
                                 949    0000_0010 DSI45     DSPI_4    DSPI 4 DesSGC_IO.247    I
                                 950    0000_0010 DSI46     DSPI_4    DSPI 4 DesSGC_IO.248    I
                                 951    0000_0010 DSI47     DSPI_4    DSPI 4 DesSGC_IO.249    I
                                 952    0000_0010 DSI48     DSPI_4    DSPI 4 DesSGC_IO.250    I
                                 953    0000_0010 DSI49     DSPI_4    DSPI 4 DesSGC_IO.251    I
                                 954    0000_0010 DSI50     DSPI_4    DSPI 4 DesSGC_IO.252    I
                                 955    0000_0010 DSI51     DSPI_4    DSPI 4 DesSGC_IO.253    I
                                 956    0000_0010 DSI52     DSPI_4    DSPI 4 DesSGC_IO.254    I
                                 957    0000_0010 DSI53     DSPI_4    DSPI 4 DesSGC_IO.255    I
                                 958    0000_0010 DSI54     DSPI_4    DSPI 4 DesSGC_IO.256    I
                                 959    0000_0010 DSI55     DSPI_4    DSPI 4 DesSGC_IO.257    I
                                 960    0000_0010 DSI56     DSPI_4    DSPI 4 DesSGC_IO.258    I
                                 961    0000_0010 DSI57     DSPI_4    DSPI 4 DesSGC_IO.259    I
                                 962    0000_0010 DSI58     DSPI_4    DSPI 4 DesSGC_IO.260    I
                                 963    0000_0010 DSI59     DSPI_4    DSPI 4 DesSGC_IO.261    I
                                 964    0000_0010 DSI60     DSPI_4    DSPI 4 DesSGC_IO.262    I
                                 965    0000_0010 DSI61     DSPI_4    DSPI 4 DesSGC_IO.263    I
                                 966    0000_0010 DSI62     DSPI_4    DSPI 4 DesSGC_IO.264    I
                                 967    0000_0010 DSI63     DSPI_4    DSPI 4 DesSGC_IO.265    I
                                  -     -         INT10     WKPU      Wake-up Ch        -     I
   02.8   PC[3]                   35    0000_0000 GPIO35    SIUL2-GPIOGeneral Pu        -    I/O        -         -        4,5%      1,5%       9         9         9         9
                                        0000_0001 FEC_MDC   ETHERNET  Ethernet (SGC_IO.101    O
                                        0000_0010 CS5       DSPI_4    DSPI 4 Chi        -     O
                                        0000_0011 CS5       DSPI_5    DSPI 5 ChiSGC_IO.103    O
                                        0000_0100 DECODE_EXTADCSAR_DIGSAR ADC B SGC_IO.104    O
                                        0000_1000 TOM0_8    GTM       GTM OutputSGC_IO.108    O
                                        0000_1001 TOM1_0    GTM       GTM OutputSGC_IO.109    O
                                        0000_1010 ATOM0_0   GTM       GTM ARU OuSGC_IO.101    O
                                        0000_1011 ATOM1_0   GTM       GTM ARU OuSGC_IO.101    O
                                 512    0000_1100 TIM0_0    GTM       GTM Input SGC_IO.381    I
                                 528    0000_0001 TIM2_0    GTM       GTM Input SGC_IO.193    I
                                 582    0000_0001 BSEXT     ADCSD_ANA_SD3 ADC ExSGC_IO.434    I
                                 520    0000_1011 TIM1_0    GTM       GTM Input SGC_IO.117    I
                                 788    0000_0010 SENT0     SENT_0    SENT ReceiSGC_IO.160    I
   02.7   PC[4]                   36    0000_0000 GPIO36    SIUL2-GPIOGeneral Pu        -    I/O        -       14,8%      4,4%      1,5%       8         8         8         8
                                        0000_0011 SCK       DSPI_5    DSPI 5 SerSGC_IO.93    I/O
                                        0000_0100 DECODE_EXTADCSAR_DIGSAR ADC B SGC_IO.94     O
                                        0000_0101 CLKOUT_ADCMC_CGL    Sigma-Delt        -    I/O
                                        0000_1000 TOM0_15   GTM       GTM OutputSGC_IO.98     O
                                        0000_1001 TOM1_15   GTM       GTM OutputSGC_IO.99     O
                                        0000_1010 ATOM0_7   GTM       GTM ARU OuSGC_IO.910    O
                                        0000_1011 ATOM1_7   GTM       GTM ARU OuSGC_IO.911    O
                                 519    0000_0001 TIM0_7    GTM       GTM Input SGC_IO.102    I
                                 527    0000_0001 TIM1_7    GTM       GTM Input SGC_IO.183    I
                                 583    0000_0001 CLKEXT    ADCSD_ANA_SD3 ADC ExSGC_IO.445    I
                                 896    0000_0110 SCK       DSPI_5    DSPI5 SeriSGC_IO.214    I
                                 789    0000_0010 SENT1     SENT_0    SENT ReceiSGC_IO.161    I
   02.6   PC[5]                   37    0000_0000 GPIO37    SIUL2-GPIOGeneral Pu        -    I/O      17,5%     14,6%      4,4%      1,5%       7         7         7         7
                                        0000_0011 SOUT      DSPI_5    DSPI 5 SerSGC_IO.83    I/O
                                        0000_0100 DECODE_EXTADCSAR_DIGSAR ADC B SGC_IO.84     O
                                        0000_0101 SDOUT_PSI5PSI5_1    PSI5 channSGC_IO.85     O
                                        0000_1000 TOM0_14   GTM       GTM OutputSGC_IO.88     O
                                        0000_1001 TOM1_14   GTM       GTM OutputSGC_IO.89     O
                                        0000_1010 ATOM0_6   GTM       GTM ARU OuSGC_IO.810    O
                                        0000_1011 ATOM1_6   GTM       GTM ARU OuSGC_IO.811    O
                                 518    0000_0001 TIM0_6    GTM       GTM Input SGC_IO.927    I
                                 526    0000_0001 TIM1_6    GTM       GTM Input SGC_IO.173    I
                                 895    0000_1011 SIN       DSPI_5    DSPI5 SeriSGC_IO.213    I
                                 790    0000_0010 SENT2     SENT_0    SENT ReceiSGC_IO.162    I
   02.5   PC[6]                   38    0000_0000 GPIO38    SIUL2-GPIOGeneral Pu        -    I/O      17,2%     14,3%      4,3%      1,4%       6         6         6         6
                                        0000_0001 SCL       IIC_0     I2C _0 CloSGC_IO.71    I/O
                                        0000_0010 M_TTCAN_0_CANSUBSYS TTCAN_0 TrSGC_IO.72     O
                                        0000_0011 SOUT      DSPI_5    DSPI 5 SerSGC_IO.73    I/O
                                        0000_0110 TXEN_B    FLEXRAY_0 FlexRay ChSGC_IO.76     O
                                        0000_1000 TOM0_13   GTM       GTM OutputSGC_IO.78     O
                                        0000_1001 TOM1_13   GTM       GTM OutputSGC_IO.79     O
                                        0000_1010 ATOM0_5   GTM       GTM ARU OuSGC_IO.710    O
                                        0000_1011 ATOM1_5   GTM       GTM ARU OuSGC_IO.711    O
                                 895    0000_1010 SIN       DSPI_5    DSPI5 SeriSGC_IO.213    I
                                 517    0000_0001 TIM0_5    GTM       GTM Input SGC_IO.826    I
                                 525    0000_0001 TIM1_5    GTM       GTM Input SGC_IO.163    I
                                 809    0000_0001 SCL       IIC_0     I2C _0 CloSGC_IO.173    I
                                 820    0000_0001 SDIN_PSI5_PSI5_1    PSI5 1 SenSGC_IO.180    I
                                 753    0000_0010 TTCAN_0_EVCANSUBSYS TTCAN_0 EvSGC_IO.147    I
                                 791    0000_0010 SENT3     SENT_0    SENT ReceiSGC_IO.163    I
   02.4   PC[7]                   39    0000_0000 GPIO39    SIUL2-GPIOGeneral Pu        -    I/O      16,9%     14,1%      4,2%      1,4%       5         5         5         5
                                        0000_0001 SDA       IIC_0     I2C _0 DatSGC_IO.61    I/O
                                        0000_0010 SCK       DSPI_5    DSPI 5 SerSGC_IO.62    I/O
                                        0000_0011 CS0       DSPI_5    DSPI 5 ChiSGC_IO.63    I/O
                                        0000_0101 SDOUT_PSI5PSI5_0    PSI5 channSGC_IO.65     O
                                        0000_0110 TXEN_A    FLEXRAY_0 FlexRay ChSGC_IO.66     O
                                        0000_1000 TOM0_12   GTM       GTM OutputSGC_IO.68     O
                                        0000_1001 TOM1_12   GTM       GTM OutputSGC_IO.69     O
                                        0000_1010 ATOM0_4   GTM       GTM ARU OuSGC_IO.610    O
                                        0000_1011 ATOM1_4   GTM       GTM ARU OuSGC_IO.611    O
                                 896    0000_0101 SCK       DSPI_5    DSPI5 SeriSGC_IO.214    I
                                 897    0000_0101 CS0       DSPI_5    DSPI5 SlavSGC_IO.215    I
                                 516    0000_0001 TIM0_4    GTM       GTM Input SGC_IO.725    I
                                 524    0000_0001 TIM1_4    GTM       GTM Input SGC_IO.153    I
                                 753    0000_0001 TTCAN_0_EVCANSUBSYS TTCAN_0 EvSGC_IO.147    I
                                 808    0000_0001 SDA       IIC_0     I2C _0 DatSGC_IO.172    I
                                 752    0000_0100 M_TTCAN_0_CANSUBSYS TTCAN_0 ReSGC_IO.146    I
                                  -     -         INT11     WKPU      Wake-up Ch        -     I
   02.3   PC[8]                   40    0000_0000 GPIO40    SIUL2-GPIOGeneral Pu        -    I/O        -         -        4,1%      1,4%       4         4         4         4
                                        0000_0011 CS4       DSPI_5    DSPI 5 ChiSGC_IO.53     O
                                        0000_1000 TOM0_11   GTM       GTM OutputSGC_IO.58     O
                                        0000_1001 TOM1_11   GTM       GTM OutputSGC_IO.59     O
                                        0000_1010 ATOM0_3   GTM       GTM ARU OuSGC_IO.510    O
                                        0000_1011 ATOM1_3   GTM       GTM ARU OuSGC_IO.511    O
                                 759    0000_0011 M_CAN_2_RXCANSUBSYS MCAN2 ReceSGC_IO.151    I
                                 515    0000_0001 TIM0_3    GTM       GTM Input SGC_IO.624    I
                                 523    0000_0001 TIM1_3    GTM       GTM Input SGC_IO.143    I
                                 773    0000_0001 RXD_B     FLEXRAY_0 Flexray ReSGC_IO.156    I
                                 816    0000_0001 SDIN_PSI5_PSI5_0    PSI5 0 SenSGC_IO.176    I
                                 863    0000_0001 RXD       LINFlexD_1LinFlexD 1SGC_IO.195    I
                                 849    0000_0110 RXD       LINFlexD_1LinFlexD 1SGC_IO.191    I
                                  -     -         INT12     WKPU      Wake-up Ch        -     I
   02.2   PC[9]                   41    0000_0000 GPIO41    SIUL2-GPIOGeneral Pu        -    I/O      16,1%     13,4%      4,0%      1,3%       3         3         3         3
                                        0000_0001 M_CAN_2_TXCANSUBSYS CAN_2 TranSGC_IO.41     O
                                        0000_0010 TXD       LINFlexD_1LINFlexD 1        -     O
                                        0000_0011 CS3       DSPI_5    DSPI 5 ChiSGC_IO.43     O
                                        0000_0100 TXD       LINFlexD_1LINFlexD 1SGC_IO.44     O
                                        0000_0101 SDOUT_PSI5PSI5_0    PSI5 channSGC_IO.65     O
                                        0000_0110 TXD_B     FLEXRAY_0 FlexRay ChSGC_IO.46     O
                                        0000_1000 TOM0_10   GTM       GTM OutputSGC_IO.48     O
                                        0000_1001 TOM1_10   GTM       GTM OutputSGC_IO.49     O
                                        0000_1010 ATOM0_2   GTM       GTM ARU OuSGC_IO.410    O
                                        0000_1011 ATOM1_2   GTM       GTM ARU OuSGC_IO.411    O
                                 514    0000_0001 TIM0_2    GTM       GTM Input SGC_IO.523    I
                                 522    0000_0001 TIM1_2    GTM       GTM Input SGC_IO.133    I
  11.12   PC[10]                  42    0000_0000 GPIO42    SIUL2-GPIOGeneral Pu        -    I/O       4,2%      3,5%      1,0%      0,3%      139       139       167       167
                                        0000_0001 FEC_REF_CLMC_CGL    Ethernet (SGC_IO.171   I/O
                                        0000_0010 TXD       LINFlexD_1LINFlexD 1        -     O
                                        0000_0011 TXD       LINFlexD_1LINFlexD 1SGC_IO.171    O
                                        0000_0100 GTM_EXTCLKGTM       GTM_EXTCLKSGC_IO.171    O
                                        0000_0101 TXD_B     FLEXRAY_0 FlexRay ChSGC_IO.171    O
                                        0000_0111 CS3       DSPI_1    DSPI 1 ChiSGC_IO.169    O
                                        0000_1000 TOM0_15   GTM       GTM OutputSGC_IO.171    O
                                        0000_1001 TOM1_7    GTM       GTM OutputSGC_IO.171    O
                                        0000_1010 ATOM2_7   GTM       GTM ARU OuSGC_IO.171    O
                                        0000_1011 ATOM3_7   GTM       GTM ARU OuSGC_IO.171    O
                                 922    0000_0001 FEC_RX_CLKMC_CGL    Ethernet (SGC_IO.221    I
                                 923    0000_0001 FEC_TX_CLKMC_CGL    Ethernet (SGC_IO.222    I
                                 527    0000_1111 TIM1_7    GTM       GTM Input SGC_IO.188    I
                                 535    0000_0110 TIM2_7    GTM       GTM Input         -     I
  11.11   PC[11]                  43    0000_0000 GPIO43    SIUL2-GPIOGeneral Pu        -    I/O       2,4%      2,0%      0,6%      0,2%      138       138       166       166
                                        0000_0001 FEC_MDIO  ETHERNET  Ethernet (        -    I/O
                                        0000_0010 CS0       DSPI_4    DSPI 4 ChiSGC_IO.170   I/O
                                        0000_0011 CS4       DSPI_0    DSPI 0 ChiSGC_IO.170    O
                                        0000_0100 CS4       DSPI_1    DSPI 1 ChiSGC_IO.170    O
                                        0000_0101 TXEN_B    FLEXRAY_0 FlexRay ChSGC_IO.170    O
                                        0000_1000 TOM0_14   GTM       GTM OutputSGC_IO.170    O
                                        0000_1001 TOM1_6    GTM       GTM OutputSGC_IO.170    O
                                        0000_1010 ATOM2_6   GTM       GTM ARU OuSGC_IO.170    O
                                        0000_1011 ATOM3_6   GTM       GTM ARU OuSGC_IO.170    O
                                 882    0000_0101 CS0       DSPI_0    DSPI0 Slav        -     I
                                 925    0000_0001 FEC_RX_DV ETHERNET  Ethernet (SGC_IO.224    I
                                 926    0000_0001 FEC_CRS   ETHERNET  Ethernet (SGC_IO.225    I
                                 526    0000_1111 TIM1_6    GTM       GTM Input SGC_IO.178    I
                                 534    0000_0110 TIM2_6    GTM       GTM Input         -     I
                                 894    0000_0110 CS0       DSPI_4    DSPI4 Slav        -     I
                                 848    0000_0100 RXD       LINFlexD_0LinFlexD 0        -     I
                                 924    0000_0100 FEC_MDIO  ETHERNET  Ethernet (        -     I
                                  -     -         INT13     WKPU      Wake-up Ch        -     I
  11.10   PC[12]                  44    0000_0000 GPIO44    SIUL2-GPIOGeneral Pu        -    I/O        -         -        0,5%      0,2%      137       137       165       165
                                        0000_0011 CS3       DSPI_0    DSPI 0 ChiSGC_IO.169    O
                                        0000_0100 CS3       DSPI_1    DSPI 1 ChiSGC_IO.169    O
                                        0000_1000 TOM0_13   GTM       GTM OutputSGC_IO.169    O
                                        0000_1001 TOM1_5    GTM       GTM OutputSGC_IO.169    O
                                        0000_1010 ATOM2_5   GTM       GTM ARU OuSGC_IO.169    O
                                        0000_1011 ATOM3_5   GTM       GTM ARU OuSGC_IO.169    O
                                 848    0000_0011 RXD       LINFlexD_0LinFlexD 0        -     I
                                 849    0000_1010 RXD       LINFlexD_1LinFlexD 1SGC_IO.191    I
                                 885    0000_0001 CS0       DSPI_1    DSPI1 SlavSGC_IO.203    I
                                 927    0000_0001 FEC_RDATA0ETHERNET  Ethernet (SGC_IO.226    I
                                 525    0000_1111 TIM1_5    GTM       GTM Input SGC_IO.168    I
                                 533    0000_0110 TIM2_5    GTM       GTM Input         -     I
                                 773    0000_0100 RXD_B     FLEXRAY_0 Flexray ReSGC_IO.156    I
                                 862    0000_0010 RXD       LINFlexD_1LinFlexD 1SGC_IO.194    I
                                  -     -         INT14     WKPU      Wake-up Ch        -     I
   11.9   PC[13]                  45    0000_0000 GPIO45    SIUL2-GPIOGeneral Pu        -    I/O       3,3%      2,7%      0,8%      0,3%      135       135       163       163
                                        0000_0010 SOUT      DSPI_4    DSPI 4 SerSGC_IO.168   I/O
                                        0000_0100 SOUT      DSPI_1    DSPI 1 SerSGC_IO.168   I/O
                                        0000_1000 TOM0_12   GTM       GTM OutputSGC_IO.168    O
                                        0000_1001 TOM1_4    GTM       GTM OutputSGC_IO.168    O
                                        0000_1010 ATOM2_4   GTM       GTM ARU OuSGC_IO.168    O
                                        0000_1011 ATOM3_4   GTM       GTM ARU OuSGC_IO.168    O
                                 928    0000_0001 FEC_RDATA1ETHERNET  Ethernet (SGC_IO.227    I
                                 849    0000_1000 RXD       LINFlexD_1LinFlexD 1        -     I
                                 524    0000_1111 TIM1_4    GTM       GTM Input SGC_IO.158    I
                                 532    0000_0110 TIM2_4    GTM       GTM Input         -     I
                                 772    0000_0100 RXD_A     FLEXRAY_0 Flexray ReSGC_IO.155    I
                                 883    0000_0010 SIN       DSPI_1    DSPI1 SeriSGC_IO.201    I
   11.6   PC[14]                  46    0000_0000 GPIO46    SIUL2-GPIOGeneral Pu        -    I/O       4,4%      3,7%      1,1%      0,4%      134       134       162       162
                                        0000_0001 FEC_TX_EN ETHERNET  Ethernet (SGC_IO.167    O
                                        0000_0010 SCK       DSPI_4    DSPI 4 SerSGC_IO.167   I/O
                                        0000_0100 SCK       DSPI_1    DSPI 1 SerSGC_IO.167   I/O
                                        0000_0101 TXEN_A    FLEXRAY_0 FlexRay ChSGC_IO.167    O
                                        0000_0110 TXEN_B    FLEXRAY_0 FlexRay ChSGC_IO.167    O
                                        0000_1000 TOM0_11   GTM       GTM OutputSGC_IO.167    O
                                        0000_1001 TOM1_3    GTM       GTM OutputSGC_IO.167    O
                                        0000_1010 ATOM2_3   GTM       GTM ARU OuSGC_IO.167    O
                                        0000_1011 ATOM3_3   GTM       GTM ARU OuSGC_IO.167    O
                                 893    0000_0011 SCK       DSPI_4    DSPI4 Seri        -     I
                                 884    0000_0001 SCK       DSPI_1    DSPI1 SeriSGC_IO.202    I
                                 523    0000_1111 TIM1_3    GTM       GTM Input SGC_IO.148    I
                                 531    0000_0110 TIM2_3    GTM       GTM Input         -     I
                                 894    0000_0100 CS0       DSPI_4    DSPI4 Slav        -     I
   11.3   PC[15]                  47    0000_0000 GPIO47    SIUL2-GPIOGeneral Pu        -    I/O       5,6%      4,6%      1,4%      0,5%      133       133       161       161
                                        0000_0001 FEC_TDATA0ETHERNET  Ethernet (SGC_IO.166    O
                                        0000_0100 SOUT      DSPI_1    DSPI 1 SerSGC_IO.166   I/O
                                        0000_0101 TXD_A     FLEXRAY_0 FlexRay ChSGC_IO.166    O
                                        0000_1000 TOM0_10   GTM       GTM OutputSGC_IO.166    O
                                        0000_1001 TOM1_2    GTM       GTM OutputSGC_IO.166    O
                                        0000_1010 ATOM2_2   GTM       GTM ARU OuSGC_IO.166    O
                                        0000_1011 ATOM3_2   GTM       GTM ARU OuSGC_IO.166    O
                                 530    0000_0101 TIM2_2    GTM       GTM Input         -     I
                                 883    0000_0001 SIN       DSPI_1    DSPI1 SeriSGC_IO.201    I
                                 522    0000_1111 TIM1_2    GTM       GTM Input SGC_IO.138    I
                                 862    0000_0110 RXD       LINFlexD_1LinFlexD 1SGC_IO.194    I
   13.3   PD[0]                   48    0000_0000 GPIO48    SIUL2-GPIOGeneral Pu        -    I/O        -        9,2%      2,8%      0,9%      131       131       159       159
                      PD[1]             0000_0010 SOUT      DSPI_4_2X_DSPI 4 MicSGC_IO.164    O
                      PD[1]             0000_0100 SOUT      DSPI_2_2X_DSPI 2  SeSGC_IO.164    O
                                        0000_1000 TOM0_8    GTM       GTM OutputSGC_IO.164    O
                                        0000_1001 TOM1_0    GTM       GTM OutputSGC_IO.164    O
                                        0000_1010 ATOM2_0   GTM       GTM ARU OuSGC_IO.164    O
                                        0000_1011 ATOM3_0   GTM       GTM ARU OuSGC_IO.164    O
                                 520    0000_1111 TIM1_0    GTM       GTM Input SGC_IO.118    I
                                 528    0000_0110 TIM2_0    GTM       GTM Input         -     I
   13.2   PD[1]                   49    0000_0000 GPIO49    SIUL2-GPIOGeneral Pu        -    I/O        -        6,3%      1,9%      0,6%      130       130       158       158
                                        0000_0001 SDA       IIC_0     I2C _0 DatSGC_IO.161   I/O
                      PD[0]             0000_0010 SOUT      DSPI_4_2X_DSPI 4 MicSGC_IO.161    O
                                        0000_0011 SCK       DSPI_4    DSPI 4 SerSGC_IO.161    O
                      PD[0]             0000_0100 SOUT      DSPI_2_2X_DSPI 2  SeSGC_IO.161    O
                                        0000_1000 TOM0_7    GTM       GTM OutputSGC_IO.161    O
                                        0000_1001 TOM1_7    GTM       GTM OutputSGC_IO.161    O
                                        0000_1010 ATOM2_7   GTM       GTM ARU OuSGC_IO.161    O
                                        0000_1011 ATOM3_7   GTM       GTM ARU OuSGC_IO.161    O
                                 527    0000_1110 TIM1_7    GTM       GTM Input SGC_IO.188    I
                                 535    0000_0101 TIM2_7    GTM       GTM Input SGC_IO.265    I
                                 886    0000_0101 SIN       DSPI_2    DSPI2 Seri        -     I
                                 893    0000_0100 SCK       DSPI_4    DSPI4 SeriSGC_IO.211    I
                                 808    0000_0010 SDA       IIC_0     I2C _0 DatSGC_IO.172    I
   13.1   PD[2]                   50    0000_0000 GPIO50    SIUL2-GPIOGeneral Pu        -    I/O        -        5,6%      1,7%      0,6%      129       129       157       157
                                        0000_0001 SCL       IIC_0     I2C _0 CloSGC_IO.160   I/O
                      PD[3]             0000_0010 SCK       DSPI_4_2X_DSPI 4 MicSGC_IO.160    O
                      PD[3]             0000_0100 SCK       DSPI_2_2X_DSPI 2  SeSGC_IO.160    O
                                        0000_1000 TOM0_6    GTM       GTM OutputSGC_IO.160    O
                                        0000_1001 TOM1_6    GTM       GTM OutputSGC_IO.160    O
                                        0000_1010 ATOM2_6   GTM       GTM ARU OuSGC_IO.160    O
                                        0000_1011 ATOM3_6   GTM       GTM ARU OuSGC_IO.160    O
                                 526    0000_1110 TIM1_6    GTM       GTM Input SGC_IO.178    I
                                 534    0000_0101 TIM2_6    GTM       GTM Input SGC_IO.255    I
                                 809    0000_0010 SCL       IIC_0     I2C _0 CloSGC_IO.173    I
   13.0   PD[3]                   51    0000_0000 GPIO51    SIUL2-GPIOGeneral Pu        -    I/O        -        4,5%      1,3%      0,4%      128       128       156       156
                      PD[2]             0000_0010 SCK       DSPI_4_2X_DSPI 4 MicSGC_IO.157    O
                                        0000_0011 CS1       DSPI_4    DSPI 4 ChiSGC_IO.157    O
                      PD[2]             0000_0100 SCK       DSPI_2_2X_DSPI 2  SeSGC_IO.157    O
                                        0000_1000 TOM0_5    GTM       GTM OutputSGC_IO.157    O
                                        0000_1001 TOM1_5    GTM       GTM OutputSGC_IO.157    O
                                        0000_1010 ATOM2_5   GTM       GTM ARU OuSGC_IO.157    O
                                        0000_1011 ATOM3_5   GTM       GTM ARU OuSGC_IO.157    O
                                 525    0000_1110 TIM1_5    GTM       GTM Input SGC_IO.168    I
                                 533    0000_0101 TIM2_5    GTM       GTM Input SGC_IO.245    I
  20.11   PD[4]                   52    0000_0000 GPIO52    SIUL2-GPIOGeneral Pu        -    I/O        -       14,2%      4,3%      1,4%      105       105       129       129
                                        0000_0011 SCK       DSPI_0    DSPI 0 SerSGC_IO.134   I/O
                                        0000_1000 TOM1_15   GTM       GTM OutputSGC_IO.134    O
                                        0000_1001 TOM0_15   GTM       GTM OutputSGC_IO.134    O
                                        0000_1010 ATOM1_7   GTM       GTM ARU OuSGC_IO.134    O
                                        0000_1011 ATOM2_7   GTM       GTM ARU OuSGC_IO.134    O
                                 527    0000_1100 TIM1_7    GTM       GTM Input SGC_IO.188    I
                                 535    0000_0011 TIM2_7    GTM       GTM Input SGC_IO.262    I
                                 881    0000_0001 SCK       DSPI_0    DSPI0 SeriSGC_IO.199    I
  20.12   PD[5]                   53    0000_0000 GPIO53    SIUL2-GPIOGeneral Pu        -    I/O        -       13,5%      4,0%      1,3%      106       106       130       130
                                        0000_0011 SOUT      DSPI_0    DSPI 0 SerSGC_IO.135   I/O
                                        0000_1000 TOM1_0    GTM       GTM OutputSGC_IO.135    O
                                        0000_1001 TOM0_8    GTM       GTM OutputSGC_IO.135    O
                                        0000_1010 ATOM1_0   GTM       GTM ARU OuSGC_IO.135    O
                                        0000_1011 ATOM2_0   GTM       GTM ARU OuSGC_IO.135    O
                                 880    0000_0001 SIN       DSPI_0    DSPI0 SeriSGC_IO.198    I
                                 520    0000_1101 TIM1_0    GTM       GTM Input SGC_IO.118    I
                                 528    0000_0100 TIM2_0    GTM       GTM Input SGC_IO.194    I
   21.4   PD[6]                   54    0000_0000 GPIO54    SIUL2-GPIOGeneral Pu        -    I/O        -         -        2,6%      0,9%       86        86       109       109
                      PA[14]            0000_0001 LFAST_TXN LFAST_0   InterproceSGC_IO.101    O
                                        0000_1000 TOM0_2    GTM       GTM OutputSGC_IO.101    O
                                        0000_1001 TOM1_2    GTM       GTM OutputSGC_IO.101    O
                                        0000_1010 ATOM0_2   GTM       GTM ARU OuSGC_IO.101    O
                                        0000_1011 ATOM1_2   GTM       GTM ARU OuSGC_IO.101    O
                                 514    0000_0110 TIM0_2    GTM       GTM Input SGC_IO.569    I
                                 522    0000_0110 TIM1_2    GTM       GTM Input SGC_IO.136    I
   21.3   PD[7]                   55    0000_0000 GPIO55    SIUL2-GPIOGeneral Pu        -    I/O        -         -        2,3%      0,8%       85        85       108       108
                      PF[13]            0000_0001 LFAST_RXP LFAST_0   InterproceSGC_IO.100    I
                      PF[13]            0000_0010 SIN       DSPI_5_C  DSPI 5 SerSGC_IO.100    I
                      PF[13]            0000_0011 SIN       DSPI_2_C  DSPI 2 SerSGC_IO.100    I
                                        0000_0001 FEC_MDIO  ETHERNET  Ethernet (SGC_IO.961   I/O
                                        0000_1000 TOM0_1    GTM       GTM OutputSGC_IO.100    O
                                        0000_1001 TOM1_1    GTM       GTM OutputSGC_IO.100    O
                                        0000_1010 ATOM0_1   GTM       GTM ARU OuSGC_IO.100    O
                                        0000_1011 ATOM1_1   GTM       GTM ARU OuSGC_IO.100    O
                                 513    0000_0110 TIM0_1    GTM       GTM Input SGC_IO.468    I
                                 521    0000_0110 TIM1_1    GTM       GTM Input SGC_IO.126    I
                                 883    0000_0110 SIN       DSPI_1    DSPI1 Seri        -     I
                                 886    0000_0110 SIN       DSPI_2    DSPI2 Seri        -     I
                                 892    0000_0110 SIN       DSPI_4    DSPI4 Seri        -     I
                                 895    0000_0110 SIN       DSPI_5    DSPI5 Seri        -     I
                                 924    0000_0101 FEC_MDIO  ETHERNET  Ethernet (SGC_IO.223    I
  33.13   PD[8]                   56    0000_0000 GPIO56    SIUL2-GPIOGeneral Pu        -    I/O        -       10,8%      3,3%      1,1%       69        69        83        83
                                        0000_0011 SOUT      DSPI_5    DSPI 5 SerSGC_IO.733   I/O
                                        0000_0100 SOUT      DSPI_2    DSPI 2 SerSGC_IO.733   I/O
                                        0000_1000 TOM1_13   GTM       GTM OutputSGC_IO.738    O
                                        0000_1001 TOM0_13   GTM       GTM OutputSGC_IO.739    O
                                        0000_1010 ATOM2_5   GTM       GTM ARU OuSGC_IO.731    O
                                        0000_1011 ATOM3_5   GTM       GTM ARU OuSGC_IO.731    O
                                 849    0000_1001 RXD       LINFlexD_1LinFlexD 1SGC_IO.191    I
                                 529    0000_1110 TIM2_1    GTM       GTM Input SGC_IO.208    I
                                 529    0000_0011 TIM2_1    GTM       GTM Input         -     I
                                 656    0000_0011 DSI0      DSPI_4    DSPI 4 DesSGC_IO.802    I
                                 657    0000_0011 DSI1      DSPI_4    DSPI 4 DesSGC_IO.812    I
                                 658    0000_0011 DSI2      DSPI_4    DSPI 4 DesSGC_IO.822    I
                                 659    0000_0011 DSI3      DSPI_4    DSPI 4 DesSGC_IO.832    I
                                 660    0000_0011 DSI4      DSPI_4    DSPI 4 DesSGC_IO.842    I
                                 661    0000_0011 DSI5      DSPI_4    DSPI 4 DesSGC_IO.853    I
                                 662    0000_0011 DSI6      DSPI_4    DSPI 4 DesSGC_IO.863    I
                                 663    0000_0011 DSI7      DSPI_4    DSPI 4 DesSGC_IO.873    I
                                 664    0000_0011 DSI8      DSPI_4    DSPI 4 DesSGC_IO.883    I
                                 665    0000_0011 DSI9      DSPI_4    DSPI 4 DesSGC_IO.893    I
                                 666    0000_0011 DSI10     DSPI_4    DSPI 4 DesSGC_IO.903    I
                                 667    0000_0011 DSI11     DSPI_4    DSPI 4 DesSGC_IO.913    I
                                 668    0000_0011 DSI12     DSPI_4    DSPI 4 DesSGC_IO.923    I
                                 669    0000_0011 DSI13     DSPI_4    DSPI 4 DesSGC_IO.933    I
                                 670    0000_0011 DSI14     DSPI_4    DSPI 4 DesSGC_IO.943    I
                                 671    0000_0011 DSI15     DSPI_4    DSPI 4 DesSGC_IO.953    I
                                 672    0000_0011 DSI16     DSPI_4    DSPI 4 DesSGC_IO.963    I
                                 673    0000_0011 DSI17     DSPI_4    DSPI 4 DesSGC_IO.973    I
                                 674    0000_0011 DSI18     DSPI_4    DSPI 4 DesSGC_IO.983    I
                                 675    0000_0011 DSI19     DSPI_4    DSPI 4 DesSGC_IO.993    I
                                 676    0000_0011 DSI20     DSPI_4    DSPI 4 DesSGC_IO.100    I
                                 677    0000_0011 DSI21     DSPI_4    DSPI 4 DesSGC_IO.101    I
                                 678    0000_0011 DSI22     DSPI_4    DSPI 4 DesSGC_IO.102    I
                                 679    0000_0011 DSI23     DSPI_4    DSPI 4 DesSGC_IO.103    I
                                 680    0000_0011 DSI24     DSPI_4    DSPI 4 DesSGC_IO.104    I
                                 681    0000_0011 DSI25     DSPI_4    DSPI 4 DesSGC_IO.105    I
                                 682    0000_0011 DSI26     DSPI_4    DSPI 4 DesSGC_IO.106    I
                                 683    0000_0011 DSI27     DSPI_4    DSPI 4 DesSGC_IO.107    I
                                 684    0000_0011 DSI28     DSPI_4    DSPI 4 DesSGC_IO.108    I
                                 685    0000_0011 DSI29     DSPI_4    DSPI 4 DesSGC_IO.109    I
                                 686    0000_0011 DSI30     DSPI_4    DSPI 4 DesSGC_IO.110    I
                                 687    0000_0011 DSI31     DSPI_4    DSPI 4 DesSGC_IO.111    I
                                 688    0000_0011 DSI0      DSPI_5    DSPI 5 DesSGC_IO.112    I
                                 689    0000_0011 DSI1      DSPI_5    DSPI 5 DesSGC_IO.113    I
                                 690    0000_0011 DSI2      DSPI_5    DSPI 5 DesSGC_IO.114    I
                                 691    0000_0011 DSI3      DSPI_5    DSPI 5 DesSGC_IO.115    I
                                 692    0000_0011 DSI4      DSPI_5    DSPI 5 DesSGC_IO.116    I
                                 693    0000_0011 DSI5      DSPI_5    DSPI 5 DesSGC_IO.117    I
                                 694    0000_0011 DSI6      DSPI_5    DSPI 5 DesSGC_IO.118    I
                                 695    0000_0011 DSI7      DSPI_5    DSPI 5 DesSGC_IO.119    I
                                 696    0000_0011 DSI8      DSPI_5    DSPI 5 DesSGC_IO.120    I
                                 697    0000_0011 DSI9      DSPI_5    DSPI 5 DesSGC_IO.121    I
                                 698    0000_0011 DSI10     DSPI_5    DSPI 5 DesSGC_IO.122    I
                                 699    0000_0011 DSI11     DSPI_5    DSPI 5 DesSGC_IO.123    I
                                 700    0000_0011 DSI12     DSPI_5    DSPI 5 DesSGC_IO.124    I
                                 701    0000_0011 DSI13     DSPI_5    DSPI 5 DesSGC_IO.125    I
                                 702    0000_0011 DSI14     DSPI_5    DSPI 5 DesSGC_IO.126    I
                                 703    0000_0011 DSI15     DSPI_5    DSPI 5 DesSGC_IO.127    I
                                 704    0000_0011 DSI16     DSPI_5    DSPI 5 DesSGC_IO.128    I
                                 705    0000_0011 DSI17     DSPI_5    DSPI 5 DesSGC_IO.129    I
                                 706    0000_0011 DSI18     DSPI_5    DSPI 5 DesSGC_IO.130    I
                                 707    0000_0011 DSI19     DSPI_5    DSPI 5 DesSGC_IO.131    I
                                 708    0000_0011 DSI20     DSPI_5    DSPI 5 DesSGC_IO.132    I
                                 709    0000_0011 DSI21     DSPI_5    DSPI 5 DesSGC_IO.133    I
                                 710    0000_0011 DSI22     DSPI_5    DSPI 5 DesSGC_IO.134    I
                                 711    0000_0011 DSI23     DSPI_5    DSPI 5 DesSGC_IO.135    I
                                 712    0000_0011 DSI24     DSPI_5    DSPI 5 DesSGC_IO.136    I
                                 713    0000_0011 DSI25     DSPI_5    DSPI 5 DesSGC_IO.137    I
                                 714    0000_0011 DSI26     DSPI_5    DSPI 5 DesSGC_IO.138    I
                                 715    0000_0011 DSI27     DSPI_5    DSPI 5 DesSGC_IO.139    I
                                 716    0000_0011 DSI28     DSPI_5    DSPI 5 DesSGC_IO.140    I
                                 717    0000_0011 DSI29     DSPI_5    DSPI 5 DesSGC_IO.141    I
                                 718    0000_0011 DSI30     DSPI_5    DSPI 5 DesSGC_IO.142    I
                                 719    0000_0011 DSI31     DSPI_5    DSPI 5 DesSGC_IO.143    I
                                 936    0000_0011 DSI32     DSPI_4    DSPI 4 DesSGC_IO.234    I
                                 937    0000_0011 DSI33     DSPI_4    DSPI 4 DesSGC_IO.235    I
                                 938    0000_0011 DSI34     DSPI_4    DSPI 4 DesSGC_IO.236    I
                                 939    0000_0011 DSI35     DSPI_4    DSPI 4 DesSGC_IO.237    I
                                 940    0000_0011 DSI36     DSPI_4    DSPI 4 DesSGC_IO.238    I
                                 941    0000_0011 DSI37     DSPI_4    DSPI 4 DesSGC_IO.239    I
                                 942    0000_0011 DSI38     DSPI_4    DSPI 4 DesSGC_IO.240    I
                                 943    0000_0011 DSI39     DSPI_4    DSPI 4 DesSGC_IO.241    I
                                 944    0000_0011 DSI40     DSPI_4    DSPI 4 DesSGC_IO.242    I
                                 945    0000_0011 DSI41     DSPI_4    DSPI 4 DesSGC_IO.243    I
                                 946    0000_0011 DSI42     DSPI_4    DSPI 4 DesSGC_IO.244    I
                                 947    0000_0011 DSI43     DSPI_4    DSPI 4 DesSGC_IO.245    I
                                 948    0000_0011 DSI44     DSPI_4    DSPI 4 DesSGC_IO.246    I
                                 949    0000_0011 DSI45     DSPI_4    DSPI 4 DesSGC_IO.247    I
                                 950    0000_0011 DSI46     DSPI_4    DSPI 4 DesSGC_IO.248    I
                                 951    0000_0011 DSI47     DSPI_4    DSPI 4 DesSGC_IO.249    I
                                 952    0000_0011 DSI48     DSPI_4    DSPI 4 DesSGC_IO.250    I
                                 953    0000_0011 DSI49     DSPI_4    DSPI 4 DesSGC_IO.251    I
                                 954    0000_0011 DSI50     DSPI_4    DSPI 4 DesSGC_IO.252    I
                                 955    0000_0011 DSI51     DSPI_4    DSPI 4 DesSGC_IO.253    I
                                 956    0000_0011 DSI52     DSPI_4    DSPI 4 DesSGC_IO.254    I
                                 957    0000_0011 DSI53     DSPI_4    DSPI 4 DesSGC_IO.255    I
                                 958    0000_0011 DSI54     DSPI_4    DSPI 4 DesSGC_IO.256    I
                                 959    0000_0011 DSI55     DSPI_4    DSPI 4 DesSGC_IO.257    I
                                 960    0000_0011 DSI56     DSPI_4    DSPI 4 DesSGC_IO.258    I
                                 961    0000_0011 DSI57     DSPI_4    DSPI 4 DesSGC_IO.259    I
                                 962    0000_0011 DSI58     DSPI_4    DSPI 4 DesSGC_IO.260    I
                                 963    0000_0011 DSI59     DSPI_4    DSPI 4 DesSGC_IO.261    I
                                 964    0000_0011 DSI60     DSPI_4    DSPI 4 DesSGC_IO.262    I
                                 965    0000_0011 DSI61     DSPI_4    DSPI 4 DesSGC_IO.263    I
                                 966    0000_0011 DSI62     DSPI_4    DSPI 4 DesSGC_IO.264    I
                                 967    0000_0011 DSI63     DSPI_4    DSPI 4 DesSGC_IO.265    I
                                 513    0000_1011 TIM0_1    GTM       GTM Input SGC_IO.477    I
                                 886    0000_0110 SIN       DSPI_2    DSPI2 SeriSGC_IO.213    I
                                 895    0000_0010 SIN       DSPI_5    DSPI5 SeriSGC_IO.213    I
   33.6   PD[9]                   57    0000_0000 GPIO57    SIUL2-GPIOGeneral Pu        -    I/O        -         -        2,4%      0,8%       62        62        76        76
                                        0000_0101 SDOUT_PSI5PSI5_1    PSI5 channSGC_IO.665    O
                                        0000_1000 TOM0_2    GTM       GTM OutputSGC_IO.668    O
                                        0000_1001 TOM1_2    GTM       GTM OutputSGC_IO.669    O
                                        0000_1010 ATOM2_2   GTM       GTM ARU OuSGC_IO.661    O
                                        0000_1011 ATOM3_2   GTM       GTM ARU OuSGC_IO.661    O
                                 530    0000_1100 TIM2_2    GTM       GTM Input SGC_IO.218    I
                                 514    0000_0011 TIM0_2    GTM       GTM Input SGC_IO.526    I
                                 522    0000_0011 TIM1_2    GTM       GTM Input         -     I
                                 576    0000_0010 BSEXT     ADCSD_ANA_SD0 ADC ExSGC_IO.371    I
                                 792    0000_0010 SENT0     SENT_1    SENT ReceiSGC_IO.164    I
   33.7   PD[10]                  58    0000_0000 GPIO58    SIUL2-GPIOGeneral Pu        -    I/O        -         -        2,5%      0,8%       63        63        77        77
                                        0000_0011 CS7       DSPI_5    DSPI 5 ChiSGC_IO.673    O
                                        0000_0110 CS7       DSPI_2    DSPI 2 ChiSGC_IO.673    O
                                        0000_1000 TOM0_3    GTM       GTM OutputSGC_IO.678    O
                                        0000_1001 TOM1_3    GTM       GTM OutputSGC_IO.679    O
                                        0000_1010 ATOM2_3   GTM       GTM ARU OuSGC_IO.671    O
                                        0000_1011 ATOM3_3   GTM       GTM ARU OuSGC_IO.671    O
                                 531    0000_1100 TIM2_3    GTM       GTM Input SGC_IO.228    I
                                 515    0000_0011 TIM0_3    GTM       GTM Input SGC_IO.626    I
                                 523    0000_0011 TIM1_3    GTM       GTM Input         -     I
   00.6   PD[12]                  60    0000_0000 GPIO60    SIUL2-GPIOGeneral Pu        -    I/O        -         -        4,5%      1,5%       17        17        17        17
                                        0000_0010 SOUT      DSPI_4    DSPI 4 Chi        -    I/O
                                        0000_0100 DECODE_EXTADCSAR_DIGSAR ADC B SGC_IO.634    O
                                        0000_1000 TOM0_13   GTM       GTM OutputSGC_IO.178    O
                                        0000_1001 TOM1_5    GTM       GTM OutputSGC_IO.179    O
                                        0000_1010 ATOM0_5   GTM       GTM ARU OuSGC_IO.171    O
                                        0000_1011 ATOM1_5   GTM       GTM ARU OuSGC_IO.171    O
                                 533    0000_0001 TIM2_5    GTM       GTM Input SGC_IO.244    I
                                 580    0000_0001 BSEXT     ADCSD_ANA_SD2 ADC ExSGC_IO.414    I
                                 793    0000_0001 SENT1     SENT_1    SENT ReceiSGC_IO.165    I
                                 525    0000_1011 TIM1_5    GTM       GTM Input SGC_IO.167    I
                                 892    0000_0010 SIN       DSPI_4    DSPI4 Seri        -     I
                                  -     -         ANP[56]   ADCSAR_DIGSARB ADC c        -     I
                                  -     -         ANP[56]   ADCSAR_DIGSAR6 ADC c        -     I
   00.7   PD[13]                  61    0000_0000 GPIO61    SIUL2-GPIOGeneral Pu        -    I/O        -         -        4,1%      1,4%       18        18        18        18
                                        0000_0010 SCK       DSPI_4    DSPI 4 Ser        -    I/O
                                        0000_0100 DECODE_EXTADCSAR_DIGSAR ADC B SGC_IO.634    O
                                        0000_1000 TOM0_14   GTM       GTM OutputSGC_IO.188    O
                                        0000_1001 TOM1_6    GTM       GTM OutputSGC_IO.189    O
                                        0000_1010 ATOM0_6   GTM       GTM ARU OuSGC_IO.181    O
                                        0000_1011 ATOM1_6   GTM       GTM ARU OuSGC_IO.181    O
                                 534    0000_0001 TIM2_6    GTM       GTM Input SGC_IO.254    I
                                 893    0000_0001 SCK       DSPI_4    DSPI4 Seri        -     I
                                 526    0000_1011 TIM1_6    GTM       GTM Input SGC_IO.177    I
                                  -     -         ANP[53]   ADCSAR_DIGSARB ADC c        -     I
                                  -     -         ANP[53]   ADCSAR_DIGSAR6 ADC c        -     I
   02.0   PD[14]                  62    0000_0000 GPIO62    SIUL2-GPIOGeneral Pu        -    I/O      15,0%     12,5%      3,7%      1,2%       1         1         1         1
                                        0000_0001 M_TTCAN_0_CANSUBSYS TTCAN_0 TrSGC_IO.21     O
                                        0000_0010 TXD       LINFlexD_2LINFlexD 2SGC_IO.22     O
                                        0000_0011 CS1       DSPI_5    DSPI 5 ChiSGC_IO.23     O
                                        0000_0101 SOUT      DSPI_5    DSPI 5 SerSGC_IO.25    I/O
                                        0000_0110 TXD_A     FLEXRAY_0 FlexRay ChSGC_IO.26     O
                                        0000_0111 SOUT      DSPI_5    DSPI 5 Ser        -    I/O
                                        0000_1000 TOM0_8    GTM       GTM OutputSGC_IO.28     O
                                        0000_1001 TOM1_8    GTM       GTM OutputSGC_IO.29     O
                                        0000_1010 ATOM0_0   GTM       GTM ARU OuSGC_IO.210    O
                                        0000_1011 ATOM1_0   GTM       GTM ARU OuSGC_IO.211    O
                                 850    0000_0111 RXD       LINFlexD_2LinFlexD 2SGC_IO.192    I
                                 895    0000_1110 SIN       DSPI_5    DSPI5 SeriSGC_IO.213    I
                                 512    0000_0001 TIM0_0    GTM       GTM Input SGC_IO.321    I
                                 520    0000_0001 TIM1_0    GTM       GTM Input SGC_IO.112    I
   02.1   PD[15]                  63    0000_0000 GPIO63    SIUL2-GPIOGeneral Pu        -    I/O        -         -        3,9%      1,3%       2         2         2         2
                                        0000_0010 TXD       LINFlexD_2LINFlexD 2        -     O
                                        0000_0011 CS2       DSPI_5    DSPI 5 ChiSGC_IO.33     O
                                        0000_0101 SOUT      DSPI_5    DSPI 5 SerSGC_IO.35    I/O
                                        0000_0111 SOUT      DSPI_5    DSPI 5 Ser        -    I/O
                                        0000_1000 TOM0_9    GTM       GTM OutputSGC_IO.38     O
                                        0000_1001 TOM1_9    GTM       GTM OutputSGC_IO.39     O
                                        0000_1010 ATOM0_1   GTM       GTM ARU OuSGC_IO.310    O
                                        0000_1011 ATOM1_1   GTM       GTM ARU OuSGC_IO.311    O
                                 895    0000_1001 SIN       DSPI_5    DSPI5 SeriSGC_IO.213    I
                                 513    0000_0001 TIM0_1    GTM       GTM Input SGC_IO.422    I
                                 521    0000_0001 TIM1_1    GTM       GTM Input SGC_IO.123    I
                                 752    0000_0001 M_TTCAN_0_CANSUBSYS TTCAN_0 ReSGC_IO.146    I
                                 772    0000_0001 RXD_A     FLEXRAY_0 Flexray ReSGC_IO.155    I
                                 850    0000_0001 RXD       LINFlexD_2LinFlexD 2SGC_IO.192    I
                                  -     -         INT16     WKPU      Wake-up Ch        -     I
   00.3   PE[0]                   64    0000_0000 GPIO64    SIUL2-GPIOGeneral Pu        -    I/O        -         -        4,6%      1,5%       14        14        14        14
                                        0000_0010 CS4       DSPI_4    DSPI 4 Chi        -     O
                                        0000_0101 CLKOUT_ADCMC_CGL    Sigma-Delt        -    I/O
                                        0000_1000 TOM0_10   GTM       GTM OutputSGC_IO.148    O
                                        0000_1001 TOM1_2    GTM       GTM OutputSGC_IO.149    O
                                        0000_1010 ATOM0_2   GTM       GTM ARU OuSGC_IO.141    O
                                        0000_1011 ATOM1_2   GTM       GTM ARU OuSGC_IO.141    O
                                 530    0000_0001 TIM2_2    GTM       GTM Input SGC_IO.213    I
                                 790    0000_0001 SENT2     SENT_0    SENT ReceiSGC_IO.162    I
                                 522    0000_1011 TIM1_2    GTM       GTM Input SGC_IO.137    I
                                 583    0000_0010 CLKEXT    ADCSD_ANA_SD3 ADC ExSGC_IO.441    I
                                 820    0000_0010 SDIN_PSI5_PSI5_1    PSI5 1 SenSGC_IO.180    I
                                  -     -         ANP[59]   ADCSAR_DIGSARB ADC c        -     I
                                  -     -         ANP[59]   ADCSAR_DIGSAR6 ADC c        -     I
                                  -     -         INT18     WKPU      Wake-up Ch        -     I
   00.4   PE[1]                   65    0000_0000 GPIO65    SIUL2-GPIOGeneral Pu        -    I/O        -         -        4,6%      1,5%       15        15        15        15
                                        0000_0010 CS0       DSPI_4    DSPI 4 ChiSGC_IO.152   I/O
                                        0000_0101 SDOUT_PSI5PSI5_1    PSI5 channSGC_IO.155    O
                                        0000_1000 TOM0_11   GTM       GTM OutputSGC_IO.158    O
                                        0000_1001 TOM1_3    GTM       GTM OutputSGC_IO.159    O
                                        0000_1010 ATOM0_3   GTM       GTM ARU OuSGC_IO.151    O
                                        0000_1011 ATOM1_3   GTM       GTM ARU OuSGC_IO.151    O
                                 531    0000_0001 TIM2_3    GTM       GTM Input SGC_IO.224    I
                                 791    0000_0001 SENT3     SENT_0    SENT ReceiSGC_IO.163    I
                                 894    0000_0001 CS0       DSPI_4    DSPI4 Slav        -     I
                                 523    0000_1011 TIM1_3    GTM       GTM Input SGC_IO.147    I
                                 582    0000_0010 BSEXT     ADCSD_ANA_SD3 ADC ExSGC_IO.431    I
                                  -     -         ANP[58]   ADCSAR_DIGSARB ADC c        -     I
                                  -     -         ANP[58]   ADCSAR_DIGSAR6 ADC c        -     I
   00.5   PE[2]                   66    0000_0000 GPIO66    SIUL2-GPIOGeneral Pu        -    I/O        -         -        4,5%      1,5%       16        16        16        16
                                        0000_0010 SOUT      DSPI_4    DSPI 4 Chi        -    I/O
                                        0000_0101 CLKOUT_ADCMC_CGL    Sigma-Delt        -    I/O
                                        0000_1000 TOM0_12   GTM       GTM OutputSGC_IO.168    O
                                        0000_1001 TOM1_4    GTM       GTM OutputSGC_IO.169    O
                                        0000_1010 ATOM0_4   GTM       GTM ARU OuSGC_IO.161    O
                                        0000_1011 ATOM1_4   GTM       GTM ARU OuSGC_IO.161    O
                                 532    0000_0001 TIM2_4    GTM       GTM Input SGC_IO.234    I
                                 581    0000_0001 CLKEXT    ADCSD_ANA_SD2 ADC ExSGC_IO.424    I
                                 792    0000_0001 SENT0     SENT_1    SENT ReceiSGC_IO.164    I
                                 892    0000_0001 SIN       DSPI_4    DSPI4 Seri        -     I
                                 524    0000_1011 TIM1_4    GTM       GTM Input SGC_IO.157    I
                                  -     -         ANP[57]   ADCSAR_DIGSARB ADC c        -     I
                                  -     -         ANP[57]   ADCSAR_DIGSAR6 ADC c        -     I
   00.8   PE[3]                   67    0000_0000 GPIO67    SIUL2-GPIOGeneral Pu        -    I/O        -         -        4,0%      1,3%       19        19        19        19
                                        0000_0010 CS6       DSPI_4    DSPI 4 Chi        -     O
                                        0000_0011 CS6       DSPI_5    DSPI 5 ChiSGC_IO.193    O
                                        0000_0100 DECODE_EXTADCSAR_DIGSAR ADC B SGC_IO.634    O
                                        0000_1000 TOM0_15   GTM       GTM OutputSGC_IO.198    O
                                        0000_1001 TOM1_7    GTM       GTM OutputSGC_IO.199    O
                                        0000_1010 ATOM0_7   GTM       GTM ARU OuSGC_IO.191    O
                                        0000_1011 ATOM1_7   GTM       GTM ARU OuSGC_IO.191    O
                                 535    0000_0001 TIM2_7    GTM       GTM Input SGC_IO.264    I
                                 527    0000_1011 TIM1_7    GTM       GTM Input SGC_IO.187    I
                                  -     -         ANP[52]   ADCSAR_DIGSARB ADC c        -     I
                                  -     -         ANP[52]   ADCSAR_DIGSAR6 ADC c        -     I
   00.9   PE[4]                   68    0000_0000 GPIO68    SIUL2-GPIOGeneral Pu        -    I/O        -         -        3,9%      1,3%       20        20        20        20
                                        0000_0010 CS7       DSPI_4    DSPI 4 Chi        -     O
                                        0000_0011 CS7       DSPI_5    DSPI 5 ChiSGC_IO.203    O
                                        0000_0101 CLKOUT_ADCMC_CGL    Sigma-Delt        -    I/O
                                        0000_1000 TOM0_0    GTM       GTM OutputSGC_IO.208    O
                                        0000_1001 TOM1_0    GTM       GTM OutputSGC_IO.209    O
                                        0000_1010 ATOM2_0   GTM       GTM ARU OuSGC_IO.201    O
                                        0000_1011 ATOM3_0   GTM       GTM ARU OuSGC_IO.201    O
                                 577    0000_0011 CLKEXT    ADCSD_ANA_SD0 ADC ExSGC_IO.382    I
                                 528    0000_1011 TIM2_0    GTM       GTM Input SGC_IO.197    I
                                 512    0000_0010 TIM0_0    GTM       GTM Input SGC_IO.310    I
                                 520    0000_0010 TIM1_0    GTM       GTM Input         -     I
                                  -     -         ANP[51]   ADCSAR_DIGSARB ADC c        -     I
                                  -     -         ANP[51]   ADCSAR_DIGSAR6 ADC c        -     I
   20.8   PE[5]                   69    0000_0000 GPIO69    SIUL2-GPIOGeneral Pu        -    I/O        -       16,5%      5,0%      1,7%      102       102       126       126
                                        0000_0001 M_TTCAN_0_CANSUBSYS TTCAN_0 TrSGC_IO.131    O
                                        0000_0011 CS0       DSPI_0    DSPI 0 ChiSGC_IO.131   I/O
                                        0000_0100 CS0       DSPI_1    DSPI 1 ChiSGC_IO.131   I/O
                                        0000_1000 TOM1_7    GTM       GTM OutputSGC_IO.131    O
                                        0000_1001 TOM0_7    GTM       GTM OutputSGC_IO.131    O
                                        0000_1010 ATOM0_7   GTM       GTM ARU OuSGC_IO.131    O
                                        0000_1011 ATOM2_7   GTM       GTM ARU OuSGC_IO.131    O
                                 519    0000_0101 TIM0_7    GTM       GTM Input SGC_IO.105    I
                                 527    0000_0101 TIM1_7    GTM       GTM Input SGC_IO.185    I
                                 863    0000_0101 RXD       LINFlexD_1LinFlexD 1        -     I
                                 882    0000_0011 CS0       DSPI_0    DSPI0 SlavSGC_IO.200    I
                                 885    0000_0010 CS0       DSPI_1    DSPI1 SlavSGC_IO.203    I
   20.9   PE[6]                   70    0000_0000 GPIO70    SIUL2-GPIOGeneral Pu        -    I/O        -         -        4,7%      1,6%      103       103       127       127
                                        0000_0011 CS1       DSPI_0    DSPI 0 ChiSGC_IO.132    O
                                        0000_0100 CS1       DSPI_1    DSPI 1 ChiSGC_IO.132    O
                                        0000_1000 TOM1_13   GTM       GTM OutputSGC_IO.132    O
                                        0000_1001 TOM0_13   GTM       GTM OutputSGC_IO.132    O
                                        0000_1010 ATOM1_5   GTM       GTM ARU OuSGC_IO.132    O
                                        0000_1011 ATOM2_5   GTM       GTM ARU OuSGC_IO.132    O
                                 525    0000_1100 TIM1_5    GTM       GTM Input SGC_IO.168    I
                                 533    0000_0011 TIM2_5    GTM       GTM Input SGC_IO.242    I
                                 849    0000_0001 RXD       LINFlexD_1LinFlexD 1SGC_IO.191    I
  20.10   PE[7]                   71    0000_0000 GPIO71    SIUL2-GPIOGeneral Pu        -    I/O        -       15,0%      4,5%      1,5%      104       104       128       128
                                        0000_0010 TXD       LINFlexD_1LINFlexD 1SGC_IO.133    O
                                        0000_0011 CS6       DSPI_0    DSPI 0 ChiSGC_IO.133    O
                                        0000_0100 CS7       DSPI_2    DSPI 2 ChiSGC_IO.133    O
                                        0000_1000 TOM1_14   GTM       GTM OutputSGC_IO.133    O
                                        0000_1001 TOM0_14   GTM       GTM OutputSGC_IO.133    O
                                        0000_1010 ATOM1_6   GTM       GTM ARU OuSGC_IO.133    O
                                        0000_1011 ATOM2_6   GTM       GTM ARU OuSGC_IO.133    O
                                 526    0000_1100 TIM1_6    GTM       GTM Input SGC_IO.178    I
                                 534    0000_0011 TIM2_6    GTM       GTM Input SGC_IO.252    I
  20.13   PE[8]                   72    0000_0000 GPIO72    SIUL2-GPIOGeneral Pu        -    I/O        -       12,2%      3,7%      1,2%      107       107       131       131
                                        0000_0011 CS2       DSPI_0    DSPI 0 ChiSGC_IO.136    O
                                        0000_0100 CS2       DSPI_1    DSPI 1 ChiSGC_IO.136    O
                                        0000_1000 TOM1_1    GTM       GTM OutputSGC_IO.136    O
                                        0000_1001 TOM0_9    GTM       GTM OutputSGC_IO.136    O
                                        0000_1010 ATOM1_1   GTM       GTM ARU OuSGC_IO.136    O
                                        0000_1011 ATOM2_1   GTM       GTM ARU OuSGC_IO.136    O
                                 882    0000_0001 CS0       DSPI_0    DSPI0 SlavSGC_IO.200    I
                                 521    0000_1101 TIM1_1    GTM       GTM Input SGC_IO.128    I
                                 529    0000_0100 TIM2_1    GTM       GTM Input SGC_IO.204    I
                                  -     -         INT17     WKPU      Wake-up Ch        -     I
  20.14   PE[9]                   73    0000_0000 GPIO73    SIUL2-GPIOGeneral Pu        -    I/O        -        9,6%      2,9%      1,0%      108       108       132       132
                                        0000_0011 SOUT      DSPI_0    DSPI 0 SerSGC_IO.137   I/O
                                        0000_0101 DEBUG_0   FLEXRAY_0 FlexRay_0         -     O
                                        0000_1000 TOM1_2    GTM       GTM OutputSGC_IO.137    O
                                        0000_1001 TOM0_10   GTM       GTM OutputSGC_IO.137    O
                                        0000_1010 ATOM1_2   GTM       GTM ARU OuSGC_IO.137    O
                                        0000_1011 ATOM2_2   GTM       GTM ARU OuSGC_IO.137    O
                                 530    0000_0011 TIM2_2    GTM       GTM Input SGC_IO.212    I
                                 522    0000_1101 TIM1_2    GTM       GTM Input SGC_IO.138    I
                                 880    0000_0010 SIN       DSPI_0    DSPI0 SeriSGC_IO.198    I
   14.3   PE[10]                  74    0000_0000 GPIO74    SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,2%      0,4%      121       121       145       145
                                        0000_0010 TXD       LINFlexD_2LINFlexD 2SGC_IO.149    O
                                        0000_0100 CS3       DSPI_2    DSPI 2 ChiSGC_IO.149    O
                                        0000_0101 SOUT      DSPI_5    DSPI 5 SerSGC_IO.149   I/O
                                        0000_0110 DEBUG_1   FLEXRAY_0  FlexRay_0        -     O
                                        0000_1000 TOM0_6    GTM       GTM OutputSGC_IO.149    O
                                        0000_1001 TOM1_6    GTM       GTM OutputSGC_IO.149    O
                                        0000_1010 ATOM0_2   GTM       GTM ARU OuSGC_IO.149    O
                                        0000_1011 ATOM3_2   GTM       GTM ARU OuSGC_IO.149    O
                                 862    0000_0001 RXD       LINFlexD_1LinFlexD 1SGC_IO.194    I
                                 518    0000_0110 TIM0_6    GTM       GTM Input SGC_IO.969    I
                                 526    0000_0110 TIM1_6    GTM       GTM Input SGC_IO.177    I
                                 848    0000_0110 RXD       LINFlexD_0LinFlexD 0        -     I
                                 608    0000_1011 IND_INJECTADCSAR_DIGSAR ADC0 iSGC_IO.517    I
                                 610    0000_1011 IND_INJECTADCSAR_DIGSAR ADC2 iSGC_IO.537    I
                                 612    0000_1011 IND_INJECTADCSAR_DIGSAR ADC4 iSGC_IO.557    I
                                 614    0000_1011 IND_INJECTADCSAR_DIGSAR ADC6 iSGC_IO.578    I
                                 624    0000_1011 IND_START_ADCSAR_DIGSAR ADC0 nSGC_IO.618    I
                                 626    0000_1011 IND_START_ADCSAR_DIGSAR ADC2 nSGC_IO.638    I
                                 628    0000_1011 IND_START_ADCSAR_DIGSAR ADC4 nSGC_IO.658    I
                                 630    0000_1011 IND_START_ADCSAR_DIGSAR ADC6 nSGC_IO.678    I
                                 638    0000_1011 IND_INJECTADCSAR_DIGSAR ADCB iSGC_IO.708    I
                                 639    0000_1011 IND_START_ADCSAR_DIGSAR ADCB nSGC_IO.718    I
                                 968    0000_1011 REQ0      SIUL      interrupt SGC_IO.267    I
                                 969    0000_1011 REQ1      SIUL      interrupt SGC_IO.268    I
                                 970    0000_1011 REQ2      SIUL      interrupt SGC_IO.269    I
                                 971    0000_1011 REQ3      SIUL      interrupt SGC_IO.270    I
                                 850    0000_0010 RXD       LINFlexD_2LinFlexD 2SGC_IO.192    I
                                 895    0000_0011 SIN       DSPI_5    DSPI5 SeriSGC_IO.213    I
                                  -         -     REQ10     SIUL      interrupt SGC_IO.279    I
   14.4   PE[11]                  75    0000_0000 GPIO75    SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,3%      0,4%      122       122       146       146
                                        0000_0010 TXD       LINFlexD_1LINFlexD 1        -     O
                                        0000_0101 DEBUG_2   FLEXRAY_0  FlexRay_0        -     O
                                        0000_1000 TOM0_7    GTM       GTM OutputSGC_IO.150    O
                                        0000_1001 TOM1_7    GTM       GTM OutputSGC_IO.150    O
                                        0000_1010 ATOM0_1   GTM       GTM ARU OuSGC_IO.150    O
                                        0000_1011 ATOM3_1   GTM       GTM ARU OuSGC_IO.150    O
                                 519    0000_0110 TIM0_7    GTM       GTM Input SGC_IO.106    I
                                 527    0000_0110 TIM1_7    GTM       GTM Input SGC_IO.187    I
   11.2   PE[12]                  76    0000_0000 GPIO76    SIUL2-GPIOGeneral Pu        -    I/O       7,7%      6,4%      1,9%      0,6%      132       132       160       160
                                        0000_0001 FEC_TDATA1ETHERNET  Ethernet (SGC_IO.165    O
                                        0000_0010 CS1       DSPI_4    DSPI 4 ChiSGC_IO.165    O
                                        0000_0011 CS5       DSPI_0    DSPI 0 ChiSGC_IO.165    O
                                        0000_0100 CS5       DSPI_1    DSPI 1 ChiSGC_IO.165    O
                                        0000_0101 DEBUG_3   FLEXRAY_0  FlexRay_0        -     O
                                        0000_1000 TOM0_8    GTM       GTM OutputSGC_IO.165    O
                                        0000_1001 TOM1_1    GTM       GTM OutputSGC_IO.165    O
                                        0000_1010 ATOM2_1   GTM       GTM ARU OuSGC_IO.165    O
                                        0000_1011 ATOM3_1   GTM       GTM ARU OuSGC_IO.165    O
                                 529    0000_0101 TIM2_1    GTM       GTM Input         -     I
                                 521    0000_1111 TIM1_1    GTM       GTM Input SGC_IO.128    I
   33.5   PF[0]                   80    0000_0000 GPIO80    SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,8%      0,6%       61        61        75        75
                                        0000_0011 CS7       DSPI_0    DSPI 0 ChiSGC_IO.653    O
                                        0000_0100 CS7       DSPI_1    DSPI 1 ChiSGC_IO.654    O
                                        0000_0101 CLKOUT_ADCMC_CGL    Sigma-Delt        -    I/O
                                        0000_1000 TOM0_1    GTM       GTM OutputSGC_IO.658    O
                                        0000_1001 TOM1_1    GTM       GTM OutputSGC_IO.659    O
                                        0000_1010 ATOM2_1   GTM       GTM ARU OuSGC_IO.651    O
                                        0000_1011 ATOM3_1   GTM       GTM ARU OuSGC_IO.651    O
                                 529    0000_1100 TIM2_1    GTM       GTM Input SGC_IO.208    I
                                 513    0000_0011 TIM0_1    GTM       GTM Input SGC_IO.426    I
                                 521    0000_0011 TIM1_1    GTM       GTM Input         -     I
                                 820    0000_0100 SDIN_PSI5_PSI5_1    PSI5 1 SenSGC_IO.180    I
                                 577    0000_0010 CLKEXT    ADCSD_ANA_SD0 ADC ExSGC_IO.381    I
                                 793    0000_0010 SENT1     SENT_1    SENT ReceiSGC_IO.165    I
   33.4   PF[1]                   81    0000_0000 GPIO81    SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,6%      0,5%       60        60        74        74
                                        0000_0101 SDOUT_PSI5PSI5_1    PSI5 channSGC_IO.645    O
                                        0000_1000 TOM0_0    GTM       GTM OutputSGC_IO.648    O
                                        0000_1001 TOM1_0    GTM       GTM OutputSGC_IO.649    O
                                        0000_1010 ATOM2_0   GTM       GTM ARU OuSGC_IO.641    O
                                        0000_1011 ATOM3_0   GTM       GTM ARU OuSGC_IO.641    O
                                 528    0000_1100 TIM2_0    GTM       GTM Input SGC_IO.198    I
                                 512    0000_0011 TIM0_0    GTM       GTM Input SGC_IO.326    I
                                 520    0000_0011 TIM1_0    GTM       GTM Input         -     I
                                 576    0000_0100 BSEXT     ADCSD_ANA_SD0 ADC ExSGC_IO.374    I
   10.6   PF[2]                   82    0000_0000 GPIO82    SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,2%      0,4%      144       144       174       174
                                        0000_0010 SCK       DSPI_5    DSPI 5 SerSGC_IO.177   I/O
                                        0000_0011 SOUT      DSPI_5    DSPI 5 SerSGC_IO.177   I/O
                                        0000_0100 SOUT      DSPI_1    DSPI 1 SerSGC_IO.177   I/O
                                        0000_1000 TOM0_3    GTM       GTM OutputSGC_IO.177    O
                                        0000_1001 TOM1_11   GTM       GTM OutputSGC_IO.177    O
                                        0000_1010 ATOM1_3   GTM       GTM ARU OuSGC_IO.177    O
                                        0000_1011 ATOM0_3   GTM       GTM ARU OuSGC_IO.177    O
                                 895    0000_1100 SIN       DSPI_5    DSPI5 SeriSGC_IO.213    I
                                 883    0000_1010 SIN       DSPI_1    DSPI1 SeriSGC_IO.201    I
                                 515    0000_1000 TIM0_3    GTM       GTM Input SGC_IO.672    I
                                 523    0000_1000 TIM1_3    GTM       GTM Input SGC_IO.147    I
                                 896    0000_1000 SCK       DSPI_5    DSPI5 SeriSGC_IO.214    I
                                 608    0000_0110 IND_INJECTADCSAR_DIGSAR ADC0 i        -     I
                                 610    0000_0110 IND_INJECTADCSAR_DIGSAR ADC2 i        -     I
                                 612    0000_0110 IND_INJECTADCSAR_DIGSAR ADC4 i        -     I
                                 614    0000_0110 IND_INJECTADCSAR_DIGSAR ADC6 i        -     I
                                 624    0000_0110 IND_START_ADCSAR_DIGSAR ADC0 n        -     I
                                 626    0000_0110 IND_START_ADCSAR_DIGSAR ADC2 n        -     I
                                 628    0000_0110 IND_START_ADCSAR_DIGSAR ADC4 n        -     I
                                 630    0000_0110 IND_START_ADCSAR_DIGSAR ADC6 n        -     I
                                 638    0000_0110 IND_INJECTADCSAR_DIGSAR ADCB i        -     I
                                 639    0000_0110 IND_START_ADCSAR_DIGSAR ADCB n        -     I
                                 850    0000_0110 RXD       LINFlexD_2LinFlexD 2SGC_IO.192    I
                                 968    0000_0110 REQ0      SIUL      interrupt         -     I
                                 969    0000_0110 REQ1      SIUL      interrupt         -     I
                                 970    0000_0110 REQ2      SIUL      interrupt         -     I
                                 971    0000_0110 REQ3      SIUL      interrupt         -     I
                                  -     -         REQ5      SIUL      -                 -     I
   10.5   PF[3]                   83    0000_0000 GPIO83    SIUL2-GPIOGeneral Pu        -    I/O        -         -        0,7%      0,2%      143       143       173       173
                                        0000_0010 TXD       LINFlexD_2LINFlexD 2SGC_IO.176    O
                                        0000_0011 CS0       DSPI_5    DSPI 5 ChiSGC_IO.176   I/O
                                        0000_0100 CS1       DSPI_1    DSPI 1 ChiSGC_IO.176   I/O
                                        0000_0101 SOUT      DSPI_5    DSPI 5 SerSGC_IO.176   I/O
                                        0000_1000 TOM0_2    GTM       GTM OutputSGC_IO.176    O
                                        0000_1001 TOM1_10   GTM       GTM OutputSGC_IO.176    O
                                        0000_1010 ATOM1_2   GTM       GTM ARU OuSGC_IO.176    O
                                        0000_1011 ATOM0_2   GTM       GTM ARU OuSGC_IO.176    O
                                 514    0000_1001 TIM0_2    GTM       GTM Input SGC_IO.574    I
                                 522    0000_1001 TIM1_2    GTM       GTM Input SGC_IO.137    I
                                 897    0000_0110 CS0       DSPI_5    DSPI5 Slav        -     I
                                 656    0000_0100 DSI0      DSPI_4    DSPI 4 DesSGC_IO.804    I
                                 657    0000_0100 DSI1      DSPI_4    DSPI 4 DesSGC_IO.814    I
                                 658    0000_0100 DSI2      DSPI_4    DSPI 4 DesSGC_IO.824    I
                                 659    0000_0100 DSI3      DSPI_4    DSPI 4 DesSGC_IO.834    I
                                 660    0000_0100 DSI4      DSPI_4    DSPI 4 DesSGC_IO.844    I
                                 661    0000_0100 DSI5      DSPI_4    DSPI 4 DesSGC_IO.854    I
                                 662    0000_0100 DSI6      DSPI_4    DSPI 4 DesSGC_IO.864    I
                                 663    0000_0100 DSI7      DSPI_4    DSPI 4 DesSGC_IO.874    I
                                 664    0000_0100 DSI8      DSPI_4    DSPI 4 DesSGC_IO.884    I
                                 665    0000_0100 DSI9      DSPI_4    DSPI 4 DesSGC_IO.894    I
                                 666    0000_0100 DSI10     DSPI_4    DSPI 4 DesSGC_IO.904    I
                                 667    0000_0100 DSI11     DSPI_4    DSPI 4 DesSGC_IO.914    I
                                 668    0000_0100 DSI12     DSPI_4    DSPI 4 DesSGC_IO.924    I
                                 669    0000_0100 DSI13     DSPI_4    DSPI 4 DesSGC_IO.934    I
                                 670    0000_0100 DSI14     DSPI_4    DSPI 4 DesSGC_IO.944    I
                                 671    0000_0100 DSI15     DSPI_4    DSPI 4 DesSGC_IO.954    I
                                 672    0000_0100 DSI16     DSPI_4    DSPI 4 DesSGC_IO.964    I
                                 673    0000_0100 DSI17     DSPI_4    DSPI 4 DesSGC_IO.974    I
                                 674    0000_0100 DSI18     DSPI_4    DSPI 4 DesSGC_IO.984    I
                                 675    0000_0100 DSI19     DSPI_4    DSPI 4 DesSGC_IO.994    I
                                 676    0000_0100 DSI20     DSPI_4    DSPI 4 DesSGC_IO.100    I
                                 677    0000_0100 DSI21     DSPI_4    DSPI 4 DesSGC_IO.101    I
                                 678    0000_0100 DSI22     DSPI_4    DSPI 4 DesSGC_IO.102    I
                                 679    0000_0100 DSI23     DSPI_4    DSPI 4 DesSGC_IO.103    I
                                 680    0000_0100 DSI24     DSPI_4    DSPI 4 DesSGC_IO.104    I
                                 681    0000_0100 DSI25     DSPI_4    DSPI 4 DesSGC_IO.105    I
                                 682    0000_0100 DSI26     DSPI_4    DSPI 4 DesSGC_IO.106    I
                                 683    0000_0100 DSI27     DSPI_4    DSPI 4 DesSGC_IO.107    I
                                 684    0000_0100 DSI28     DSPI_4    DSPI 4 DesSGC_IO.108    I
                                 685    0000_0100 DSI29     DSPI_4    DSPI 4 DesSGC_IO.109    I
                                 686    0000_0100 DSI30     DSPI_4    DSPI 4 DesSGC_IO.110    I
                                 687    0000_0100 DSI31     DSPI_4    DSPI 4 DesSGC_IO.111    I
                                 688    0000_0100 DSI0      DSPI_5    DSPI 5 DesSGC_IO.112    I
                                 689    0000_0100 DSI1      DSPI_5    DSPI 5 DesSGC_IO.113    I
                                 690    0000_0100 DSI2      DSPI_5    DSPI 5 DesSGC_IO.114    I
                                 691    0000_0100 DSI3      DSPI_5    DSPI 5 DesSGC_IO.115    I
                                 692    0000_0100 DSI4      DSPI_5    DSPI 5 DesSGC_IO.116    I
                                 693    0000_0100 DSI5      DSPI_5    DSPI 5 DesSGC_IO.117    I
                                 694    0000_0100 DSI6      DSPI_5    DSPI 5 DesSGC_IO.118    I
                                 695    0000_0100 DSI7      DSPI_5    DSPI 5 DesSGC_IO.119    I
                                 696    0000_0100 DSI8      DSPI_5    DSPI 5 DesSGC_IO.120    I
                                 697    0000_0100 DSI9      DSPI_5    DSPI 5 DesSGC_IO.121    I
                                 698    0000_0100 DSI10     DSPI_5    DSPI 5 DesSGC_IO.122    I
                                 699    0000_0100 DSI11     DSPI_5    DSPI 5 DesSGC_IO.123    I
                                 700    0000_0100 DSI12     DSPI_5    DSPI 5 DesSGC_IO.124    I
                                 701    0000_0100 DSI13     DSPI_5    DSPI 5 DesSGC_IO.125    I
                                 702    0000_0100 DSI14     DSPI_5    DSPI 5 DesSGC_IO.126    I
                                 703    0000_0100 DSI15     DSPI_5    DSPI 5 DesSGC_IO.127    I
                                 704    0000_0100 DSI16     DSPI_5    DSPI 5 DesSGC_IO.128    I
                                 705    0000_0100 DSI17     DSPI_5    DSPI 5 DesSGC_IO.129    I
                                 706    0000_0100 DSI18     DSPI_5    DSPI 5 DesSGC_IO.130    I
                                 707    0000_0100 DSI19     DSPI_5    DSPI 5 DesSGC_IO.131    I
                                 708    0000_0100 DSI20     DSPI_5    DSPI 5 DesSGC_IO.132    I
                                 709    0000_0100 DSI21     DSPI_5    DSPI 5 DesSGC_IO.133    I
                                 710    0000_0100 DSI22     DSPI_5    DSPI 5 DesSGC_IO.134    I
                                 711    0000_0100 DSI23     DSPI_5    DSPI 5 DesSGC_IO.135    I
                                 712    0000_0100 DSI24     DSPI_5    DSPI 5 DesSGC_IO.136    I
                                 713    0000_0100 DSI25     DSPI_5    DSPI 5 DesSGC_IO.137    I
                                 714    0000_0100 DSI26     DSPI_5    DSPI 5 DesSGC_IO.138    I
                                 715    0000_0100 DSI27     DSPI_5    DSPI 5 DesSGC_IO.139    I
                                 716    0000_0100 DSI28     DSPI_5    DSPI 5 DesSGC_IO.140    I
                                 717    0000_0100 DSI29     DSPI_5    DSPI 5 DesSGC_IO.141    I
                                 718    0000_0100 DSI30     DSPI_5    DSPI 5 DesSGC_IO.142    I
                                 719    0000_0100 DSI31     DSPI_5    DSPI 5 DesSGC_IO.143    I
                                 936    0000_0100 DSI32     DSPI_4    DSPI 4 DesSGC_IO.234    I
                                 937    0000_0100 DSI33     DSPI_4    DSPI 4 DesSGC_IO.235    I
                                 938    0000_0100 DSI34     DSPI_4    DSPI 4 DesSGC_IO.236    I
                                 939    0000_0100 DSI35     DSPI_4    DSPI 4 DesSGC_IO.237    I
                                 940    0000_0100 DSI36     DSPI_4    DSPI 4 DesSGC_IO.238    I
                                 941    0000_0100 DSI37     DSPI_4    DSPI 4 DesSGC_IO.239    I
                                 942    0000_0100 DSI38     DSPI_4    DSPI 4 DesSGC_IO.240    I
                                 943    0000_0100 DSI39     DSPI_4    DSPI 4 DesSGC_IO.241    I
                                 944    0000_0100 DSI40     DSPI_4    DSPI 4 DesSGC_IO.242    I
                                 945    0000_0100 DSI41     DSPI_4    DSPI 4 DesSGC_IO.243    I
                                 946    0000_0100 DSI42     DSPI_4    DSPI 4 DesSGC_IO.244    I
                                 947    0000_0100 DSI43     DSPI_4    DSPI 4 DesSGC_IO.245    I
                                 948    0000_0100 DSI44     DSPI_4    DSPI 4 DesSGC_IO.246    I
                                 949    0000_0100 DSI45     DSPI_4    DSPI 4 DesSGC_IO.247    I
                                 950    0000_0100 DSI46     DSPI_4    DSPI 4 DesSGC_IO.248    I
                                 951    0000_0100 DSI47     DSPI_4    DSPI 4 DesSGC_IO.249    I
                                 952    0000_0100 DSI48     DSPI_4    DSPI 4 DesSGC_IO.250    I
                                 953    0000_0100 DSI49     DSPI_4    DSPI 4 DesSGC_IO.251    I
                                 954    0000_0100 DSI50     DSPI_4    DSPI 4 DesSGC_IO.252    I
                                 955    0000_0100 DSI51     DSPI_4    DSPI 4 DesSGC_IO.253    I
                                 956    0000_0100 DSI52     DSPI_4    DSPI 4 DesSGC_IO.254    I
                                 957    0000_0100 DSI53     DSPI_4    DSPI 4 DesSGC_IO.255    I
                                 958    0000_0100 DSI54     DSPI_4    DSPI 4 DesSGC_IO.256    I
                                 959    0000_0100 DSI55     DSPI_4    DSPI 4 DesSGC_IO.257    I
                                 960    0000_0100 DSI56     DSPI_4    DSPI 4 DesSGC_IO.258    I
                                 961    0000_0100 DSI57     DSPI_4    DSPI 4 DesSGC_IO.259    I
                                 962    0000_0100 DSI58     DSPI_4    DSPI 4 DesSGC_IO.260    I
                                 963    0000_0100 DSI59     DSPI_4    DSPI 4 DesSGC_IO.261    I
                                 964    0000_0100 DSI60     DSPI_4    DSPI 4 DesSGC_IO.262    I
                                 965    0000_0100 DSI61     DSPI_4    DSPI 4 DesSGC_IO.263    I
                                 966    0000_0100 DSI62     DSPI_4    DSPI 4 DesSGC_IO.264    I
                                 967    0000_0100 DSI63     DSPI_4    DSPI 4 DesSGC_IO.265    I
   10.1   PF[4]                   84    0000_0000 GPIO84    SIUL2-GPIOGeneral Pu        -    I/O       2,1%      1,8%      0,5%      0,2%      140       140       169       169
                                        0000_0010 CS1       DSPI_4    DSPI 4 ChiSGC_IO.173    O
                                        0000_0100 SOUT      DSPI_1    DSPI 1 SerSGC_IO.173   I/O
                                        0000_1000 TOM0_1    GTM       GTM OutputSGC_IO.173    O
                                        0000_1001 TOM1_9    GTM       GTM OutputSGC_IO.173    O
                                        0000_1010 ATOM1_1   GTM       GTM ARU OuSGC_IO.173    O
                                        0000_1011 ATOM0_1   GTM       GTM ARU OuSGC_IO.173    O
                                 513    0000_1001 TIM0_1    GTM       GTM Input SGC_IO.473    I
                                 521    0000_1001 TIM1_1    GTM       GTM Input SGC_IO.127    I
                                 883    0000_0011 SIN       DSPI_1    DSPI1 SeriSGC_IO.201    I
   10.2   PF[5]                   85    0000_0000 GPIO85    SIUL2-GPIOGeneral Pu        -    I/O        -        1,3%      0,4%      0,1%      141       141       170       170
                                        0000_0010 CS0       DSPI_4    DSPI 4 ChiSGC_IO.174   I/O
                                        0000_0100 SCK       DSPI_1    DSPI 1 SerSGC_IO.174   I/O
                                        0000_1000 TOM0_2    GTM       GTM OutputSGC_IO.174    O
                                        0000_1001 TOM1_10   GTM       GTM OutputSGC_IO.174    O
                                        0000_1010 ATOM1_2   GTM       GTM ARU OuSGC_IO.174    O
                                        0000_1011 ATOM0_2   GTM       GTM ARU OuSGC_IO.174    O
                                 894    0000_0111 CS0       DSPI_4    DSPI4 Slav        -     I
                                 848    0000_0101 RXD       LINFlexD_0LinFlexD 0        -     I
                                 608    0000_0011 IND_INJECTADCSAR_DIGSAR ADC0 iSGC_IO.512    I
                                 610    0000_0011 IND_INJECTADCSAR_DIGSAR ADC2 iSGC_IO.532    I
                                 612    0000_0011 IND_INJECTADCSAR_DIGSAR ADC4 iSGC_IO.552    I
                                 614    0000_0011 IND_INJECTADCSAR_DIGSAR ADC6 iSGC_IO.572    I
                                 624    0000_0011 IND_START_ADCSAR_DIGSAR ADC0 nSGC_IO.612    I
                                 626    0000_0011 IND_START_ADCSAR_DIGSAR ADC2 nSGC_IO.632    I
                                 628    0000_0011 IND_START_ADCSAR_DIGSAR ADC4 nSGC_IO.652    I
                                 630    0000_0011 IND_START_ADCSAR_DIGSAR ADC6 nSGC_IO.672    I
                                 638    0000_0011 IND_INJECTADCSAR_DIGSAR ADCB iSGC_IO.702    I
                                 639    0000_0011 IND_START_ADCSAR_DIGSAR ADCB nSGC_IO.712    I
                                 862    0000_0011 RXD       LINFlexD_1LinFlexD 1SGC_IO.194    I
                                 968    0000_0011 REQ0      SIUL      interrupt SGC_IO.267    I
                                 969    0000_0011 REQ1      SIUL      interrupt SGC_IO.268    I
                                 970    0000_0011 REQ2      SIUL      interrupt SGC_IO.269    I
                                 971    0000_0011 REQ3      SIUL      interrupt SGC_IO.270    I
                                 514    0000_1000 TIM0_2    GTM       GTM Input SGC_IO.572    I
                                 522    0000_1000 TIM1_2    GTM       GTM Input SGC_IO.137    I
                                 884    0000_0010 SCK       DSPI_1    DSPI1 Seri        -     I
   32.0   PF[6]                   86    0000_0000 GPIO86    SIUL2-GPIOGeneral Pu        -    I/O        -         -        3,9%      1,3%       70        70        84        84
                                        0000_1000 TOM1_14   GTM       GTM OutputSGC_IO.748    O
                                        0000_1001 TOM0_14   GTM       GTM OutputSGC_IO.749    O
                                        0000_1010 ATOM2_6   GTM       GTM ARU OuSGC_IO.741    O
                                        0000_1011 ATOM3_6   GTM       GTM ARU OuSGC_IO.741    O
                                 514    0000_1011 TIM0_2    GTM       GTM Input SGC_IO.577    I
                                 530    0000_0010 TIM2_2    GTM       GTM Input SGC_IO.211    I
                                  -     -         BAFHWI    PASS      BAF Harwar        -     I
   32.1   PF[7]                   87    0000_0000 GPIO87    SIUL2-GPIOGeneral Pu        -    I/O        -         -        3,9%      1,3%       71        71        85        85
                                        0000_1000 TOM1_15   GTM       GTM OutputSGC_IO.758    O
                                        0000_1001 TOM0_15   GTM       GTM OutputSGC_IO.759    O
                                        0000_1010 ATOM2_7   GTM       GTM ARU OuSGC_IO.751    O
                                        0000_1011 ATOM3_7   GTM       GTM ARU OuSGC_IO.751    O
                                 515    0000_1011 TIM0_3    GTM       GTM Input SGC_IO.678    I
                                 531    0000_0010 TIM2_3    GTM       GTM Input SGC_IO.221    I
   23.1   PF[8]                   88    0000_0000 GPIO88    SIUL2-GPIOGeneral Pu        -    I/O      11,9%      9,9%      3,0%      1,0%       73        73        90        90
                                        0000_0001 CLKOUT0   MC_CGL    Generated SGC_IO.801    O
                                        0000_0011 CS6       DSPI_5    DSPI 5 ChiSGC_IO.803    O
                                        0000_0100 GTM_EXTCLKGTM       GTM Timer SGC_IO.804    O
                                        0000_1000 TOM0_6    GTM       GTM OutputSGC_IO.808    O
                                        0000_1001 TOM0_15   GTM       GTM OutputSGC_IO.809    O
                                        0000_1010 ATOM0_6   GTM       GTM ARU OuSGC_IO.801    O
                                        0000_1011 ATOM1_6   GTM       GTM ARU OuSGC_IO.801    O
                                 849    0000_0101 RXD       LINFlexD_1LinFlexD 1        -     I
                                 518    0000_0011 TIM0_6    GTM       GTM Input SGC_IO.927    I
                                 526    0000_0011 TIM1_6    GTM       GTM Input SGC_IO.172    I
                                 863    0000_0011 RXD       LINFlexD_1LinFlexD 1SGC_IO.195    I
   22.0   PF[9]                   89    0000_0000 GPIO89    SIUL2-GPIOGeneral Pu        -    I/O        -        7,4%      2,2%      0,7%       74        74        95        95
                      PF[10]            0000_0010 SCK       DSPI_5_A  DSPI 5 MicSGC_IO.852    O
                                        0000_0011 SOUT      DSPI_5    DSPI 5 SerSGC_IO.853   I/O
                                        0000_1000 TOM0_9    GTM       GTM OutputSGC_IO.858    O
                                        0000_1001 TOM1_1    GTM       GTM OutputSGC_IO.859    O
                                        0000_1010 ATOM0_1   GTM       GTM ARU OuSGC_IO.851    O
                                        0000_1011 ATOM1_1   GTM       GTM ARU OuSGC_IO.851    O
                                 513    0000_0101 TIM0_1    GTM       GTM Input SGC_IO.455    I
                                 521    0000_0101 TIM1_1    GTM       GTM Input SGC_IO.125    I
                                 895    0000_0011 SIN       DSPI_5    DSPI5 SeriSGC_IO.213    I
                                 896    0000_0010 SCK       DSPI_5    DSPI5 SeriSGC_IO.214    I
   22.1   PF[10]                  90    0000_0000 GPIO90    SIUL2-GPIOGeneral Pu        -    I/O        -        5,2%      1,6%      0,5%       75        75        96        96
                      PF[9]             0000_0010 SCK       DSPI_5_A  DSPI 5 MicSGC_IO.882    O
                                        0000_0011 SOUT      DSPI_5    DSPI 5 SerSGC_IO.883   I/O
                                        0000_1000 TOM0_8    GTM       GTM OutputSGC_IO.888    O
                                        0000_1001 TOM1_0    GTM       GTM OutputSGC_IO.889    O
                                        0000_1010 ATOM0_0   GTM       GTM ARU OuSGC_IO.881    O
                                        0000_1011 ATOM1_0   GTM       GTM ARU OuSGC_IO.881    O
                                 512    0000_0101 TIM0_0    GTM       GTM Input SGC_IO.354    I
                                 520    0000_0101 TIM1_0    GTM       GTM Input SGC_IO.115    I
                                 895    0000_0100 SIN       DSPI_5    DSPI5 SeriSGC_IO.213    I
   22.2   PF[11]                  91    0000_0000 GPIO91    SIUL2-GPIOGeneral Pu        -    I/O        -        4,6%      1,4%      0,5%       76        76        97        97
                      PF[12]            0000_0010 SOUT      DSPI_5_B  DSPI 5 MicSGC_IO.892    O
                                        0000_0011 CS3       DSPI_5    DSPI 5 ChiSGC_IO.893    O
                                        0000_1000 TOM0_11   GTM       GTM OutputSGC_IO.898    O
                                        0000_1001 TOM1_3    GTM       GTM OutputSGC_IO.899    O
                                        0000_1010 ATOM0_3   GTM       GTM ARU OuSGC_IO.891    O
                                        0000_1011 ATOM1_3   GTM       GTM ARU OuSGC_IO.891    O
                                 515    0000_0101 TIM0_3    GTM       GTM Input SGC_IO.655    I
                                 523    0000_0101 TIM1_3    GTM       GTM Input SGC_IO.145    I
                                 895    0000_0101 SIN       DSPI_5    DSPI5 Seri        -     I
                                 897    0000_0010 CS0       DSPI_5    DSPI5 SlavSGC_IO.215    I
   22.3   PF[12]                  92    0000_0000 GPIO92    SIUL2-GPIOGeneral Pu        -    I/O        -        2,2%      0,7%      0,2%       77        77        98        98
                      PF[11]            0000_0010 SOUT      DSPI_5_B  DSPI 4 MicSGC_IO.922    O
                                        0000_0011 SCK       DSPI_5    DSPI 5  SeSGC_IO.923   I/O
                                        0000_1000 TOM0_12   GTM       GTM OutputSGC_IO.928    O
                                        0000_1001 TOM1_4    GTM       GTM OutputSGC_IO.929    O
                                        0000_1010 ATOM0_4   GTM       GTM ARU OuSGC_IO.921    O
                                        0000_1011 ATOM1_4   GTM       GTM ARU OuSGC_IO.921    O
                                 516    0000_0101 TIM0_4    GTM       GTM Input SGC_IO.755    I
                                 524    0000_0101 TIM1_4    GTM       GTM Input SGC_IO.155    I
                                 896    0000_0011 SCK       DSPI_5    DSPI5 Seri        -     I
   21.2   PF[13]                  93    0000_0000 GPIO93    SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,6%      0,5%       84        84       107       107
                      PD[7]             0000_0001 LFAST_RXN LFAST_0   InterproceSGC_IO.971    I
                      PD[7]             0000_0010 SIN       DSPI_5_C  DSPI 5 SerSGC_IO.972    I
                      PD[7]             0000_0011 SIN       DSPI_2_C  DSPI 2 SerSGC_IO.973    I
                                        0000_0100 FEC_MDC   ETHERNET  Ethernet (SGC_IO.951    O
                                        0000_1000 TOM0_0    GTM       GTM OutputSGC_IO.978    O
                                        0000_1001 TOM1_0    GTM       GTM OutputSGC_IO.979    O
                                        0000_1010 ATOM0_0   GTM       GTM ARU OuSGC_IO.971    O
                                        0000_1011 ATOM1_0   GTM       GTM ARU OuSGC_IO.971    O
                                 883    0000_0111 SIN       DSPI_1    DSPI1 Seri        -     I
                                 892    0000_0111 SIN       DSPI_4    DSPI4 Seri        -     I
                                 895    0000_0111 SIN       DSPI_5    DSPI5 Seri        -     I
                                 886    0000_0001 SIN       DSPI_2    DSPI2 Seri        -     I
                                 512    0000_0110 TIM0_0    GTM       GTM Input SGC_IO.368    I
                                 520    0000_0110 TIM1_0    GTM       GTM Input SGC_IO.116    I
   20.0   PF[14]                  94    0000_0000 GPIO94    SIUL2-GPIOGeneral Pu        -    I/O        -       30,1%      9,0%      3,0%       93        93       116       116
                                        0000_0001 LFAST_REF_LFAST_0   LFAST RefeSGC_IO.119   I/O
                                        0000_0010 TXD       LINFlexD_1LINFlexD 1SGC_IO.119    O
                                        0000_0011 TXD       LINFlexD_1LINFlexD 1SGC_IO.119    O
                                        0000_0101 EVTO_B0   DCI       Nexus Even        -     O
                                        0000_0110 IOMUX_EVTIINTG_DEBUGNexus Even        -     I
                                        0000_1000 TOM0_6    GTM       GTM OutputSGC_IO.119    O
                                        0000_1001 TOM1_6    GTM       GTM OutputSGC_IO.119    O
                                        0000_1010 ATOM0_6   GTM       GTM ARU OuSGC_IO.119    O
                                        0000_1011 ATOM1_6   GTM       GTM ARU OuSGC_IO.119    O
                                 518    0000_0101 TIM0_6    GTM       GTM Input SGC_IO.955    I
                                 526    0000_0101 TIM1_6    GTM       GTM Input SGC_IO.175    I
                                 608    0000_1010 IND_INJECTADCSAR_DIGSAR ADC0 iSGC_IO.517    I
                                 610    0000_1010 IND_INJECTADCSAR_DIGSAR ADC2 iSGC_IO.537    I
                                 612    0000_1010 IND_INJECTADCSAR_DIGSAR ADC4 iSGC_IO.557    I
                                 614    0000_1010 IND_INJECTADCSAR_DIGSAR ADC6 iSGC_IO.577    I
                                 624    0000_1010 IND_START_ADCSAR_DIGSAR ADC0 nSGC_IO.617    I
                                 626    0000_1010 IND_START_ADCSAR_DIGSAR ADC2 nSGC_IO.637    I
                                 628    0000_1010 IND_START_ADCSAR_DIGSAR ADC4 nSGC_IO.657    I
                                 630    0000_1010 IND_START_ADCSAR_DIGSAR ADC6 nSGC_IO.677    I
                                 638    0000_1010 IND_INJECTADCSAR_DIGSAR ADCB iSGC_IO.707    I
                                 639    0000_1010 IND_START_ADCSAR_DIGSAR ADCB nSGC_IO.717    I
                                 968    0000_1010 REQ0      SIUL      interrupt SGC_IO.267    I
                                 969    0000_1010 REQ1      SIUL      interrupt SGC_IO.268    I
                                 970    0000_1010 REQ2      SIUL      interrupt SGC_IO.269    I
                                 971    0000_1010 REQ3      SIUL      interrupt SGC_IO.270    I
                                  -     -         REQ9      SIUL      -                 -     I
   20.3   PF[15]                  95    0000_0000 GPIO95    SIUL2-GPIOGeneral Pu        -    I/O        -         -        7,8%      2,6%       95        95       119       119
                                        0000_0011 CS1       DSPI_0    DSPI 0 ChiSGC_IO.125    O
                                        0000_0100 CS1       DSPI_2    DSPI 2 ChiSGC_IO.125    O
                                        0000_0101 EVTO_B1   DCI       Nexus Even        -     O
                                        0000_0110 IOMUX_EVTIINTG_DEBUGNexus Even        -     I
                                        0000_1000 TOM1_12   GTM       GTM OutputSGC_IO.125    O
                                        0000_1001 TOM0_4    GTM       GTM OutputSGC_IO.125    O
                                        0000_1010 ATOM0_4   GTM       GTM ARU OuSGC_IO.125    O
                                        0000_1011 ATOM1_4   GTM       GTM ARU OuSGC_IO.125    O
                                 862    0000_0101 RXD       LINFlexD_1LinFlexD 1SGC_IO.194    I
                                 862    0000_0111 RXD       LINFlexD_1LinFlexD 1SGC_IO.194    I
                                 532    0000_0011 TIM2_4    GTM       GTM Input SGC_IO.232    I
                                 516    0000_1101 TIM0_4    GTM       GTM Input SGC_IO.784    I
  00.10   PG[0]                   96    0000_0000 GPIO96    SIUL2-GPIOGeneral Pu        -    I/O        -         -        3,8%      1,3%       X         X         21        21
                                        0000_0010 SOUT      DSPI_4    DSPI 4 Chi        -    I/O
                                        0000_1000 TOM0_1    GTM       GTM OutputSGC_IO.218    O
                                        0000_1001 TOM1_1    GTM       GTM OutputSGC_IO.219    O
                                        0000_1010 ATOM2_1   GTM       GTM ARU OuSGC_IO.211    O
                                        0000_1011 ATOM3_1   GTM       GTM ARU OuSGC_IO.211    O
                                 576    0000_0011 BSEXT     ADCSD_ANA_SD0 ADC ExSGC_IO.372    I
                                 892    0000_0011 SIN       DSPI_4    DSPI4 Seri        -     I
                                 529    0000_1011 TIM2_1    GTM       GTM Input SGC_IO.207    I
                                 513    0000_0010 TIM0_1    GTM       GTM Input SGC_IO.410    I
                                 521    0000_0010 TIM1_1    GTM       GTM Input         -     I
                                  -     -         ANP[50]   ADCSAR_DIGSARB ADC c        -     I
                                  -     -         ANP[50]   ADCSAR_DIGSAR6 ADC c        -     I
   20.6   PG[13]                 109    0000_0000 GPIO109   SIUL2-GPIOGeneral Pu        -    I/O        -         -        5,4%      1,8%      100       100       124       124
                                        0000_0011 CS0       DSPI_0    DSPI 0 ChiSGC_IO.129   I/O
                                        0000_0100 CS0       DSPI_2    DSPI 2 ChiSGC_IO.129   I/O
                                        0000_1000 TOM1_10   GTM       GTM OutputSGC_IO.129    O
                                        0000_1001 TOM0_10   GTM       GTM OutputSGC_IO.129    O
                                        0000_1010 ATOM2_6   GTM       GTM ARU OuSGC_IO.129    O
                                        0000_1011 ATOM3_6   GTM       GTM ARU OuSGC_IO.129    O
                                 534    0000_0010 TIM2_6    GTM       GTM Input SGC_IO.251    I
                                 882    0000_0010 CS0       DSPI_0    DSPI0 SlavSGC_IO.200    I
                                 888    0000_0010 CS0       DSPI_2    DSPI2 SlavSGC_IO.206    I
                                 518    0000_1101 TIM0_6    GTM       GTM Input SGC_IO.984    I
                                 894    0000_0011 CS0       DSPI_4    DSPI4 Slav        -     I
   20.7   PG[14]                 110    0000_0000 GPIO110   SIUL2-GPIOGeneral Pu        -    I/O        -         -        5,2%      1,7%      101       101       125       125
                                        0000_0010 TXD       LINFlexD_1LINFlexD 1        -     O
                                        0000_1000 TOM1_11   GTM       GTM OutputSGC_IO.130    O
                                        0000_1001 TOM0_11   GTM       GTM OutputSGC_IO.130    O
                                        0000_1010 ATOM2_7   GTM       GTM ARU OuSGC_IO.130    O
                                        0000_1011 ATOM3_7   GTM       GTM ARU OuSGC_IO.130    O
                                 535    0000_0010 TIM2_7    GTM       GTM Input SGC_IO.261    I
                                 752    0000_0010 M_TTCAN_0_CANSUBSYS TTCAN_0 ReSGC_IO.146    I
                                 519    0000_1101 TIM0_7    GTM       GTM Input SGC_IO.108    I
   15.5   PG[15]                 111    0000_0000 GPIO111   SIUL2-GPIOGeneral Pu        -    I/O        -        1,9%      0,6%      0,2%      114       114       138       138
                                        0000_0010 TXD       LINFlexD_1LINFlexD 1        -     O
                                        0000_0011 CS0       DSPI_4    DSPI 4 ChiSGC_IO.154    O
                                        0000_0100 SOUT      DSPI_2    DSPI 2 SerSGC_IO.143   I/O
                                        0000_1000 TOM0_0    GTM       GTM OutputSGC_IO.143    O
                                        0000_1001 TOM1_0    GTM       GTM OutputSGC_IO.143    O
                                        0000_1010 ATOM1_0   GTM       GTM ARU OuSGC_IO.143    O
                                        0000_1011 ATOM3_0   GTM       GTM ARU OuSGC_IO.143    O
                                 608    0000_1100 IND_INJECTADCSAR_DIGSAR ADC0 iSGC_IO.518    I
                                 610    0000_1100 IND_INJECTADCSAR_DIGSAR ADC2 iSGC_IO.538    I
                                 612    0000_1100 IND_INJECTADCSAR_DIGSAR ADC4 iSGC_IO.558    I
                                 614    0000_1100 IND_INJECTADCSAR_DIGSAR ADC6 iSGC_IO.578    I
                                 624    0000_1100 IND_START_ADCSAR_DIGSAR ADC0 nSGC_IO.618    I
                                 626    0000_1100 IND_START_ADCSAR_DIGSAR ADC2 nSGC_IO.638    I
                                 628    0000_1100 IND_START_ADCSAR_DIGSAR ADC4 nSGC_IO.658    I
                                 630    0000_1100 IND_START_ADCSAR_DIGSAR ADC6 nSGC_IO.678    I
                                 638    0000_1100 IND_INJECTADCSAR_DIGSAR ADCB iSGC_IO.708    I
                                 639    0000_1100 IND_START_ADCSAR_DIGSAR ADCB nSGC_IO.718    I
                                 968    0000_1100 REQ0      SIUL      interrupt SGC_IO.267    I
                                 969    0000_1100 REQ1      SIUL      interrupt SGC_IO.268    I
                                 970    0000_1100 REQ2      SIUL      interrupt SGC_IO.269    I
                                 971    0000_1100 REQ3      SIUL      interrupt SGC_IO.270    I
                                 849    0000_0011 RXD       LINFlexD_1LinFlexD 1SGC_IO.191    I
                                 886    0000_0011 SIN       DSPI_2    DSPI2 SeriSGC_IO.204    I
                                 520    0000_1110 TIM1_0    GTM       GTM Input SGC_IO.118    I
                                 528    0000_0101 TIM2_0    GTM       GTM Input SGC_IO.195    I
                                  -     -         REQ11     SIUL      -                 -     I
   15.7   PH[0]                  112    0000_0000 GPIO112   SIUL2-GPIOGeneral Pu        -    I/O        -        1,4%      0,4%      0,1%      116       116       140       140
                                        0000_0100 SOUT      DSPI_2    DSPI 2 SerSGC_IO.144   I/O
                                        0000_1000 TOM0_1    GTM       GTM OutputSGC_IO.144    O
                                        0000_1001 TOM1_1    GTM       GTM OutputSGC_IO.144    O
                                        0000_1010 ATOM1_1   GTM       GTM ARU OuSGC_IO.144    O
                                        0000_1011 ATOM3_1   GTM       GTM ARU OuSGC_IO.144    O
                                 513    0000_0111 TIM0_1    GTM       GTM Input SGC_IO.471    I
                                 521    0000_0111 TIM1_1    GTM       GTM Input SGC_IO.127    I
                                 886    0000_0100 SIN       DSPI_2    DSPI2 SeriSGC_IO.204    I
   15.8   PH[1]                  113    0000_0000 GPIO113   SIUL2-GPIOGeneral Pu        -    I/O        -        2,1%      0,6%      0,2%      117       117       141       141
                                        0000_0100 SCK       DSPI_2    DSPI 2 SerSGC_IO.145   I/O
                                        0000_1000 TOM0_2    GTM       GTM OutputSGC_IO.145    O
                                        0000_1001 TOM1_2    GTM       GTM OutputSGC_IO.145    O
                                        0000_1010 ATOM1_1   GTM       GTM ARU OuSGC_IO.145    O
                                        0000_1011 ATOM3_1   GTM       GTM ARU OuSGC_IO.145    O
                                 608    0000_0010 IND_INJECTADCSAR_DIGSAR ADC0 iSGC_IO.511    I
                                 610    0000_0010 IND_INJECTADCSAR_DIGSAR ADC2 iSGC_IO.531    I
                                 612    0000_0010 IND_INJECTADCSAR_DIGSAR ADC4 iSGC_IO.551    I
                                 614    0000_0010 IND_INJECTADCSAR_DIGSAR ADC6 iSGC_IO.571    I
                                 624    0000_0010 IND_START_ADCSAR_DIGSAR ADC0 nSGC_IO.611    I
                                 626    0000_0010 IND_START_ADCSAR_DIGSAR ADC2 nSGC_IO.631    I
                                 628    0000_0010 IND_START_ADCSAR_DIGSAR ADC4 nSGC_IO.651    I
                                 630    0000_0010 IND_START_ADCSAR_DIGSAR ADC6 nSGC_IO.671    I
                                 638    0000_0010 IND_INJECTADCSAR_DIGSAR ADCB iSGC_IO.701    I
                                 639    0000_0010 IND_START_ADCSAR_DIGSAR ADCB nSGC_IO.711    I
                                 887    0000_0010 SCK       DSPI_2    DSPI2 SeriSGC_IO.205    I
                                 968    0000_0010 REQ0      SIUL      interrupt SGC_IO.267    I
                                 969    0000_0010 REQ1      SIUL      interrupt SGC_IO.268    I
                                 970    0000_0010 REQ2      SIUL      interrupt SGC_IO.269    I
                                 971    0000_0010 REQ3      SIUL      interrupt SGC_IO.270    I
                                 514    0000_0111 TIM0_2    GTM       GTM Input SGC_IO.571    I
                                 522    0000_0111 TIM1_2    GTM       GTM Input SGC_IO.137    I
   14.2   PH[2]                  114    0000_0000 GPIO114   SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,1%      0,4%      120       120       144       144
                                        0000_0010 TXD       LINFlexD_2LINFlexD 2SGC_IO.148    O
                                        0000_0011 SOUT      DSPI_5    DSPI 5 SerSGC_IO.148   I/O
                                        0000_0100 CS1       DSPI_2    DSPI 2 ChiSGC_IO.148    O
                                        0000_0101 SCK       DSPI_5    DSPI 5 SerSGC_IO.148   I/O
                                        0000_0111 SOUT      DSPI_5    DSPI 5 Ser        -    I/O
                                        0000_1000 TOM0_5    GTM       GTM OutputSGC_IO.148    O
                                        0000_1001 TOM1_5    GTM       GTM OutputSGC_IO.148    O
                                        0000_1010 ATOM0_3   GTM       GTM ARU OuSGC_IO.148    O
                                        0000_1011 ATOM3_3   GTM       GTM ARU OuSGC_IO.148    O
                                 896    0000_1001 SCK       DSPI_5    DSPI5 Seri        -     I
                                 517    0000_0110 TIM0_5    GTM       GTM Input SGC_IO.869    I
                                 525    0000_0110 TIM1_5    GTM       GTM Input SGC_IO.167    I
   14.5   PH[3]                  115    0000_0000 GPIO115   SIUL2-GPIOGeneral Pu        -    I/O       5,5%      4,6%      1,4%      0,5%      123       123       147       147
                                        0000_0101 TXD_B     FLEXRAY_0 FlexRay ChSGC_IO.151    O
                                        0000_1000 TOM0_0    GTM       GTM OutputSGC_IO.151    O
                                        0000_1001 TOM1_0    GTM       GTM OutputSGC_IO.151    O
                                        0000_1010 ATOM0_0   GTM       GTM ARU OuSGC_IO.151    O
                                        0000_1011 ATOM3_0   GTM       GTM ARU OuSGC_IO.151    O
                                 512    0000_0111 TIM0_0    GTM       GTM Input SGC_IO.370    I
                                 520    0000_0111 TIM1_0    GTM       GTM Input SGC_IO.117    I
   14.6   PH[4]                  116    0000_0000 GPIO116   SIUL2-GPIOGeneral Pu        -    I/O       5,7%      4,8%      1,4%      0,5%      124       124       148       148
                                        0000_0100 CS2       DSPI_2    DSPI 2 ChiSGC_IO.152    O
                                        0000_0101 TXEN_B    FLEXRAY_0 FlexRay ChSGC_IO.152    O
                                        0000_1000 TOM0_1    GTM       GTM OutputSGC_IO.152    O
                                        0000_1001 TOM1_1    GTM       GTM OutputSGC_IO.152    O
                                        0000_1010 ATOM1_1   GTM       GTM ARU OuSGC_IO.152    O
                                        0000_1011 ATOM3_1   GTM       GTM ARU OuSGC_IO.152    O
                                 513    0000_1000 TIM0_1    GTM       GTM Input SGC_IO.472    I
                                 521    0000_1000 TIM1_1    GTM       GTM Input SGC_IO.127    I
   23.4   PH[5]                  117    0000_0000 GPIO117   SIUL2-GPIOGeneral Pu        -    I/O      10,3%      8,5%      2,6%      0,9%       X         X         93        93
                                        0000_0010 CS0       DSPI_5    DSPI 5 ChiSGC_IO.832   I/O
                                        0000_0011 CS5       DSPI_5    DSPI 5 ChiSGC_IO.833    O
                                        0000_1000 TOM0_7    GTM       GTM OutputSGC_IO.838    O
                                        0000_1001 TOM1_7    GTM       GTM OutputSGC_IO.839    O
                                        0000_1010 ATOM0_7   GTM       GTM ARU OuSGC_IO.831    O
                                        0000_1011 ATOM1_7   GTM       GTM ARU OuSGC_IO.831    O
                                 897    0000_0011 CS0       DSPI_5    DSPI5 Slav        -     I
                                 519    0000_0100 TIM0_7    GTM       GTM Input SGC_IO.104    I
                                 527    0000_0100 TIM1_7    GTM       GTM Input SGC_IO.184    I
   23.5   PH[6]                  118    0000_0000 GPIO118   SIUL2-GPIOGeneral Pu        -    I/O       9,6%      8,0%      2,4%      0,8%       X         X         94        94
                                        0000_0010 CS1       DSPI_5    DSPI 5 ChiSGC_IO.842    O
                                        0000_0011 CS4       DSPI_5    DSPI 5 ChiSGC_IO.843    O
                                        0000_1000 TOM0_10   GTM       GTM OutputSGC_IO.848    O
                                        0000_1001 TOM1_2    GTM       GTM OutputSGC_IO.849    O
                                        0000_1010 ATOM0_2   GTM       GTM ARU OuSGC_IO.841    O
                                        0000_1011 ATOM1_2   GTM       GTM ARU OuSGC_IO.841    O
                                 514    0000_0101 TIM0_2    GTM       GTM Input SGC_IO.555    I
                                 522    0000_0101 TIM1_2    GTM       GTM Input SGC_IO.135    I
  14.10   PH[7]                  119    0000_0000 GPIO119   SIUL2-GPIOGeneral Pu        -    I/O       4,2%      3,5%      1,1%      0,4%       X         X        152       152
                                        0000_0001 M_CAN_2_TXCANSUBSYS CAN_2 Tran        -     O
                                        0000_0010 CS0       DSPI_4    DSPI 4 ChiSGC_IO.156   I/O
                                        0000_0011 TXD       LINFlexD_1LINFlexD 1SGC_IO.156    O
                                        0000_0100 SOUT      DSPI_1    DSPI 1 ChiSGC_IO.156   I/O
                                        0000_0101 TXD_A     FLEXRAY_0 FlexRay ChSGC_IO.156    O
                                        0000_1000 TOM0_4    GTM       GTM OutputSGC_IO.156    O
                                        0000_1001 TOM1_4    GTM       GTM OutputSGC_IO.156    O
                                        0000_1010 ATOM2_4   GTM       GTM ARU OuSGC_IO.156    O
                                        0000_1011 ATOM3_4   GTM       GTM ARU OuSGC_IO.156    O
                                 524    0000_1110 TIM1_4    GTM       GTM Input SGC_IO.158    I
                                 530    0000_1111 TIM2_2    GTM       GTM Input SGC_IO.235    I
                                 532    0000_0101 TIM2_4    GTM       GTM Input SGC_IO.235    I
                                 894    0000_0101 CS0       DSPI_4    DSPI4 Slav        -     I
                                 882    0000_0100 CS0       DSPI_0    DSPI0 Slav        -     I
                                 883    0000_1000 SIN       DSPI_1    DSPI1 SeriSGC_IO.201    I
   14.9   PH[8]                  120    0000_0000 GPIO120   SIUL2-GPIOGeneral Pu        -    I/O       4,8%      4,0%      1,2%      0,4%       X         X        151       151
                                        0000_0010 CS1       DSPI_4    DSPI 4 ChiSGC_IO.154    O
                                        0000_0100 SCK       DSPI_1    DSPI 1 SerSGC_IO.155   I/O
                                        0000_0101 TXEN_A    FLEXRAY_0 FlexRay ChSGC_IO.155    O
                                        0000_0110 TXEN_B    FLEXRAY_0 FlexRay ChSGC_IO.155    O
                                        0000_1000 TOM0_3    GTM       GTM OutputSGC_IO.155    O
                                        0000_1001 TOM1_3    GTM       GTM OutputSGC_IO.155    O
                                        0000_1010 ATOM2_3   GTM       GTM ARU OuSGC_IO.155    O
                                        0000_1011 ATOM3_3   GTM       GTM ARU OuSGC_IO.155    O
                                 523    0000_1110 TIM1_3    GTM       GTM Input SGC_IO.148    I
                                 529    0000_1111 TIM2_1    GTM       GTM Input SGC_IO.235    I
                                 531    0000_0101 TIM2_3    GTM       GTM Input SGC_IO.225    I
                                 884    0000_0011 SCK       DSPI_1    DSPI1 SeriSGC_IO.202    I
   14.8   PH[9]                  121    0000_0000 GPIO121   SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,3%      0,4%       X         X        150       150
                                        0000_0010 CS1       DSPI_4    DSPI 4 ChiSGC_IO.154    O
                                        0000_0100 SOUT      DSPI_1    DSPI 1 SerSGC_IO.154   I/O
                                        0000_1000 TOM0_2    GTM       GTM OutputSGC_IO.154    O
                                        0000_1001 TOM1_2    GTM       GTM OutputSGC_IO.154    O
                                        0000_1010 ATOM2_2   GTM       GTM ARU OuSGC_IO.154    O
                                        0000_1011 ATOM3_2   GTM       GTM ARU OuSGC_IO.154    O
                                 759    0000_0101 M_CAN_2_RXCANSUBSYS MCAN2 Rece        -     I
                                 883    0000_0101 SIN       DSPI_1    DSPI1 SeriSGC_IO.201    I
                                 772    0000_0011 RXD_A     FLEXRAY_0 Flexray ReSGC_IO.155    I
                                 522    0000_1110 TIM1_2    GTM       GTM Input SGC_IO.138    I
                                 530    0000_0100 TIM2_2    GTM       GTM Input SGC_IO.214    I
                                 531    0000_1111 TIM2_3    GTM       GTM Input SGC_IO.235    I
                                 849    0000_0100 RXD       LINFlexD_1LinFlexD 1SGC_IO.191    I
   14.7   PH[10]                 122    0000_0000 GPIO122   SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,4%      0,5%       X         X        149       149
                                        0000_0100 CS4       DSPI_2    DSPI 2 ChiSGC_IO.153    O
                                        0000_1000 TOM0_0    GTM       GTM OutputSGC_IO.153    O
                                        0000_1001 TOM1_0    GTM       GTM OutputSGC_IO.153    O
                                        0000_1010 ATOM1_0   GTM       GTM ARU OuSGC_IO.153    O
                                        0000_1011 ATOM3_0   GTM       GTM ARU OuSGC_IO.153    O
                                 773    0000_0011 RXD_B     FLEXRAY_0 Flexray ReSGC_IO.156    I
                                 512    0000_1000 TIM0_0    GTM       GTM Input SGC_IO.372    I
                                 520    0000_1000 TIM1_0    GTM       GTM Input SGC_IO.117    I
   20.1   PH[11]                 123    0000_0000 GPIO123   SIUL2-GPIOGeneral Pu        -    I/O        -         -        8,8%      2,9%       X         X        117       117
                                        0000_0101 EVTO_B1   DCI       Nexus Even        -     O
                                        0000_0110 IOMUX_EVTIINTG_DEBUGNexus Even        -     I
                                        0000_1000 TOM1_11   GTM       GTM OutputSGC_IO.120    O
                                        0000_1001 TOM0_3    GTM       GTM OutputSGC_IO.120    O
                                        0000_1010 ATOM0_3   GTM       GTM ARU OuSGC_IO.120    O
                                        0000_1011 ATOM1_3   GTM       GTM ARU OuSGC_IO.120    O
                                 515    0000_1101 TIM0_3    GTM       GTM Input SGC_IO.684    I
                                 531    0000_0011 TIM2_3    GTM       GTM Input SGC_IO.222    I
   10.8   PH[12]                 124    0000_0000 GPIO124   SIUL2-GPIOGeneral Pu        -    I/O        -         -        2,0%      0,7%       X         X        176       176
                                        0000_0011 SCK       DSPI_5    DSPI 5 SerSGC_IO.179   I/O
                                        0000_1000 TOM0_5    GTM       GTM OutputSGC_IO.179    O
                                        0000_1001 TOM1_13   GTM       GTM OutputSGC_IO.179    O
                                        0000_1010 ATOM1_5   GTM       GTM ARU OuSGC_IO.179    O
                                        0000_1011 ATOM0_5   GTM       GTM ARU OuSGC_IO.179    O
                                 608    0000_1001 IND_INJECTADCSAR_DIGSAR ADC0 iSGC_IO.517    I
                                 610    0000_1001 IND_INJECTADCSAR_DIGSAR ADC2 iSGC_IO.537    I
                                 612    0000_1001 IND_INJECTADCSAR_DIGSAR ADC4 iSGC_IO.557    I
                                 614    0000_1001 IND_INJECTADCSAR_DIGSAR ADC6 iSGC_IO.577    I
                                 624    0000_1001 IND_START_ADCSAR_DIGSAR ADC0 nSGC_IO.617    I
                                 626    0000_1001 IND_START_ADCSAR_DIGSAR ADC2 nSGC_IO.637    I
                                 628    0000_1001 IND_START_ADCSAR_DIGSAR ADC4 nSGC_IO.657    I
                                 630    0000_1001 IND_START_ADCSAR_DIGSAR ADC6 nSGC_IO.677    I
                                 638    0000_1001 IND_INJECTADCSAR_DIGSAR ADCB iSGC_IO.707    I
                                 639    0000_1001 IND_START_ADCSAR_DIGSAR ADCB nSGC_IO.717    I
                                 968    0000_1001 REQ0      SIUL      interrupt SGC_IO.267    I
                                 969    0000_1001 REQ1      SIUL      interrupt SGC_IO.268    I
                                 970    0000_1001 REQ2      SIUL      interrupt SGC_IO.269    I
                                 971    0000_1001 REQ3      SIUL      interrupt SGC_IO.270    I
                                 517    0000_0111 TIM0_5    GTM       GTM Input SGC_IO.871    I
                                 525    0000_0111 TIM1_5    GTM       GTM Input SGC_IO.167    I
                                 896    0000_0111 SCK       DSPI_5    DSPI5 SeriSGC_IO.214    I
                                  -     -         REQ8      SIUL      -                 -     I
   10.7   PH[13]                 125    0000_0000 GPIO125   SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,5%      0,5%       X         X        175       175
                                        0000_0011 SOUT      DSPI_5    DSPI 5 SerSGC_IO.178   I/O
                                        0000_1000 TOM0_0    GTM       GTM OutputSGC_IO.178    O
                                        0000_1001 TOM1_8    GTM       GTM OutputSGC_IO.178    O
                                        0000_1010 ATOM1_0   GTM       GTM ARU OuSGC_IO.178    O
                                        0000_1011 ATOM0_0   GTM       GTM ARU OuSGC_IO.178    O
                                 608    0000_0101 IND_INJECTADCSAR_DIGSAR ADC0 iSGC_IO.515    I
                                 610    0000_0101 IND_INJECTADCSAR_DIGSAR ADC2 iSGC_IO.535    I
                                 612    0000_0101 IND_INJECTADCSAR_DIGSAR ADC4 iSGC_IO.555    I
                                 614    0000_0101 IND_INJECTADCSAR_DIGSAR ADC6 iSGC_IO.575    I
                                 624    0000_0101 IND_START_ADCSAR_DIGSAR ADC0 nSGC_IO.615    I
                                 626    0000_0101 IND_START_ADCSAR_DIGSAR ADC2 nSGC_IO.635    I
                                 628    0000_0101 IND_START_ADCSAR_DIGSAR ADC4 nSGC_IO.655    I
                                 630    0000_0101 IND_START_ADCSAR_DIGSAR ADC6 nSGC_IO.675    I
                                 638    0000_0101 IND_INJECTADCSAR_DIGSAR ADCB iSGC_IO.705    I
                                 639    0000_0101 IND_START_ADCSAR_DIGSAR ADCB nSGC_IO.715    I
                                 968    0000_0101 REQ0      SIUL      interrupt SGC_IO.267    I
                                 969    0000_0101 REQ1      SIUL      interrupt SGC_IO.268    I
                                 970    0000_0101 REQ2      SIUL      interrupt SGC_IO.269    I
                                 971    0000_0101 REQ3      SIUL      interrupt SGC_IO.270    I
                                 512    0000_1001 TIM0_0    GTM       GTM Input SGC_IO.373    I
                                 520    0000_1001 TIM1_0    GTM       GTM Input SGC_IO.117    I
                                 896    0000_0100 SCK       DSPI_5    DSPI5 SeriSGC_IO.214    I
                                 895    0000_1000 SIN       DSPI_5    DSPI5 SeriSGC_IO.213    I
                                  -     -         REQ4      SIUL      -                 -     I
   10.4   PH[14]                 126    0000_0000 GPIO126   SIUL2-GPIOGeneral Pu        -    I/O       1,9%      1,5%      0,5%      0,2%       X         X        172       172
                                        0000_0010 CS0       DSPI_4    DSPI 4 ChiSGC_IO.175   I/O
                                        0000_0011 CS0       DSPI_1    DSPI 1 ChiSGC_IO.175   I/O
                                        0000_0100 SOUT      DSPI_1    DSPI 1 SerSGC_IO.175   I/O
                                        0000_1000 TOM0_6    GTM       GTM OutputSGC_IO.175    O
                                        0000_1001 TOM1_6    GTM       GTM OutputSGC_IO.175    O
                                        0000_1010 ATOM0_6   GTM       GTM ARU OuSGC_IO.175    O
                                        0000_1011 ATOM1_6   GTM       GTM ARU OuSGC_IO.175    O
                                 885    0000_0011 CS0       DSPI_1    DSPI1 Slav        -     I
                                 518    0000_0111 TIM0_6    GTM       GTM Input SGC_IO.971    I
                                 526    0000_0111 TIM1_6    GTM       GTM Input SGC_IO.177    I
                                 882    0000_0111 CS0       DSPI_0    DSPI0 SlavSGC_IO.200    I
                                 883    0000_0100 SIN       DSPI_1    DSPI1 SeriSGC_IO.201    I
                                 894    0000_1000 CS0       DSPI_4    DSPI4 Slav        -     I
   10.0   PH[15]                 127    0000_0000 GPIO127   SIUL2-GPIOGeneral Pu        -    I/O        -         -        0,7%      0,2%       X         X        168       168
                                        0000_0100 CS2       DSPI_1    DSPI 1 ChiSGC_IO.172    O
                                        0000_1000 TOM0_4    GTM       GTM OutputSGC_IO.172    O
                                        0000_1001 TOM1_12   GTM       GTM OutputSGC_IO.172    O
                                        0000_1010 ATOM1_4   GTM       GTM ARU OuSGC_IO.172    O
                                        0000_1011 ATOM0_4   GTM       GTM ARU OuSGC_IO.172    O
                                 516    0000_1000 TIM0_4    GTM       GTM Input SGC_IO.772    I
                                 524    0000_1000 TIM1_4    GTM       GTM Input SGC_IO.157    I
  00.11   PI[8]                  136    0000_0000 GPIO136   SIUL2-GPIOGeneral Pu        -    I/O        -         -        3,6%      1,2%       X         X         22        22
                                        0000_0010 SOUT      DSPI_4    DSPI 4 Chi        -    I/O
                                        0000_0101 CLKOUT_ADCMC_CGL    Sigma-Delt        -    I/O
                                        0000_1000 TOM0_2    GTM       GTM OutputSGC_IO.228    O
                                        0000_1001 TOM1_2    GTM       GTM OutputSGC_IO.229    O
                                        0000_1010 ATOM2_2   GTM       GTM ARU OuSGC_IO.221    O
                                        0000_1011 ATOM3_2   GTM       GTM ARU OuSGC_IO.221    O
                                 530    0000_1011 TIM2_2    GTM       GTM Input SGC_IO.217    I
                                 577    0000_0001 CLKEXT    ADCSD_ANA_SD0 ADC ExSGC_IO.384    I
                                 514    0000_0010 TIM0_2    GTM       GTM Input SGC_IO.510    I
                                 522    0000_0010 TIM1_2    GTM       GTM Input         -     I
                                 892    0000_0100 SIN       DSPI_4    DSPI4 Seri        -     I
                                  -     -         ANP[49]   ADCSAR_DIGSARB ADC c        -     I
                                  -     -         ANP[49]   ADCSAR_DIGSAR6 ADC c        -     I
  00.12   PI[9]                  137    0000_0000 GPIO137   SIUL2-GPIOGeneral Pu        -    I/O        -         -        3,5%      1,2%       21        21        23        23
                                        0000_0010 SCK       DSPI_4    DSPI 4 Ser        -    I/O
                                        0000_1000 TOM0_3    GTM       GTM OutputSGC_IO.238    O
                                        0000_1001 TOM1_3    GTM       GTM OutputSGC_IO.239    O
                                        0000_1010 ATOM2_3   GTM       GTM ARU OuSGC_IO.231    O
                                        0000_1011 ATOM3_3   GTM       GTM ARU OuSGC_IO.231    O
                                 531    0000_1011 TIM2_3    GTM       GTM Input SGC_IO.227    I
                                 576    0000_0001 BSEXT     ADCSD_ANA_SD0 ADC ExSGC_IO.374    I
                                 515    0000_0010 TIM0_3    GTM       GTM Input SGC_IO.610    I
                                 523    0000_0010 TIM1_3    GTM       GTM Input         -     I
                                 893    0000_0010 SCK       DSPI_4    DSPI4 Seri        -     I
                                  -     -         ANP[48]   ADCSAR_DIGSARB ADC c        -     I
                                  -     -         ANP[48]   ADCSAR_DIGSAR6 ADC c        -     I
   33.3   PI[10]                 138    0000_0000 GPIO138   SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,4%      0,5%       X         X         73        73
                                        0000_0100 DECODE_EXTADCSAR_DIGSAR ADC B SGC_IO.634    O
                                        0000_0101 CLKOUT_ADCMC_CGL    Sigma-Delt        -    I/O
                                        0000_1000 TOM0_7    GTM       GTM OutputSGC_IO.638    O
                                        0000_1001 TOM1_7    GTM       GTM OutputSGC_IO.639    O
                                        0000_1010 ATOM0_7   GTM       GTM ARU OuSGC_IO.631    O
                                        0000_1011 ATOM1_7   GTM       GTM ARU OuSGC_IO.631    O
                                 535    0000_1011 TIM2_7    GTM       GTM Input SGC_IO.267    I
                                 519    0000_0010 TIM0_7    GTM       GTM Input SGC_IO.101    I
                                 527    0000_0010 TIM1_7    GTM       GTM Input         -     I
                                 820    0000_0011 SDIN_PSI5_PSI5_1    PSI5 1 SenSGC_IO.180    I
                                 577    0000_0100 CLKEXT    ADCSD_ANA_SD0 ADC ExSGC_IO.384    I
   33.2   PI[11]                 139    0000_0000 GPIO139   SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,2%      0,4%       X         X         72        72
                                        0000_0100 DECODE_EXTADCSAR_DIGSAR ADC B SGC_IO.624    O
                                        0000_0101 SDOUT_PSI5PSI5_0    PSI5 channSGC_IO.625    O
                                        0000_1000 TOM0_6    GTM       GTM OutputSGC_IO.628    O
                                        0000_1001 TOM1_6    GTM       GTM OutputSGC_IO.629    O
                                        0000_1010 ATOM0_6   GTM       GTM ARU OuSGC_IO.621    O
                                        0000_1011 ATOM1_6   GTM       GTM ARU OuSGC_IO.621    O
                                 534    0000_1011 TIM2_6    GTM       GTM Input SGC_IO.257    I
                                 518    0000_0010 TIM0_6    GTM       GTM Input SGC_IO.910    I
                                 526    0000_0010 TIM1_6    GTM       GTM Input         -     I
                                 580    0000_0010 BSEXT     ADCSD_ANA_SD2 ADC ExSGC_IO.411    I
   33.1   PI[12]                 140    0000_0000 GPIO140   SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,0%      0,3%       X         X         71        71
                                        0000_0100 DECODE_EXTADCSAR_DIGSAR ADC B SGC_IO.614    O
                                        0000_0101 CLKOUT_ADCMC_CGL    Sigma-Delt        -    I/O
                                        0000_1000 TOM0_5    GTM       GTM OutputSGC_IO.618    O
                                        0000_1001 TOM1_5    GTM       GTM OutputSGC_IO.619    O
                                        0000_1010 ATOM0_5   GTM       GTM ARU OuSGC_IO.611    O
                                        0000_1011 ATOM1_5   GTM       GTM ARU OuSGC_IO.611    O
                                 533    0000_1011 TIM2_5    GTM       GTM Input SGC_IO.247    I
                                 517    0000_0010 TIM0_5    GTM       GTM Input SGC_IO.810    I
                                 525    0000_0010 TIM1_5    GTM       GTM Input         -     I
                                 581    0000_0010 CLKEXT    ADCSD_ANA_SD2 ADC ExSGC_IO.421    I
                                 816    0000_0011 SDIN_PSI5_PSI5_0    PSI5 0 SenSGC_IO.176    I
   33.0   PI[13]                 141    0000_0000 GPIO141   SIUL2-GPIOGeneral Pu        -    I/O        -         -        0,7%      0,2%       X         X         70        70
                                        0000_1000 TOM0_4    GTM       GTM OutputSGC_IO.608    O
                                        0000_1001 TOM1_4    GTM       GTM OutputSGC_IO.609    O
                                        0000_1010 ATOM2_4   GTM       GTM ARU OuSGC_IO.601    O
                                        0000_1011 ATOM3_4   GTM       GTM ARU OuSGC_IO.601    O
                                 532    0000_1011 TIM2_4    GTM       GTM Input SGC_IO.237    I
                                 516    0000_0010 TIM0_4    GTM       GTM Input SGC_IO.710    I
                                 524    0000_0010 TIM1_4    GTM       GTM Input         -     I
   21.0   PI[14]                 142    0000_0000 GPIO142   SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,2%      0,4%       X         X        105       105
                                        0000_0001 FEC_MDC   ETHERNET  Ethernet (SGC_IO.951    O
                                        0000_1000 TOM0_8    GTM       GTM OutputSGC_IO.958    O
                                        0000_1001 TOM1_8    GTM       GTM OutputSGC_IO.959    O
                                        0000_1010 ATOM2_4   GTM       GTM ARU OuSGC_IO.951    O
                                        0000_1011 ATOM3_4   GTM       GTM ARU OuSGC_IO.951    O
                                 515    0000_1100 TIM0_3    GTM       GTM Input SGC_IO.681    I
                                 532    0000_0010 TIM2_4    GTM       GTM Input SGC_IO.231    I
   21.1   PI[15]                 143    0000_0000 GPIO143   SIUL2-GPIOGeneral Pu        -    I/O        -         -        1,4%      0,5%       X         X        106       106
                                        0000_0001 FEC_MDIO  ETHERNET  Ethernet (SGC_IO.961   I/O
                                        0000_1000 TOM0_9    GTM       GTM OutputSGC_IO.968    O
                                        0000_1001 TOM1_9    GTM       GTM OutputSGC_IO.969    O
                                        0000_1010 ATOM2_5   GTM       GTM ARU OuSGC_IO.961    O
                                        0000_1011 ATOM3_5   GTM       GTM ARU OuSGC_IO.961    O
                                 516    0000_1100 TIM0_4    GTM       GTM Input SGC_IO.781    I
                                 533    0000_0010 TIM2_5    GTM       GTM Input SGC_IO.241    I
                                 924    0000_0010 FEC_MDIO  ETHERNET  Ethernet (SGC_IO.223    I
                                  -     -         INT19     WKPU      Wake-up Ch        -     I
   32.2   PJ[0]                  144    0000_0000 GPIO144   SIUL2-GPIOGeneral Pu        -    I/O        -         -        3,9%      1,3%       X         X         86        86
                                        0000_1000 TOM0_3    GTM       GTM OutputSGC_IO.768    O
                                        0000_1001 TOM1_3    GTM       GTM OutputSGC_IO.769    O
                                        0000_1010 ATOM0_3   GTM       GTM ARU OuSGC_IO.761    O
                                        0000_1011 ATOM1_3   GTM       GTM ARU OuSGC_IO.761    O
                                 515    0000_0100 TIM0_3    GTM       GTM Input SGC_IO.641    I
                                 523    0000_0100 TIM1_3    GTM       GTM Input SGC_IO.144    I
                                 862    0000_0100 RXD       LINFlexD_1LinFlexD 1SGC_IO.194    I
                                 863    0000_1001 RXD       LINFlexD_1LinFlexD 1SGC_IO.194    I
   32.3   PJ[1]                  145    0000_0000 GPIO145   SIUL2-GPIOGeneral Pu        -    I/O        -         -        3,9%      1,3%       X         X         87        87
                                        0000_0010 TXD       LINFlexD_1LINFlexD 1SGC_IO.772    O
                                        0000_0011 TXD       LINFlexD_1LINFlexD 1SGC_IO.772    O
                                        0000_1000 TOM0_4    GTM       GTM OutputSGC_IO.778    O
                                        0000_1001 TOM1_4    GTM       GTM OutputSGC_IO.779    O
                                        0000_1010 ATOM0_4   GTM       GTM ARU OuSGC_IO.771    O
                                        0000_1011 ATOM1_4   GTM       GTM ARU OuSGC_IO.771    O
                                 516    0000_0100 TIM0_4    GTM       GTM Input SGC_IO.741    I
                                 524    0000_0100 TIM1_4    GTM       GTM Input SGC_IO.154    I
   23.0   PJ[2]                  146    0000_0000 GPIO146   SIUL2-GPIOGeneral Pu        -    I/O        -         -        3,4%      1,1%       X         X         89        89
                                        0000_1000 TOM0_10   GTM       GTM OutputSGC_IO.798    O
                                        0000_1001 TOM1_5    GTM       GTM OutputSGC_IO.799    O
                                        0000_1010 ATOM0_5   GTM       GTM ARU OuSGC_IO.791    O
                                        0000_1011 ATOM1_5   GTM       GTM ARU OuSGC_IO.791    O
                                 517    0000_0100 TIM0_5    GTM       GTM Input SGC_IO.841    I
                                 525    0000_0100 TIM1_5    GTM       GTM Input SGC_IO.164    I
   23.2   PJ[3]                  147    0000_0000 GPIO147   SIUL2-GPIOGeneral Pu        -    I/O        -         -        2,8%      0,9%       X         X         91        91
                                        0000_1000 TOM0_11   GTM       GTM OutputSGC_IO.818    O
                                        0000_1001 TOM1_6    GTM       GTM OutputSGC_IO.819    O
                                        0000_1010 ATOM2_1   GTM       GTM ARU OuSGC_IO.811    O
                                        0000_1011 ATOM3_1   GTM       GTM ARU OuSGC_IO.811    O
                                 518    0000_0100 TIM0_6    GTM       GTM Input SGC_IO.942    I
                                 526    0000_0100 TIM1_6    GTM       GTM Input SGC_IO.174    I
                                 863    0000_0100 RXD       LINFlexD_1LinFlexD 1        -     I
   23.3   PJ[4]                  148    0000_0000 GPIO148   SIUL2-GPIOGeneral Pu        -    I/O        -         -        2,7%      0,9%       X         X         92        92
                                        0000_0010 TXD       LINFlexD_1LINFlexD 1        -     O
                                        0000_1000 TOM0_12   GTM       GTM OutputSGC_IO.828    O
                                        0000_1001 TOM1_7    GTM       GTM OutputSGC_IO.829    O
                                        0000_1010 ATOM2_2   GTM       GTM ARU OuSGC_IO.821    O
                                        0000_1011 ATOM3_2   GTM       GTM ARU OuSGC_IO.821    O
                                 656    0000_0101 DSI0      DSPI_4    DSPI 4 DesSGC_IO.805    I
                                 657    0000_0101 DSI1      DSPI_4    DSPI 4 DesSGC_IO.815    I
                                 658    0000_0101 DSI2      DSPI_4    DSPI 4 DesSGC_IO.825    I
                                 659    0000_0101 DSI3      DSPI_4    DSPI 4 DesSGC_IO.835    I
                                 660    0000_0101 DSI4      DSPI_4    DSPI 4 DesSGC_IO.845    I
                                 661    0000_0101 DSI5      DSPI_4    DSPI 4 DesSGC_IO.855    I
                                 662    0000_0101 DSI6      DSPI_4    DSPI 4 DesSGC_IO.865    I
                                 663    0000_0101 DSI7      DSPI_4    DSPI 4 DesSGC_IO.875    I
                                 664    0000_0101 DSI8      DSPI_4    DSPI 4 DesSGC_IO.885    I
                                 665    0000_0101 DSI9      DSPI_4    DSPI 4 DesSGC_IO.895    I
                                 666    0000_0101 DSI10     DSPI_4    DSPI 4 DesSGC_IO.905    I
                                 667    0000_0101 DSI11     DSPI_4    DSPI 4 DesSGC_IO.915    I
                                 668    0000_0101 DSI12     DSPI_4    DSPI 4 DesSGC_IO.925    I
                                 669    0000_0101 DSI13     DSPI_4    DSPI 4 DesSGC_IO.935    I
                                 670    0000_0101 DSI14     DSPI_4    DSPI 4 DesSGC_IO.945    I
                                 671    0000_0101 DSI15     DSPI_4    DSPI 4 DesSGC_IO.955    I
                                 672    0000_0101 DSI16     DSPI_4    DSPI 4 DesSGC_IO.965    I
                                 673    0000_0101 DSI17     DSPI_4    DSPI 4 DesSGC_IO.976    I
                                 674    0000_0101 DSI18     DSPI_4    DSPI 4 DesSGC_IO.986    I
                                 675    0000_0101 DSI19     DSPI_4    DSPI 4 DesSGC_IO.996    I
                                 676    0000_0101 DSI20     DSPI_4    DSPI 4 DesSGC_IO.100    I
                                 677    0000_0101 DSI21     DSPI_4    DSPI 4 DesSGC_IO.101    I
                                 678    0000_0101 DSI22     DSPI_4    DSPI 4 DesSGC_IO.102    I
                                 679    0000_0101 DSI23     DSPI_4    DSPI 4 DesSGC_IO.103    I
                                 680    0000_0101 DSI24     DSPI_4    DSPI 4 DesSGC_IO.104    I
                                 681    0000_0101 DSI25     DSPI_4    DSPI 4 DesSGC_IO.105    I
                                 682    0000_0101 DSI26     DSPI_4    DSPI 4 DesSGC_IO.106    I
                                 683    0000_0101 DSI27     DSPI_4    DSPI 4 DesSGC_IO.107    I
                                 684    0000_0101 DSI28     DSPI_4    DSPI 4 DesSGC_IO.108    I
                                 685    0000_0101 DSI29     DSPI_4    DSPI 4 DesSGC_IO.109    I
                                 686    0000_0101 DSI30     DSPI_4    DSPI 4 DesSGC_IO.110    I
                                 687    0000_0101 DSI31     DSPI_4    DSPI 4 DesSGC_IO.111    I
                                 688    0000_0101 DSI0      DSPI_5    DSPI 5 DesSGC_IO.112    I
                                 689    0000_0101 DSI1      DSPI_5    DSPI 5 DesSGC_IO.113    I
                                 690    0000_0101 DSI2      DSPI_5    DSPI 5 DesSGC_IO.114    I
                                 691    0000_0101 DSI3      DSPI_5    DSPI 5 DesSGC_IO.115    I
                                 692    0000_0101 DSI4      DSPI_5    DSPI 5 DesSGC_IO.116    I
                                 693    0000_0101 DSI5      DSPI_5    DSPI 5 DesSGC_IO.117    I
                                 694    0000_0101 DSI6      DSPI_5    DSPI 5 DesSGC_IO.118    I
                                 695    0000_0101 DSI7      DSPI_5    DSPI 5 DesSGC_IO.119    I
                                 696    0000_0101 DSI8      DSPI_5    DSPI 5 DesSGC_IO.120    I
                                 697    0000_0101 DSI9      DSPI_5    DSPI 5 DesSGC_IO.121    I
                                 698    0000_0101 DSI10     DSPI_5    DSPI 5 DesSGC_IO.122    I
                                 699    0000_0101 DSI11     DSPI_5    DSPI 5 DesSGC_IO.123    I
                                 700    0000_0101 DSI12     DSPI_5    DSPI 5 DesSGC_IO.124    I
                                 701    0000_0101 DSI13     DSPI_5    DSPI 5 DesSGC_IO.125    I
                                 702    0000_0101 DSI14     DSPI_5    DSPI 5 DesSGC_IO.126    I
                                 703    0000_0101 DSI15     DSPI_5    DSPI 5 DesSGC_IO.127    I
                                 704    0000_0101 DSI16     DSPI_5    DSPI 5 DesSGC_IO.128    I
                                 705    0000_0101 DSI17     DSPI_5    DSPI 5 DesSGC_IO.129    I
                                 706    0000_0101 DSI18     DSPI_5    DSPI 5 DesSGC_IO.130    I
                                 707    0000_0101 DSI19     DSPI_5    DSPI 5 DesSGC_IO.131    I
                                 708    0000_0101 DSI20     DSPI_5    DSPI 5 DesSGC_IO.132    I
                                 709    0000_0101 DSI21     DSPI_5    DSPI 5 DesSGC_IO.133    I
                                 710    0000_0101 DSI22     DSPI_5    DSPI 5 DesSGC_IO.134    I
                                 711    0000_0101 DSI23     DSPI_5    DSPI 5 DesSGC_IO.135    I
                                 712    0000_0101 DSI24     DSPI_5    DSPI 5 DesSGC_IO.136    I
                                 713    0000_0101 DSI25     DSPI_5    DSPI 5 DesSGC_IO.137    I
                                 714    0000_0101 DSI26     DSPI_5    DSPI 5 DesSGC_IO.138    I
                                 715    0000_0101 DSI27     DSPI_5    DSPI 5 DesSGC_IO.139    I
                                 716    0000_0101 DSI28     DSPI_5    DSPI 5 DesSGC_IO.140    I
                                 717    0000_0101 DSI29     DSPI_5    DSPI 5 DesSGC_IO.141    I
                                 718    0000_0101 DSI30     DSPI_5    DSPI 5 DesSGC_IO.142    I
                                 719    0000_0101 DSI31     DSPI_5    DSPI 5 DesSGC_IO.143    I
                                 936    0000_0101 DSI32     DSPI_4    DSPI 4 DesSGC_IO.234    I
                                 937    0000_0101 DSI33     DSPI_4    DSPI 4 DesSGC_IO.235    I
                                 938    0000_0101 DSI34     DSPI_4    DSPI 4 DesSGC_IO.236    I
                                 939    0000_0101 DSI35     DSPI_4    DSPI 4 DesSGC_IO.237    I
                                 940    0000_0101 DSI36     DSPI_4    DSPI 4 DesSGC_IO.238    I
                                 941    0000_0101 DSI37     DSPI_4    DSPI 4 DesSGC_IO.239    I
                                 942    0000_0101 DSI38     DSPI_4    DSPI 4 DesSGC_IO.240    I
                                 943    0000_0101 DSI39     DSPI_4    DSPI 4 DesSGC_IO.241    I
                                 944    0000_0101 DSI40     DSPI_4    DSPI 4 DesSGC_IO.242    I
                                 945    0000_0101 DSI41     DSPI_4    DSPI 4 DesSGC_IO.243    I
                                 946    0000_0101 DSI42     DSPI_4    DSPI 4 DesSGC_IO.244    I
                                 947    0000_0101 DSI43     DSPI_4    DSPI 4 DesSGC_IO.245    I
                                 948    0000_0101 DSI44     DSPI_4    DSPI 4 DesSGC_IO.246    I
                                 949    0000_0101 DSI45     DSPI_4    DSPI 4 DesSGC_IO.247    I
                                 950    0000_0101 DSI46     DSPI_4    DSPI 4 DesSGC_IO.248    I
                                 951    0000_0101 DSI47     DSPI_4    DSPI 4 DesSGC_IO.249    I
                                 952    0000_0101 DSI48     DSPI_4    DSPI 4 DesSGC_IO.250    I
                                 953    0000_0101 DSI49     DSPI_4    DSPI 4 DesSGC_IO.251    I
                                 954    0000_0101 DSI50     DSPI_4    DSPI 4 DesSGC_IO.252    I
                                 955    0000_0101 DSI51     DSPI_4    DSPI 4 DesSGC_IO.253    I
                                 956    0000_0101 DSI52     DSPI_4    DSPI 4 DesSGC_IO.254    I
                                 957    0000_0101 DSI53     DSPI_4    DSPI 4 DesSGC_IO.255    I
                                 958    0000_0101 DSI54     DSPI_4    DSPI 4 DesSGC_IO.256    I
                                 959    0000_0101 DSI55     DSPI_4    DSPI 4 DesSGC_IO.257    I
                                 960    0000_0101 DSI56     DSPI_4    DSPI 4 DesSGC_IO.258    I
                                 961    0000_0101 DSI57     DSPI_4    DSPI 4 DesSGC_IO.259    I
                                 962    0000_0101 DSI58     DSPI_4    DSPI 4 DesSGC_IO.260    I
                                 963    0000_0101 DSI59     DSPI_4    DSPI 4 DesSGC_IO.261    I
                                 964    0000_0101 DSI60     DSPI_4    DSPI 4 DesSGC_IO.262    I
                                 965    0000_0101 DSI61     DSPI_4    DSPI 4 DesSGC_IO.263    I
                                 966    0000_0101 DSI62     DSPI_4    DSPI 4 DesSGC_IO.264    I
                                 967    0000_0101 DSI63     DSPI_4    DSPI 4 DesSGC_IO.265    I
                                 519    0000_0011 TIM0_7    GTM       GTM Input SGC_IO.102    I
                                 527    0000_0011 TIM1_7    GTM       GTM Input SGC_IO.182    I
   99.9   PZ[0]



 D2 - K2 (JPC5744M) Rev1.0
 Input Multiplexing Table
 Freescale / ST Microelectronics Confidential Proprietary
                                                               24-Aug-12
# xls extraction saved as *.prm
# do not delete or modify next line!
# TIM input table

      Instance               Input          SIUL2 MSCR ReSource Signal Select       Source Instance                Source Signal
         GTM                 TIM0_0              512           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PD[14]
                                                               0000_0010                IO_PAD                        PE[4]
                                                               0000_0011                IO_PAD                        PF[1]
                                                               0000_0100                IO_PAD                        PB[9]
                                                               0000_0101                IO_PAD                        PF[10]
                                                               0000_0110                IO_PAD                        PF[13]
                                                               0000_0111                IO_PAD                        PH[3]
                                                               0000_1000                IO_PAD                        PH[10]
                                                               0000_1001                IO_PAD                        PH[13]
                                                               0000_1010                   -                          Reserved
                                                               0000_1011                IO_PAD                        PA[3]
                                                               0000_1100                IO_PAD                        PC[3]
                                                               0000_1101                IO_PAD                        PC[2]
                                                          0000_1110-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_0              WATCHDOG_LIMIT_TRIGGER 3
                                                               0011_0001                SDADC_0                WATCHDOG_LIMIT_TRIGGER
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM0_1              513           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PD[15]
                                                               0000_0010                IO_PAD                        PG[0]
                                                               0000_0011                IO_PAD                        PF[0]
                                                               0000_0100                IO_PAD                        PB[10]
                                                               0000_0101                IO_PAD                        PF[9]
                                                               0000_0110                IO_PAD                        PD[7]
                                                               0000_0111                IO_PAD                        PH[0]
                                                               0000_1000                IO_PAD                        PH[4]
                                                               0000_1001                IO_PAD                        PF[4]
                                                               0000_1010                   -                          Reserved
                                                               0000_1011                IO_PAD                        PD[8]
                                                               0000_1100                IO_PAD                        PC[0]
                                                               0000_1101                IO_PAD                        PC[1]
                                                          0000_1110-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_2              WATCHDOG_LIMIT_TRIGGER 3
                                                               0011_0001                SDADC_0                WATCHDOG_LIMIT_TRIGGER
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM0_2              514           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[9]
                                                               0000_0010                IO_PAD                        PI[8]
                                                               0000_0011                IO_PAD                        PD[9]
                                                               0000_0100                IO_PAD                        PB[8]
                                                               0000_0101                IO_PAD                        PH[6]
                                                               0000_0110                IO_PAD                        PD[6]
                                                               0000_0111                IO_PAD                        PH[1]
                                                               0000_1000                IO_PAD                        PF[5]
                                                               0000_1001                IO_PAD                        PF[3]
                                                               0000_1010                   -                          Reserved
                                                               0000_1011                IO_PAD                        PF[6]
                                                          0000_1110-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_6              WATCHDOG_LIMIT_TRIGGER 3
                                                               0011_0001                SDADC_2                WATCHDOG_LIMIT_TRIGGER
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM0_3              515           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[8]
                                                               0000_0010                IO_PAD                        PI[9]
                                                               0000_0011                IO_PAD                        PD[10]
                                                               0000_0100                IO_PAD                        PJ[0]
                                                               0000_0101                IO_PAD                        PF[11]
                                                               0000_0110                IO_PAD                        PA[14]
                                                               0000_0111                IO_PAD                        PA[10]
                                                               0000_1000                IO_PAD                        PF[2]
                                                          0000_1001-0000_1010              -                          Reserved
                                                               0000_1011                IO_PAD                        PF[7]
                                                               0000_1100                IO_PAD                        PI[14]
                                                               0000_1101                IO_PAD                        PH[11]
                                                          0000_1110-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_0              WATCHDOG_LIMIT_TRIGGER 0
                                                               0011_0001                SDADC_3                WATCHDOG_LIMIT_TRIGGER
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM0_4              516           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[7]
                                                               0000_0010                IO_PAD                        PI[13]
                                                               0000_0011                IO_PAD                        PB[11]
                                                               0000_0100                IO_PAD                        PJ[1]
                                                               0000_0101                IO_PAD                        PF[12]
                                                               0000_0110                IO_PAD                        PA[8]
                                                               0000_0111                IO_PAD                        PA[11]
                                                               0000_1000                IO_PAD                        PH[15]
                                                          0000_1001-0000_1011              -                          Reserved
                                                               0000_1100                IO_PAD                        PI[15]
                                                               0000_1101                IO_PAD                        PF[15]
                                                          0000_1110-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_2              WATCHDOG_LIMIT_TRIGGER 0
                                                          0011_0001-1111_1111              -                          Reserved
         GTM                 TIM0_5              517           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[6]
                                                               0000_0010                IO_PAD                        PI[12]
                                                               0000_0011                IO_PAD                        PA[15]
                                                               0000_0100                IO_PAD                        PJ[2]
                                                               0000_0101                IO_PAD                        PA[9]
                                                               0000_0110                IO_PAD                        PH[2]
                                                               0000_0111                IO_PAD                        PH[12]
                                                          0000_1110-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_6              WATCHDOG_LIMIT_TRIGGER 0
                                                          0011_0001-1111_1111              -                          Reserved
         GTM                 TIM0_6              518           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[5]
                                                               0000_0010                IO_PAD                        PI[11]
                                                               0000_0011                IO_PAD                        PF[8]
                                                               0000_0100                IO_PAD                        PJ[3]
                                                               0000_0101                IO_PAD                        PF[14]
                                                               0000_0110                IO_PAD                        PE[10]
                                                               0000_0111                IO_PAD                        PH[14]
                                                          0000_1000-0000_1100              -                          Reserved
                                                               0000_1101                IO_PAD                        PG[13]
                                                          0000_1110-1111_1111              -                          Reserved
         GTM                 TIM0_7              519           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[4]
                                                               0000_0010                IO_PAD                        PI[10]
                                                               0000_0011                IO_PAD                        PJ[4]
                                                               0000_0100                IO_PAD                        PH[5]
                                                               0000_0101                IO_PAD                        PE[5]
                                                               0000_0110                IO_PAD                        PE[11]
                                                          0000_0111-0000_1100              -                          Reserved
                                                               0000_1101                IO_PAD                        PG[14]
                                                          0000_1110-1111_1111              -                          Reserved
         GTM                 TIM1_0              520           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PD[14]
                                                               0000_0010                IO_PAD                        PE[4]
                                                               0000_0011                IO_PAD                        PF[1]
                                                               0000_0100                IO_PAD                        PB[9]
                                                               0000_0101                IO_PAD                        PF[10]
                                                               0000_0110                IO_PAD                        PF[13]
                                                               0000_0111                IO_PAD                        PH[3]
                                                               0000_1000                IO_PAD                        PH[10]
                                                               0000_1001                IO_PAD                        PH[13]
                                                               0000_1010                   -                          Reserved
                                                               0000_1011                IO_PAD                        PC[3]
                                                               0000_1100                IO_PAD                        PC[2]
                                                               0000_1101                IO_PAD                        PD[5]
                                                               0000_1110                IO_PAD                        PG[15]
                                                               0000_1111                IO_PAD                        PD[0]
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_0              WATCHDOG_LIMIT_TRIGGER 3
                                                               0011_0001                SDADC_0                WATCHDOG_LIMIT_TRIGGER
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM1_1              521           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PD[15]
                                                               0000_0010                IO_PAD                        PG[0]
                                                               0000_0011                IO_PAD                        PF[0]
                                                               0000_0100                IO_PAD                        PB[10]
                                                               0000_0101                IO_PAD                        PF[9]
                                                               0000_0110                IO_PAD                        PD[7]
                                                               0000_0111                IO_PAD                        PH[0]
                                                               0000_1000                IO_PAD                        PH[4]
                                                               0000_1001                IO_PAD                        PF[4]
                                                               0000_1010                   -                          Reserved
                                                               0000_1011                IO_PAD                        PC[1]
                                                               0000_1100                IO_PAD                        PC[0]
                                                               0000_1101                IO_PAD                        PE[8]
                                                               0000_1110                   -                          Reserved
                                                               0000_1111                IO_PAD                        PE[12]
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_2              WATCHDOG_LIMIT_TRIGGER 3
                                                               0011_0001                SDADC_0                WATCHDOG_LIMIT_TRIGGER
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM1_2              522           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[9]
                                                               0000_0010                IO_PAD                        PI[8]
                                                               0000_0011                IO_PAD                        PD[9]
                                                               0000_0100                IO_PAD                        PB[8]
                                                               0000_0101                IO_PAD                        PH[6]
                                                               0000_0110                IO_PAD                        PD[6]
                                                               0000_0111                IO_PAD                        PH[1]
                                                               0000_1000                IO_PAD                        PF[5]
                                                               0000_1001                IO_PAD                        PF[3]
                                                               0000_1010                   -                          Reserved
                                                               0000_1011                IO_PAD                        PE[0]
                                                               0000_1100                   -                          Reserved
                                                               0000_1101                IO_PAD                        PE[9]
                                                               0000_1110                IO_PAD                        PH[9]
                                                               0000_1111                IO_PAD                        PC[15]
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_6              WATCHDOG_LIMIT_TRIGGER 3
                                                               0011_0001                SDADC_2                WATCHDOG_LIMIT_TRIGGER
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM1_3              523           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[8]
                                                               0000_0010                IO_PAD                        PI[9]
                                                               0000_0011                IO_PAD                        PD[10]
                                                               0000_0100                IO_PAD                        PJ[0]
                                                               0000_0101                IO_PAD                        PF[11]
                                                               0000_0110                IO_PAD                        PA[14]
                                                               0000_0111                IO_PAD                        PA[10]
                                                               0000_1000                IO_PAD                        PF[2]
                                                          0000_1001-0000_1010              -                          Reserved
                                                               0000_1011                IO_PAD                        PE[1]
                                                               0000_1100                   -                          Reserved
                                                               0000_1101                IO_PAD                        PA[2]
                                                               0000_1110                IO_PAD                        PH[8]
                                                               0000_1111                IO_PAD                        PC[14]
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_0              WATCHDOG_LIMIT_TRIGGER 1
                                                               0011_0001                SDADC_3                WATCHDOG_LIMIT_TRIGGER
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM1_4              524           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[7]
                                                               0000_0010                IO_PAD                        PI[13]
                                                               0000_0011                IO_PAD                        PB[11]
                                                               0000_0100                IO_PAD                        PJ[1]
                                                               0000_0101                IO_PAD                        PF[12]
                                                               0000_0110                IO_PAD                        PA[8]
                                                               0000_0111                IO_PAD                        PA[11]
                                                               0000_1000                IO_PAD                        PH[15]
                                                          0000_1001-0000_1010              -                          Reserved
                                                               0000_1011                IO_PAD                        PE[2]
                                                               0000_1100                   -                          Reserved
                                                               0000_1101                IO_PAD                        PA[1]
                                                               0000_1110                IO_PAD                        PH[7]
                                                               0000_1111                IO_PAD                        PC[13]
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_2              WATCHDOG_LIMIT_TRIGGER 1
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM1_5              525           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[6]
                                                               0000_0010                IO_PAD                        PI[12]
                                                               0000_0011                IO_PAD                        PA[15]
                                                               0000_0100                IO_PAD                        PJ[2]
                                                               0000_0101                IO_PAD                        PA[9]
                                                               0000_0110                IO_PAD                        PH[2]
                                                               0000_0111                IO_PAD                        PH[12]
                                                          0000_1000-0000_1010              -                          Reserved
                                                               0000_1011                IO_PAD                        PD[12]
                                                               0000_1100                IO_PAD                        PE[6]
                                                               0000_1101                IO_PAD                        PA[12]
                                                               0000_1110                IO_PAD                        PD[3]
                                                               0000_1111                IO_PAD                        PC[12]
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_6              WATCHDOG_LIMIT_TRIGGER 1
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM1_6              526           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[5]
                                                               0000_0010                IO_PAD                        PI[11]
                                                               0000_0011                IO_PAD                        PF[8]
                                                               0000_0100                IO_PAD                        PJ[3]
                                                               0000_0101                IO_PAD                        PF[14]
                                                               0000_0110                IO_PAD                        PE[10]
                                                               0000_0111                IO_PAD                        PH[14]
                                                          0000_1000-0000_1010              -                          Reserved
                                                               0000_1011                IO_PAD                        PD[13]
                                                               0000_1100                IO_PAD                        PE[7]
                                                               0000_1101                IO_PAD                        PA[13]
                                                               0000_1110                IO_PAD                        PD[2]
                                                               0000_1111                IO_PAD                        PC[11]
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-1111_1111              -                          Reserved
         GTM                 TIM1_7              527           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[4]
                                                               0000_0010                IO_PAD                        PI[10]
                                                               0000_0011                IO_PAD                        PJ[4]
                                                               0000_0100                IO_PAD                        PH[5]
                                                               0000_0101                IO_PAD                        PE[5]
                                                               0000_0110                IO_PAD                        PE[11]
                                                          0000_0111-0000_1010              -                          Reserved
                                                               0000_1011                IO_PAD                        PE[3]
                                                               0000_1100                IO_PAD                        PD[4]
                                                               0000_1101                IO_PAD                        PA[0]
                                                               0000_1110                IO_PAD                        PD[1]
                                                               0000_1111                IO_PAD                        PC[10]
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-1111_1111              -                          Reserved
         GTM                 TIM2_0              528           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[3]
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PA[3]
                                                               0000_0100                IO_PAD                        PD[5]
                                                               0000_0101                IO_PAD                        PG[15]
                                                               0000_0110                IO_PAD                        PD[0]
                                                          0000_0111-0000_1010              -                          Reserved
                                                               0000_1011                IO_PAD                        PE[4]
                                                               0000_1100                IO_PAD                        PF[1]
                                                               0000_1101                IO_PAD                        PB[9]
                                                               0000_1110                IO_PAD                        PA[3]
                                                               0000_1111                   -                          Reserved
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_0              WATCHDOG_LIMIT_TRIGGER 2
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM2_1              529           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[1]
                                                               0000_0010                IO_PAD                        PC[0]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PE[8]
                                                               0000_0101                IO_PAD                        PE[12]
                                                          0000_0110-0000_1010              -                          Reserved
                                                               0000_1011                IO_PAD                        PG[0]
                                                               0000_1100                IO_PAD                        PF[0]
                                                               0000_1101                IO_PAD                        PB[10]
                                                               0000_1110                IO_PAD                        PD[8]
                                                               0000_1111                IO_PAD                        PH[8]
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_2              WATCHDOG_LIMIT_TRIGGER 2
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM2_2              530           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PE[0]
                                                               0000_0010                IO_PAD                        PF[6]
                                                               0000_0011                IO_PAD                        PE[9]
                                                               0000_0100                IO_PAD                        PH[9]
                                                               0000_0101                IO_PAD                        PC[15]
                                                          0000_0110-0000_1010              -                          Reserved
                                                               0000_1011                IO_PAD                        PI[8]
                                                               0000_1100                IO_PAD                        PD[9]
                                                               0000_1101                IO_PAD                        PB[8]
                                                               0000_1110                   -                          Reserved
                                                               0000_1111                IO_PAD                        PH[7]
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_6              WATCHDOG_LIMIT_TRIGGER 2
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM2_3              531           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PE[1]
                                                               0000_0010                IO_PAD                        PF[7]
                                                               0000_0011                IO_PAD                        PH[11]
                                                               0000_0100                IO_PAD                        PA[2]
                                                               0000_0101                IO_PAD                        PH[8]
                                                               0000_0110                IO_PAD                        PC[14]
                                                          0000_0111-0000_1010              -                          Reserved
                                                               0000_1011                IO_PAD                        PI[9]
                                                               0000_1100                IO_PAD                        PD[10]
                                                         0000_1101 - 0000_1110             -                          Reserved
                                                               0000_1111                IO_PAD                        PH[9]
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_0              WATCHDOG_LIMIT_TRIGGER 2
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM2_4              532           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PE[2]
                                                               0000_0010                IO_PAD                        PI[14]
                                                               0000_0011                IO_PAD                        PF[15]
                                                               0000_0100                IO_PAD                        PA[1]
                                                               0000_0101                IO_PAD                        PH[7]
                                                               0000_0110                IO_PAD                        PC[13]
                                                          0000_0111-0000_1010              -                          Reserved
                                                               0000_1011                IO_PAD                        PI[13]
                                                               0000_1100                IO_PAD                        PB[11]
                                                          0000_1101-0000_1111              -                          Reserved
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_2              WATCHDOG_LIMIT_TRIGGER 2
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM2_5              533           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PD[12]
                                                               0000_0010                IO_PAD                        PI[15]
                                                               0000_0011                IO_PAD                        PE[6]
                                                               0000_0100                IO_PAD                        PA[12]
                                                               0000_0101                IO_PAD                        PD[3]
                                                               0000_0110                IO_PAD                        PC[12]
                                                          0000_0111-0000_1010              -                          Reserved
                                                               0000_1011                IO_PAD                        PI[12]
                                                          0000_1100-0000_1111              -                          Reserved
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-0001_1111              -                          Reserved
                                                               0011_0000                SARADC_6              WATCHDOG_LIMIT_TRIGGER 2
                                                          0011_0010-1111_1111              -                          Reserved
         GTM                 TIM2_6              534           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PD[13]
                                                               0000_0010                IO_PAD                        PG[13]
                                                               0000_0011                IO_PAD                        PE[7]
                                                               0000_0100                IO_PAD                        PA[13]
                                                               0000_0101                IO_PAD                        PD[2]
                                                               0000_0110                IO_PAD                        PC[11]
                                                          0000_0111-0000_1010              -                          Reserved
                                                               0000_1011                IO_PAD                        PI[11]
                                                          0000_1100-0000_1111              -                          Reserved
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-1111_1111              -                          Reserved
         GTM                 TIM2_7              535           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PE[3]
                                                               0000_0010                IO_PAD                        PG[14]
                                                               0000_0011                IO_PAD                        PD[4]
                                                               0000_0100                IO_PAD                        PA[0]
                                                               0000_0101                IO_PAD                        PD[1]
                                                               0000_0110                IO_PAD                        PC[10]
                                                          0000_0111-0000_1010              -                          Reserved
                                                               0000_1011                IO_PAD                        PI[10]
                                                          0000_1100-0000_1111              -                          Reserved
                                                               0001_0000              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0001              SDADC_0               VALID_DATA_AVAILABLE
                                                               0001_0010              SDADC_2               VALID_DATA_AVAILABLE
                                                               0001_0011              SDADC_3               VALID_DATA_AVAILABLE
                                                          0001_0100-1111_1111              -                          Reserved
      SARADC_0         IND_INJECTION_TRG         608           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PA[0]
                                                               0000_0010                IO_PAD                        PH[1]
                                                               0000_0011                IO_PAD                        PF[5]
                                                               0000_0100                   -                          Reserved
                                                               0000_0101                IO_PAD                        PH[13]
                                                               0000_0110                IO_PAD                        PF[2]
                                                          0000_0111-0000_1000              -                          Reserved
                                                               0000_1001                IO_PAD                        PH[12]
                                                               0000_1010                IO_PAD                        PF[14]
                                                               0000_1011                IO_PAD                        PE[10]
                                                               0000_1100                IO_PAD                        PG[15]
                                                          0000_1101-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_6
                                                               0001_0001                  GTM                          TOM0_7
                                                               0001_0010                  GTM                         TOM0_13
                                                               0001_0011                  GTM                         TOM0_14
                                                               0001_0100                  GTM                         ATOM0_4
                                                               0001_0101                  GTM                         ATOM0_5
                                                               0001_0110                  GTM                         ATOM0_6
                                                               0001_0111                  GTM                         ATOM0_7
                                                               0001_1000                  GTM                          TOM1_6
                                                               0001_1001                  GTM                          TOM1_7
                                                               0001_1010                  GTM                         TOM1_13
                                                               0001_1011                  GTM                         TOM1_14
                                                               0001_1100                  GTM                         ATOM1_4
                                                               0001_1101                  GTM                         ATOM1_5
                                                               0001_1110                  GTM                         ATOM1_6
                                                               0001_1111                  GTM                         ATOM1_7
                                                          0010_0000-1111_1111              -                          Reserved
      SARADC_2         IND_INJECTION_TRG         610           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PA[0]
                                                               0000_0010                IO_PAD                        PH[1]
                                                               0000_0011                IO_PAD                        PF[5]
                                                               0000_0100                   -                          Reserved
                                                               0000_0101                IO_PAD                        PH[13]
                                                               0000_0110                IO_PAD                        PF[2]
                                                          0000_0111-0000_1000              -                          Reserved
                                                               0000_1001                IO_PAD                        PH[12]
                                                               0000_1010                IO_PAD                        PF[14]
                                                               0000_1011                IO_PAD                        PE[10]
                                                               0000_1100                IO_PAD                        PG[15]
                                                          0000_1101-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_6
                                                               0001_0001                  GTM                          TOM0_7
                                                               0001_0010                  GTM                         TOM0_13
                                                               0001_0011                  GTM                         TOM0_14
                                                               0001_0100                  GTM                         ATOM0_4
                                                               0001_0101                  GTM                         ATOM0_5
                                                               0001_0110                  GTM                         ATOM0_6
                                                               0001_0111                  GTM                         ATOM0_7
                                                               0001_1000                  GTM                          TOM1_6
                                                               0001_1001                  GTM                          TOM1_7
                                                               0001_1010                  GTM                         TOM1_13
                                                               0001_1011                  GTM                         TOM1_14
                                                               0001_1100                  GTM                         ATOM1_4
                                                               0001_1101                  GTM                         ATOM1_5
                                                               0001_1110                  GTM                         ATOM1_6
                                                               0001_1111                  GTM                         ATOM1_7
                                                          0010_0000-1111_1111              -                          Reserved
      SARADC_4         IND_INJECTION_TRG         612           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PA[0]
                                                               0000_0010                IO_PAD                        PH[1]
                                                               0000_0011                IO_PAD                        PF[5]
                                                               0000_0100                   -                          Reserved
                                                               0000_0101                IO_PAD                        PH[13]
                                                               0000_0110                IO_PAD                        PF[2]
                                                          0000_0111-0000_1000              -                          Reserved
                                                               0000_1001                IO_PAD                        PH[12]
                                                               0000_1010                IO_PAD                        PF[14]
                                                               0000_1011                IO_PAD                        PE[10]
                                                               0000_1100                IO_PAD                        PG[15]
                                                          0000_1101-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_6
                                                               0001_0001                  GTM                          TOM0_7
                                                               0001_0010                  GTM                         TOM0_13
                                                               0001_0011                  GTM                         TOM0_14
                                                               0001_0100                  GTM                         ATOM0_4
                                                               0001_0101                  GTM                         ATOM0_5
                                                               0001_0110                  GTM                         ATOM0_6
                                                               0001_0111                  GTM                         ATOM0_7
                                                               0001_1000                  GTM                          TOM1_6
                                                               0001_1001                  GTM                          TOM1_7
                                                               0001_1010                  GTM                         TOM1_13
                                                               0001_1011                  GTM                         TOM1_14
                                                               0001_1100                  GTM                         ATOM1_4
                                                               0001_1101                  GTM                         ATOM1_5
                                                               0001_1110                  GTM                         ATOM1_6
                                                               0001_1111                  GTM                         ATOM1_7
                                                          0010_0000-1111_1111              -                          Reserved
      SARADC_6         IND_INJECTION_TRG         614           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PA[0]
                                                               0000_0010                IO_PAD                        PH[1]
                                                               0000_0011                IO_PAD                        PF[5]
                                                               0000_0100                   -                          Reserved
                                                               0000_0101                IO_PAD                        PH[13]
                                                               0000_0110                IO_PAD                        PF[2]
                                                          0000_0111-0000_1000              -                          Reserved
                                                               0000_1001                IO_PAD                        PH[12]
                                                               0000_1010                IO_PAD                        PF[14]
                                                               0000_1011                IO_PAD                        PE[10]
                                                               0000_1100                IO_PAD                        PG[15]
                                                          0000_1101-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_6
                                                               0001_0001                  GTM                          TOM0_7
                                                               0001_0010                  GTM                         TOM0_13
                                                               0001_0011                  GTM                         TOM0_14
                                                               0001_0100                  GTM                         ATOM0_4
                                                               0001_0101                  GTM                         ATOM0_5
                                                               0001_0110                  GTM                         ATOM0_6
                                                               0001_0111                  GTM                         ATOM0_7
                                                               0001_1000                  GTM                          TOM1_6
                                                               0001_1001                  GTM                          TOM1_7
                                                               0001_1010                  GTM                         TOM1_13
                                                               0001_1011                  GTM                         TOM1_14
                                                               0001_1100                  GTM                         ATOM1_4
                                                               0001_1101                  GTM                         ATOM1_5
                                                               0001_1110                  GTM                         ATOM1_6
                                                               0001_1111                  GTM                         ATOM1_7
                                                          0010_0000-1111_1111              -                          Reserved
      SARADC_0           IND_START_TRG           624           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PA[0]
                                                               0000_0010                IO_PAD                        PH[1]
                                                               0000_0011                IO_PAD                        PF[5]
                                                               0000_0100                   -                          Reserved
                                                               0000_0101                IO_PAD                        PH[13]
                                                               0000_0110                IO_PAD                        PF[2]
                                                          0000_0111-0000_1000              -                          Reserved
                                                               0000_1001                IO_PAD                        PH[12]
                                                               0000_1010                IO_PAD                        PF[14]
                                                               0000_1011                IO_PAD                        PE[10]
                                                               0000_1100                IO_PAD                        PG[15]
                                                          0000_1101-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_6
                                                               0001_0001                  GTM                          TOM0_7
                                                               0001_0010                  GTM                         TOM0_13
                                                               0001_0011                  GTM                         TOM0_14
                                                               0001_0100                  GTM                         ATOM0_4
                                                               0001_0101                  GTM                         ATOM0_5
                                                               0001_0110                  GTM                         ATOM0_6
                                                               0001_0111                  GTM                         ATOM0_7
                                                               0001_1000                  GTM                          TOM1_6
                                                               0001_1001                  GTM                          TOM1_7
                                                               0001_1010                  GTM                         TOM1_13
                                                               0001_1011                  GTM                         TOM1_14
                                                               0001_1100                  GTM                         ATOM1_4
                                                               0001_1101                  GTM                         ATOM1_5
                                                               0001_1110                  GTM                         ATOM1_6
                                                               0001_1111                  GTM                         ATOM1_7
                                                          0010_0000-1111_1111              -                          Reserved
      SARADC_2           IND_START_TRG           626           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PA[0]
                                                               0000_0010                IO_PAD                        PH[1]
                                                               0000_0011                IO_PAD                        PF[5]
                                                               0000_0100                   -                          Reserved
                                                               0000_0101                IO_PAD                        PH[13]
                                                               0000_0110                IO_PAD                        PF[2]
                                                          0000_0111-0000_1000              -                          Reserved
                                                               0000_1001                IO_PAD                        PH[12]
                                                               0000_1010                IO_PAD                        PF[14]
                                                               0000_1011                IO_PAD                        PE[10]
                                                               0000_1100                IO_PAD                        PG[15]
                                                          0000_1101-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_6
                                                               0001_0001                  GTM                          TOM0_7
                                                               0001_0010                  GTM                         TOM0_13
                                                               0001_0011                  GTM                         TOM0_14
                                                               0001_0100                  GTM                         ATOM0_4
                                                               0001_0101                  GTM                         ATOM0_5
                                                               0001_0110                  GTM                         ATOM0_6
                                                               0001_0111                  GTM                         ATOM0_7
                                                               0001_1000                  GTM                          TOM1_6
                                                               0001_1001                  GTM                          TOM1_7
                                                               0001_1010                  GTM                         TOM1_13
                                                               0001_1011                  GTM                         TOM1_14
                                                               0001_1100                  GTM                         ATOM1_4
                                                               0001_1101                  GTM                         ATOM1_5
                                                               0001_1110                  GTM                         ATOM1_6
                                                               0001_1111                  GTM                         ATOM1_7
                                                          0010_0000-1111_1111              -                          Reserved
      SARADC_4           IND_START_TRG           628           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PA[0]
                                                               0000_0010                IO_PAD                        PH[1]
                                                               0000_0011                IO_PAD                        PF[5]
                                                               0000_0100                   -                          Reserved
                                                               0000_0101                IO_PAD                        PH[13]
                                                               0000_0110                IO_PAD                        PF[2]
                                                          0000_0111-0000_1000              -                          Reserved
                                                               0000_1001                IO_PAD                        PH[12]
                                                               0000_1010                IO_PAD                        PF[14]
                                                               0000_1011                IO_PAD                        PE[10]
                                                               0000_1100                IO_PAD                        PG[15]
                                                          0000_1101-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_6
                                                               0001_0001                  GTM                          TOM0_7
                                                               0001_0010                  GTM                         TOM0_13
                                                               0001_0011                  GTM                         TOM0_14
                                                               0001_0100                  GTM                         ATOM0_4
                                                               0001_0101                  GTM                         ATOM0_5
                                                               0001_0110                  GTM                         ATOM0_6
                                                               0001_0111                  GTM                         ATOM0_7
                                                               0001_1000                  GTM                          TOM1_6
                                                               0001_1001                  GTM                          TOM1_7
                                                               0001_1010                  GTM                         TOM1_13
                                                               0001_1011                  GTM                         TOM1_14
                                                               0001_1100                  GTM                         ATOM1_4
                                                               0001_1101                  GTM                         ATOM1_5
                                                               0001_1110                  GTM                         ATOM1_6
                                                               0001_1111                  GTM                         ATOM1_7
                                                          0010_0000-1111_1111              -                          Reserved
      SARADC_6           IND_START_TRG           630           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PA[0]
                                                               0000_0010                IO_PAD                        PH[1]
                                                               0000_0011                IO_PAD                        PF[5]
                                                               0000_0100                   -                          Reserved
                                                               0000_0101                IO_PAD                        PH[13]
                                                               0000_0110                IO_PAD                        PF[2]
                                                          0000_0111-0000_1000              -                          Reserved
                                                               0000_1001                IO_PAD                        PH[12]
                                                               0000_1010                IO_PAD                        PF[14]
                                                               0000_1011                IO_PAD                        PE[10]
                                                               0000_1100                IO_PAD                        PG[15]
                                                          0000_1101-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_6
                                                               0001_0001                  GTM                          TOM0_7
                                                               0001_0010                  GTM                         TOM0_13
                                                               0001_0011                  GTM                         TOM0_14
                                                               0001_0100                  GTM                         ATOM0_4
                                                               0001_0101                  GTM                         ATOM0_5
                                                               0001_0110                  GTM                         ATOM0_6
                                                               0001_0111                  GTM                         ATOM0_7
                                                               0001_1000                  GTM                          TOM1_6
                                                               0001_1001                  GTM                          TOM1_7
                                                               0001_1010                  GTM                         TOM1_13
                                                               0001_1011                  GTM                         TOM1_14
                                                               0001_1100                  GTM                         ATOM1_4
                                                               0001_1101                  GTM                         ATOM1_5
                                                               0001_1110                  GTM                         ATOM1_6
                                                               0001_1111                  GTM                         ATOM1_7
                                                          0010_0000-1111_1111              -                          Reserved
      SARADC_B         IND_INJECTION_TRG         638           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PA[0]
                                                               0000_0010                IO_PAD                        PH[1]
                                                               0000_0011                IO_PAD                        PF[5]
                                                               0000_0100                   -                          Reserved
                                                               0000_0101                IO_PAD                        PH[13]
                                                               0000_0110                IO_PAD                        PF[2]
                                                          0000_0111-0000_1000              -                          Reserved
                                                               0000_1001                IO_PAD                        PH[12]
                                                               0000_1010                IO_PAD                        PF[14]
                                                               0000_1011                IO_PAD                        PE[10]
                                                               0000_1100                IO_PAD                        PG[15]
                                                          0000_1101-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_6
                                                               0001_0001                  GTM                          TOM0_7
                                                               0001_0010                  GTM                         TOM0_13
                                                               0001_0011                  GTM                         TOM0_14
                                                               0001_0100                  GTM                         ATOM0_4
                                                               0001_0101                  GTM                         ATOM0_5
                                                               0001_0110                  GTM                         ATOM0_6
                                                               0001_0111                  GTM                         ATOM0_7
                                                               0001_1000                  GTM                          TOM1_6
                                                               0001_1001                  GTM                          TOM1_7
                                                               0001_1010                  GTM                         TOM1_13
                                                               0001_1011                  GTM                         TOM1_14
                                                               0001_1100                  GTM                         ATOM1_4
                                                               0001_1101                  GTM                         ATOM1_5
                                                               0001_1110                  GTM                         ATOM1_6
                                                               0001_1111                  GTM                         ATOM1_7
                                                          0010_0000-1111_1111              -                          Reserved
      SARADC_B           IND_START_TRG           639           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PA[0]
                                                               0000_0010                IO_PAD                        PH[1]
                                                               0000_0011                IO_PAD                        PF[5]
                                                               0000_0100                   -                          Reserved
                                                               0000_0101                IO_PAD                        PH[13]
                                                               0000_0110                IO_PAD                        PF[2]
                                                          0000_0111-0000_1000              -                          Reserved
                                                               0000_1001                IO_PAD                        PH[12]
                                                               0000_1010                IO_PAD                        PF[14]
                                                               0000_1011                IO_PAD                        PE[10]
                                                               0000_1100                IO_PAD                        PG[15]
                                                          0000_1101-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_6
                                                               0001_0001                  GTM                          TOM0_7
                                                               0001_0010                  GTM                         TOM0_13
                                                               0001_0011                  GTM                         TOM0_14
                                                               0001_0100                  GTM                         ATOM0_4
                                                               0001_0101                  GTM                         ATOM0_5
                                                               0001_0110                  GTM                         ATOM0_6
                                                               0001_0111                  GTM                         ATOM0_7
                                                               0001_1000                  GTM                          TOM1_6
                                                               0001_1001                  GTM                          TOM1_7
                                                               0001_1010                  GTM                         TOM1_13
                                                               0001_1011                  GTM                         TOM1_14
                                                               0001_1100                  GTM                         ATOM1_4
                                                               0001_1101                  GTM                         ATOM1_5
                                                               0001_1110                  GTM                         ATOM1_6
                                                               0001_1111                  GTM                         ATOM1_7
                                                          0010_0000-1111_1111              -                          Reserved
       SDADC_0             DMA_INTEN             640           0000_0000                   -                        disable-low
                                                          0000_0001-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_6
                                                               0001_0001                  GTM                          TOM0_7
                                                               0001_0010                  GTM                         TOM0_13
                                                               0001_0011                  GTM                         TOM0_14
                                                               0001_0100                  GTM                         ATOM0_4
                                                               0001_0101                  GTM                         ATOM0_5
                                                               0001_0110                  GTM                         ATOM0_6
                                                               0001_0111                  GTM                         ATOM0_7
                                                               0001_1000                  GTM                          TOM1_6
                                                               0001_1001                  GTM                          TOM1_7
                                                               0001_1010                  GTM                         TOM1_13
                                                               0001_1011                  GTM                         TOM1_14
                                                               0001_1100                  GTM                         ATOM2_4
                                                               0001_1101                  GTM                         ATOM2_5
                                                               0001_1110                  GTM                         ATOM2_6
                                                               0001_1111                  GTM                         ATOM2_7
                                                          0010_0000-1111_1111              -                          Reserved
       SDADC_2             DMA_INTEN             642           0000_0000                   -                        disable-low
                                                          0000_0001-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_6
                                                               0001_0001                  GTM                          TOM0_7
                                                               0001_0010                  GTM                         TOM0_13
                                                               0001_0011                  GTM                         TOM0_14
                                                               0001_0100                  GTM                         ATOM0_4
                                                               0001_0101                  GTM                         ATOM0_5
                                                               0001_0110                  GTM                         ATOM0_6
                                                               0001_0111                  GTM                         ATOM0_7
                                                               0001_1000                  GTM                          TOM1_6
                                                               0001_1001                  GTM                          TOM1_7
                                                               0001_1010                  GTM                         TOM1_13
                                                               0001_1011                  GTM                         TOM1_14
                                                               0001_1100                  GTM                         ATOM2_4
                                                               0001_1101                  GTM                         ATOM2_5
                                                               0001_1110                  GTM                         ATOM2_6
                                                               0001_1111                  GTM                         ATOM2_7
                                                          0010_0000-1111_1111              -                          Reserved
       SDADC_3             DMA_INTEN             643           0000_0000                   -                        disable-low
                                                          0000_0001-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_6
                                                               0001_0001                  GTM                          TOM0_7
                                                               0001_0010                  GTM                         TOM0_13
                                                               0001_0011                  GTM                         TOM0_14
                                                               0001_0100                  GTM                         ATOM0_4
                                                               0001_0101                  GTM                         ATOM0_5
                                                               0001_0110                  GTM                         ATOM0_6
                                                               0001_0111                  GTM                         ATOM0_7
                                                               0001_1000                  GTM                          TOM1_6
                                                               0001_1001                  GTM                          TOM1_7
                                                               0001_1010                  GTM                         TOM1_13
                                                               0001_1011                  GTM                         TOM1_14
                                                               0001_1100                  GTM                         ATOM2_4
                                                               0001_1101                  GTM                         ATOM2_5
                                                               0001_1110                  GTM                         ATOM2_6
                                                               0001_1111                  GTM                         ATOM2_7
                                                          0010_0000-1111_1111              -                          Reserved
       DSPI_4                 DSI0               656           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                 DSI1               657           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                 DSI2               658           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                 DSI3               659           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                 DSI4               660           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                 DSI5               661           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                 DSI6               662           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                 DSI7               663           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                 DSI8               664           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                 DSI9               665           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI10               666           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI11               667           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI12               668           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI13               669           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI14               670           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI15               671           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI16               672           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI17               673           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI18               674           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI19               675           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI20               676           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI21               677           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI22               678           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI23               679           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI24               680           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI25               681           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI26               682           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI27               683           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI28               684           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI29               685           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI30               686           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_4                DSI31               687           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_0
                                                               0001_0001                  GTM                          TOM0_1
                                                               0001_0010                  GTM                          TOM0_2
                                                               0001_0011                  GTM                          TOM0_3
                                                               0001_0100                  GTM                          TOM0_4
                                                               0001_0101                  GTM                          TOM0_5
                                                               0001_0110                  GTM                          TOM0_6
                                                               0001_0111                  GTM                          TOM0_7
                                                               0001_1000                  GTM                          TOM0_8
                                                               0001_1001                  GTM                          TOM0_9
                                                               0001_1010                  GTM                         TOM0_10
                                                               0001_1011                  GTM                         TOM0_11
                                                               0001_1100                  GTM                         TOM0_12
                                                               0001_1101                  GTM                         TOM0_13
                                                               0001_1110                  GTM                         TOM0_14
                                                               0001_1111                  GTM                         TOM0_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                               0100_0000                  GTM                          TOM1_0
                                                               0100_0001                  GTM                          TOM1_1
                                                               0100_0010                  GTM                          TOM1_2
                                                               0100_0011                  GTM                          TOM1_3
                                                               0100_0100                  GTM                          TOM1_4
                                                               0100_0101                  GTM                          TOM1_5
                                                               0100_0110                  GTM                          TOM1_6
                                                               0100_0111                  GTM                          TOM1_7
                                                               0100_1000                  GTM                          TOM1_8
                                                               0100_1001                  GTM                          TOM1_9
                                                               0100_1010                  GTM                         TOM1_10
                                                               0100_1011                  GTM                         TOM1_11
                                                               0100_1100                  GTM                         TOM1_12
                                                               0100_1101                  GTM                         TOM1_13
                                                               0100_1110                  GTM                         TOM1_14
                                                               0100_1111                  GTM                         TOM1_15
       DSPI_5                 DSI0               688           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                 DSI1               689           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                 DSI2               690           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                 DSI3               691           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                 DSI4               692           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                 DSI5               693           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                 DSI6               694           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                 DSI7               695           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                 DSI8               696           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                 DSI9               697           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                DSI10               698           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                DSI11               699           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                DSI12               700           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                DSI13               701           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                DSI14               702           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                DSI15               703           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0001_0111              -                          Reserved
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                          0010_1000-0010_1111              -                          Reserved
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                          0011_1000-1111_1111              -                          Reserved
       DSPI_5                DSI16               704           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI17               705           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI18               706           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI19               707           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI20               708           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI21               709           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI22               710           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI23               711           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI24               712           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI25               713           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI26               714           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI27               715           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI28               716           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI29               717           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI30               718           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_5                DSI31               719           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
      M_TTCAN_0           M_TTCAN_0_RX           752           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PD[15]
                                                               0000_0010                IO_PAD                        PG[14]
                                                               0000_0011                   -                          Reserved
                                                               0000_0100                IO_PAD                        PC[7]
                                                          0000_0101-1111_1111              -                          Reserved
      M_TTCAN_0           TTCAN_0_EVT            753           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[7]
                                                               0000_0010                IO_PAD                        PC[6]
                                                               0000_0011               flexray_0                     fr_evt_cys
                                                               0000_0100               flexray_0                    fr_evt_tim1
                                                               0000_0101               flexray_0                    fr_evt_tim2
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM0_6
                                                               0001_0001                  GTM                          TOM0_7
                                                               0001_0010                  GTM                         TOM0_13
                                                               0001_0011                  GTM                         TOM0_14
                                                               0001_0100                  GTM                         ATOM0_4
                                                               0001_0101                  GTM                         ATOM0_5
                                                               0001_0110                  GTM                         ATOM0_6
                                                               0001_0111                  GTM                         ATOM0_7
                                                               0001_1000                  GTM                          TOM1_6
                                                               0001_1001                  GTM                          TOM1_7
                                                               0001_1010                  GTM                         TOM1_13
                                                               0001_1011                  GTM                         TOM1_14
                                                               0001_1100                  GTM                         ATOM1_4
                                                               0001_1101                  GTM                         ATOM1_5
                                                               0001_1110                  GTM                         ATOM1_6
                                                               0001_1111                  GTM                         ATOM1_7
                                                          0010_0000-1111_1111              -                          Reserved
      M_TTCAN_0           TTCAN_0_SWT            754           0000_0000                   -                        disable-low
                                                               0000_0001               pit_rti_0                   pit_trigger[0]
                                                               0000_0010            acp_super_shell                  STM0_INT0
                                                               0000_0011                   -                          Reserved
                                                               0000_0100            acp_super_shell                  STM2_INT0
                                                          0000_0101-1111_1111              -                          Reserved
       M_CAN_1             M_CAN_1_RX            758           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PA[13]
                                                               0000_0010                IO_PAD                        PA[11]
                                                          0000_0011-1111_1111              -                          Reserved
       M_CAN_2             M_CAN_2_RX            759           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PA[13]
                                                               0000_0010                IO_PAD                        PA[11]
                                                               0000_0011                IO_PAD                        PC[8]
                                                               0000_0100                IO_PAD                        PA[1]
                                                               0000_0101                IO_PAD                        PH[9]
                                                          0000_0110-1111_1111              -                          Reserved
      FlexRay_0              RXD_A               772           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PD[15]
                                                               0000_0010                IO_PAD                        PA[11]
                                                               0000_0011                IO_PAD                        PH[9]
                                                               0000_0100                IO_PAD                        PC[13]
                                                          0000_0101-1111_1111              -                          Reserved
      FlexRay_0              RXD_B               773           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[8]
                                                               0000_0010                IO_PAD                        PA[11]
                                                               0000_0011                IO_PAD                        PH[10]
                                                               0000_0100                IO_PAD                        PC[12]
                                                          0000_0101-1111_1111              -                          Reserved
      FlexRay_0             OS_tick              774           0000_0000                   -                        disable-low
                                                               0000_0001               pit_rti_0                   pit_trigger[0]
                                                               0000_0010            acp_super_shell                  STM0_INT0
                                                               0000_0011                   -                          Reserved
                                                               0000_0100            acp_super_shell                  STM2_INT0
                                                          0000_0101-1111_1111              -                          Reserved
       SENT_0               SENT0_0              788           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[1]
                                                               0000_0010                IO_PAD                        PC[3]
                                                               0000_0011                IO_PAD                        PG[6]
                                                          0000_0100-1111_1111              -                          Reserved
       SENT_0               SENT1_0              789           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[0]
                                                               0000_0010                IO_PAD                        PC[4]
                                                               0000_0011                IO_PAD                        PG[5]
                                                          0000_0100-1111_1111              -                          Reserved
       SENT_0               SENT2_0              790           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PE[0]
                                                               0000_0010                IO_PAD                        PC[5]
                                                               0000_0011                IO_PAD                        PI[5]
                                                               0000_0100                IO_PAD                        PB[12]
                                                          0000_0101-1111_1111              -                          Reserved
       SENT_0               SENT3_0              791           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PE[1]
                                                               0000_0010                IO_PAD                        PC[6]
                                                               0000_0011                IO_PAD                        PI[4]
                                                               0000_0100                IO_PAD                        PB[13]
                                                          0000_0101-1111_1111              -                          Reserved
       SENT_1               SENT0_1              792           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PE[2]
                                                               0000_0010                IO_PAD                        PD[9]
                                                               0000_0011                IO_PAD                        PI[1]
                                                               0000_0100                IO_PAD                        PB[14]
                                                          0000_0101-1111_1111              -                          Reserved
       SENT_1               SENT1_1              793           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PD[12]
                                                               0000_0010                IO_PAD                        PF[0]
                                                               0000_0011                IO_PAD                        PI[0]
                                                               0000_0100                IO_PAD                        PB[15]
                                                          0000_0101-1111_1111              -                          Reserved
        I2C_0                 SDA                808           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[7]
                                                               0000_0010                IO_PAD                        PD[1]
                                                          0000_0011-1111_1111              -                          Reserved
        I2C_0                 SCL                809           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[6]
                                                               0000_0010                IO_PAD                        PD[2]
                                                          0000_0011-1111_1111              -                          Reserved
       PSI5_0             SDIN_PSI5_0            816           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[8]
                                                               0000_0010                IO_PAD                        PC[1]
                                                               0000_0011                IO_PAD                        PI[12]
                                                          0000_0100-1111_1111              -                          Reserved
       PSI5_0         GTM_CLOCK_PSI5_0_CH0       817           0000_0000                   -                        disable-low
                                                          0000_0001-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_6
                                                               0001_0001                  GTM                          TOM1_7
                                                               0001_0010                  GTM                         TOM1_13
                                                               0001_0011                  GTM                         TOM1_14
                                                               0001_0100                  GTM                         ATOM1_4
                                                               0001_0101                  GTM                         ATOM1_5
                                                               0001_0110                  GTM                         ATOM1_6
                                                               0001_0111                  GTM                         ATOM1_7
                                                          0001_1000-0001_1011              -                          Reserved
                                                               0001_1100                  GTM                         ATOM2_4
                                                               0001_1101                  GTM                         ATOM2_5
                                                               0001_1110                  GTM                         ATOM2_6
                                                               0001_1111                  GTM                         ATOM2_7
                                                          0010_0000-1111_1111              -                          Reserved
       PSI5_0             GTM_EVENT_0            818           0000_0000                   -                        disable-low
                                                          0000_0001-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_6
                                                               0001_0001                  GTM                          TOM1_7
                                                               0001_0010                  GTM                         TOM1_13
                                                               0001_0011                  GTM                         TOM1_14
                                                               0001_0100                  GTM                         ATOM1_4
                                                               0001_0101                  GTM                         ATOM1_5
                                                               0001_0110                  GTM                         ATOM1_6
                                                               0001_0111                  GTM                         ATOM1_7
                                                          0001_1000-0001_1011              -                          Reserved
                                                               0001_1100                  GTM                         ATOM2_4
                                                               0001_1101                  GTM                         ATOM2_5
                                                               0001_1110                  GTM                         ATOM2_6
                                                               0001_1111                  GTM                         ATOM2_7
                                                          0010_0000-1111_1111              -                          Reserved
       PSI5_0             GTM_RESET_0            819           0000_0000                   -                        disable-low
                                                          0000_0001-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_6
                                                               0001_0001                  GTM                          TOM1_7
                                                               0001_0010                  GTM                         TOM1_13
                                                               0001_0011                  GTM                         TOM1_14
                                                               0001_0100                  GTM                         ATOM1_4
                                                               0001_0101                  GTM                         ATOM1_5
                                                               0001_0110                  GTM                         ATOM1_6
                                                               0001_0111                  GTM                         ATOM1_7
                                                          0001_1000-0001_1011              -                          Reserved
                                                               0001_1100                  GTM                         ATOM2_4
                                                               0001_1101                  GTM                         ATOM2_5
                                                               0001_1110                  GTM                         ATOM2_6
                                                               0001_1111                  GTM                         ATOM2_7
                                                          0010_0000-1111_1111              -                          Reserved
       PSI5_1             SDIN_PSI5_1            820           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PC[6]
                                                               0000_0010                IO_PAD                        PE[0]
                                                               0000_0011                IO_PAD                        PI[10]
                                                               0000_0100                IO_PAD                        PF[0]
                                                          0000_0101-1111_1111              -                          Reserved
       PSI5_1         GTM_CLOCK_PSI5_1_CH0       821           0000_0000                   -                        disable-low
                                                          0000_0001-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_6
                                                               0001_0001                  GTM                          TOM1_7
                                                               0001_0010                  GTM                         TOM1_13
                                                               0001_0011                  GTM                         TOM1_14
                                                               0001_0100                  GTM                         ATOM1_4
                                                               0001_0101                  GTM                         ATOM1_5
                                                               0001_0110                  GTM                         ATOM1_6
                                                               0001_0111                  GTM                         ATOM1_7
                                                          0001_1000-0001_1011              -                          Reserved
                                                               0001_1100                  GTM                         ATOM2_4
                                                               0001_1101                  GTM                         ATOM2_5
                                                               0001_1110                  GTM                         ATOM2_6
                                                               0001_1111                  GTM                         ATOM2_7
                                                          0010_0000-1111_1111              -                          Reserved
       PSI5_1             GTM_EVENT_0            822           0000_0000                   -                        disable-low
                                                          0000_0001-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_6
                                                               0001_0001                  GTM                          TOM1_7
                                                               0001_0010                  GTM                         TOM1_13
                                                               0001_0011                  GTM                         TOM1_14
                                                               0001_0100                  GTM                         ATOM1_4
                                                               0001_0101                  GTM                         ATOM1_5
                                                               0001_0110                  GTM                         ATOM1_6
                                                               0001_0111                  GTM                         ATOM1_7
                                                          0001_1000-0001_1011              -                          Reserved
                                                               0001_1100                  GTM                         ATOM2_4
                                                               0001_1101                  GTM                         ATOM2_5
                                                               0001_1110                  GTM                         ATOM2_6
                                                               0001_1111                  GTM                         ATOM2_7
                                                          0010_0000-1111_1111              -                          Reserved
       PSI5_1             GTM_RESET_0            823           0000_0000                   -                        disable-low
                                                          0000_0001-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_6
                                                               0001_0001                  GTM                          TOM1_7
                                                               0001_0010                  GTM                         TOM1_13
                                                               0001_0011                  GTM                         TOM1_14
                                                               0001_0100                  GTM                         ATOM1_4
                                                               0001_0101                  GTM                         ATOM1_5
                                                               0001_0110                  GTM                         ATOM1_6
                                                               0001_0111                  GTM                         ATOM1_7
                                                          0001_1000-0001_1011              -                          Reserved
                                                               0001_1100                  GTM                         ATOM2_4
                                                               0001_1101                  GTM                         ATOM2_5
                                                               0001_1110                  GTM                         ATOM2_6
                                                               0001_1111                  GTM                         ATOM2_7
                                                          0010_0000-1111_1111              -                          Reserved
       DSPI_4                DSI32               936           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI33               937           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI34               938           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI35               939           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI36               940           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI37               941           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI38               942           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI39               943           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI40               944           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI41               945           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI42               946           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI43               947           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI44               948           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI45               949           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI46               950           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI47               951           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                               0010_0000                  GTM                         ATOM0_0
                                                               0010_0001                  GTM                         ATOM0_1
                                                               0010_0010                  GTM                         ATOM0_2
                                                               0010_0011                  GTM                         ATOM0_3
                                                               0010_0100                  GTM                         ATOM0_4
                                                               0010_0101                  GTM                         ATOM0_5
                                                               0010_0110                  GTM                         ATOM0_6
                                                               0010_0111                  GTM                         ATOM0_7
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                               0011_0000                  GTM                         ATOM2_0
                                                               0011_0001                  GTM                         ATOM2_1
                                                               0011_0010                  GTM                         ATOM2_2
                                                               0011_0011                  GTM                         ATOM2_3
                                                               0011_0100                  GTM                         ATOM2_4
                                                               0011_0101                  GTM                         ATOM2_5
                                                               0011_0110                  GTM                         ATOM2_6
                                                               0011_0111                  GTM                         ATOM2_7
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI48               952           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI49               953           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI50               954           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI51               955           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI52               956           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI53               957           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI54               958           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI55               959           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI56               960           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI57               961           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI58               962           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI59               963           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI60               964           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI61               965           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI62               966           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
       DSPI_4                DSI63               967           0000_0000                   -                        disable-low
                                                               0000_0001                   -                        disable-high
                                                               0000_0010                IO_PAD                        PC[2]
                                                               0000_0011                IO_PAD                        PD[8]
                                                               0000_0100                IO_PAD                        PF[3]
                                                               0000_0101                IO_PAD                        PJ[4]
                                                          0000_0110-0000_1111              -                          Reserved
                                                               0001_0000                  GTM                          TOM1_0
                                                               0001_0001                  GTM                          TOM1_1
                                                               0001_0010                  GTM                          TOM1_2
                                                               0001_0011                  GTM                          TOM1_3
                                                               0001_0100                  GTM                          TOM1_4
                                                               0001_0101                  GTM                          TOM1_5
                                                               0001_0110                  GTM                          TOM1_6
                                                               0001_0111                  GTM                          TOM1_7
                                                               0001_1000                  GTM                          TOM1_8
                                                               0001_1001                  GTM                          TOM1_9
                                                               0001_1010                  GTM                         TOM1_10
                                                               0001_1011                  GTM                         TOM1_11
                                                               0001_1100                  GTM                         TOM1_12
                                                               0001_1101                  GTM                         TOM1_13
                                                               0001_1110                  GTM                         TOM1_14
                                                               0001_1111                  GTM                         TOM1_15
                                                          0010_0000-0010_0111              -                          Reserved
                                                               0010_1000                  GTM                         ATOM1_0
                                                               0010_1001                  GTM                         ATOM1_1
                                                               0010_1010                  GTM                         ATOM1_2
                                                               0010_1011                  GTM                         ATOM1_3
                                                               0010_1100                  GTM                         ATOM1_4
                                                               0010_1101                  GTM                         ATOM1_5
                                                               0010_1110                  GTM                         ATOM1_6
                                                               0010_1111                  GTM                         ATOM1_7
                                                          0011_0000-0011_0111              -                          Reserved
                                                               0011_1000                  GTM                         ATOM3_0
                                                               0011_1001                  GTM                         ATOM3_1
                                                               0011_1010                  GTM                         ATOM3_2
                                                               0011_1011                  GTM                         ATOM3_3
                                                               0011_1100                  GTM                         ATOM3_4
                                                               0011_1101                  GTM                         ATOM3_5
                                                               0011_1110                  GTM                         ATOM3_6
                                                               0011_1111                  GTM                         ATOM3_7
                                                          0100_0000-1111_1111              -                          Reserved
        SIUL                 EIRQ0               968           0000_0000                   -                        disable-low
                                                               0000_0001                IO_PAD                        PA[0]
                                                               0000_0010                IO_PAD                        PH[1]
                                                               0000_0011                IO_PAD                        PF[5]
                                                               0000_0100                   -                          Reserved
                                                               0000_0101                IO_PAD                        PH[13]
                                                               0000_0110                IO_PAD                        PF[2]
                                                          0000_0111-0000_1000              -                          Reserved
                                                               0000_1001                IO_PAD                        PH[12]
                                                               0000_1010                IO_PAD                        PF[14]
                                                               0000_1011                IO_PAD                        PE[10]
                                                               0000_1100                IO_PAD                        PG[15]
                                                          0000_1101-1111_1111              -                          Reserved
EOT

  return $xIoTable_s;
}

# anonymous function, don't delete
{
  1;
}
