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
# IFX Device 4 GTM I/O matrix
#
# Author: CDG-SMT/ESA1 - Geß
####################################################################################################

package rba_Gtm_ActMachineType;

use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# InitOutputMux()
#
# Initialise output hash
#
# \retval  Infineon Device 4 BGA-416 output hash
####################################################################################################
sub GetOutputConnection ($$)
{
  my %xOutCon_h;
  my $locOrigin_s = $_[0];
  my $locConn_s   = $_[1];
  my $xCpuType_ph = $_[2];
#                   $_[3]  $path_scripts_s not used
  my $locReg_s    = "";
  my $locPos_s    = "";
  my $locOut_s    = "";
  my $numOut_s    = 0;
  my $locVal_s    = "";

  # convert from PORT_ab_cd to Pab_x with x = ab if a!=9 and x = b if a = 0
  $locConn_s =~ s/P(?:ORT_)?(\d+)_0?(\d+)/P$1_$2/;

  # do the initialisation
  %xOutCon_h = ( P00_0  => { Reg => 'TOUTSEL0', Pos => 18, Out => 'TOUT9',
                             Val => { TOM0_8 => 0, TOM1_0 => 1, ATOM0_0 => 2, ATOM1_0 => 3 }
                           },
                 P00_1  => { Reg => 'TOUTSEL0', Pos => 20, Out => 'TOUT10',
                             Val => { TOM0_9 => 0, TOM1_1 => 1, ATOM0_1 => 2, ATOM1_1 => 3 },
                           },
                 P00_2  => { Reg => 'TOUTSEL0', Pos => 22, Out => 'TOUT11',
                             Val => { TOM0_9 => 0, TOM1_1 => 1, ATOM0_1 => 2, ATOM1_1 => 3 }
                           },
                 P00_3  => { Reg => 'TOUTSEL0',
                             Pos => 24,
                             Val => { TOM0_10 => 0, TOM1_2 => 1, ATOM0_2 => 2, ATOM1_2 => 3 },
                             Out => 'TOUT12'
                           },
                 P00_4  => { Reg => 'TOUTSEL0',
                             Pos => 26,
                             Val => { TOM0_11 => 0, TOM1_3 => 1, ATOM0_3 => 2, ATOM1_3 => 3 },
                             Out => 'TOUT13'
                           },
                 P00_5  => { Reg => 'TOUTSEL0',
                             Pos => 28,
                             Val => { TOM0_12 => 0, TOM1_4 => 1, ATOM0_4 => 2, ATOM1_4 => 3 },
                             Out => 'TOUT14'
                           },
                 P00_6  => { Reg => 'TOUTSEL0',
                             Pos => 30,
                             Val => { TOM0_13 => 0, TOM1_5 => 1, ATOM0_5 => 2, ATOM1_5 => 3 },
                             Out => 'TOUT15'
                           },
                 P00_7  => { Reg => 'TOUTSEL1',
                             Pos => 0,
                             Val => { TOM0_14 => 0, TOM1_6 => 1, ATOM0_6 => 2, ATOM1_6 => 3 },
                             Out => 'TOUT16'
                           },
                 P00_8  => { Reg => 'TOUTSEL1',
                             Pos => 2,
                             Val => { TOM0_15 => 0, TOM1_7 => 1, ATOM0_7 => 2, ATOM1_7 => 3 },
                             Out => 'TOUT17'
                           },
                 P00_9  => { Reg => 'TOUTSEL1',
                             Pos => 4,
                             Val => { TOM0_0 => 0, TOM1_0 => 1, ATOM2_0 => 2, ATOM3_0 => 3 },
                             Out => 'TOUT18'
                           },
                 P00_10 => { Reg => 'TOUTSEL1',
                             Pos => 6,
                             Val => { TOM0_1 => 0, TOM1_1 => 1, ATOM2_1 => 2, ATOM3_1 => 3 },
                             Out => 'TOUT19'
                           },
                 P00_11 => { Reg => 'TOUTSEL1',
                             Pos => 8,
                             Val => { TOM0_2 => 0, TOM1_2 => 1, ATOM2_2 => 2, ATOM3_2 => 3 },
                             Out => 'TOUT20'
                           },
                 P00_12 => { Reg => 'TOUTSEL1',
                             Pos => 10,
                             Val => { TOM0_3 => 0, TOM1_3 => 1, ATOM2_3 => 2, ATOM3_3 => 3 },
                             Out => 'TOUT21'
                           },
                 P00_13 => { Val => { TOM3_12 => 0, TOM4_12 => 1, ATOM7_4 => 2, ATOM8_4 => 3 },
                             Out => 'TOUT167'
                           },
                 P00_14 => { Val => { TOM3_11 => 0, TOM4_11 => 1, ATOM7_3 => 2, ATOM8_3 => 3 },
                             Out => 'TOUT166'
                           },
                 P00_15 => { Val => { TOM3_13 => 0, TOM4_13 => 1, ATOM7_5 => 2, ATOM8_5 => 3 },
                             Out => 'TOUT168'
                           },
                 # Port 1
                 P01_0  => { Reg => 'TOUTSEL0', Pos => 18, Out => 'TOUT155',
                             Val => { TOM3_0 => 0, TOM4_0 => 1, ATOM5_0 => 2, ATOM6_0 => 3 }
                           },
                 P01_1  => { Reg => 'TOUTSEL0', Pos => 18, Out => 'TOUT159',
                             Val => { TOM3_5 => 0, TOM4_5 => 1, ATOM5_5 => 2, ATOM6_5 => 3 }
                           },
                 P01_2  => { Reg => 'TOUTSEL0', Pos => 18, Out => 'TOUT156',
                             Val => { TOM3_1 => 0, TOM4_1 => 1, ATOM5_1 => 2, ATOM6_1 => 3 }
                           },
                 P01_3  => { Reg => 'TOUTSEL6', Pos => 30, Out => 'TOUT111',
                             Val => { TOM3_1 => 0,  ATOM3_1 => 2 },
                           },
                 P01_4  => { Reg => 'TOUTSEL7', Pos => 0, Out => 'TOUT112',
                             Val => { ATOM3_2 => 0, TOM3_2 => 1 }
                           },
                 P01_5  => { Reg => 'TOUTSEL7', Pos => 2, Out => 'TOUT113',
                             Val => { ATOM3_3 => 0, TOM3_3 => 1 },
                           },
                 P01_6  => { Reg => 'TOUTSEL7', Pos => 4, Out => 'TOUT114',
                             Val => { ATOM3_4 => 0, TOM3_4 => 1 },
                           },
                 P01_7  => { Reg => 'TOUTSEL7', Pos => 6, Out => 'TOUT115',
                             Val => { ATOM3_5 => 0, TOM3_5 => 1 },
                           },
                 P01_8  => { Out => 'TOUT162',
                             Val => { TOM3_8 => 0, TOM4_8 => 1, ATOM7_0 => 2, ATOM8_0 => 3 }
                           },
                 P01_9  => { Out => 'TOUT160',
                             Val => { TOM3_6 => 0, TOM4_6 => 1, ATOM5_6 => 2, ATOM6_6 => 3 }
                           },
                 P01_10 => { Out => 'TOUT163',
                             Val => { TOM3_9 => 0, TOM4_9 => 1, ATOM7_1 => 2, ATOM8_1 => 3 }
                           },
                 P01_11 => { Out => 'TOUT165',
                             Val => { TOM3_3 => 0, TOM4_3 => 1, ATOM5_3 => 2, ATOM6_3 => 3 }
                           },
                 P01_12 => { Out => 'TOUT158',
                             Val => { TOM3_4 => 0, TOM4_4 => 1, ATOM5_4 => 2, ATOM6_4 => 3 }
                           },
                 P01_13 => { Out => 'TOUT161',
                             Val => { TOM3_7 => 0, TOM4_7 => 1, ATOM5_7 => 2, ATOM6_7 => 3 }
                           },
                 P01_14 => { Out => 'TOUT164',
                             Val => { TOM3_10 => 0, TOM4_10 => 1, ATOM7_2 => 2, ATOM8_2 => 3 }
                           },
                 P01_15 => { Out => 'TOUT157',
                             Val => { TOM3_2 => 0, TOM4_2 => 1, ATOM5_2 => 2, ATOM6_2 => 3 }
                           },
                 # Port 2
                 P02_0  => { Reg => 'TOUTSEL0',
                             Pos => 0,
                             Val => { TOM0_8 => 0, TOM1_8 => 1, ATOM0_0 => 2, ATOM1_0 => 3 },
                             Out => 'TOUT0'
                           },
                 P02_1  => { Reg => 'TOUTSEL0',
                             Pos => 2,
                             Val => { TOM0_9 => 0, TOM1_9 => 1, ATOM0_1 => 2, ATOM1_1 => 3 },
                             Out => 'TOUT1'
                           },
                 P02_2  => { Reg => 'TOUTSEL0',
                             Pos => 4,
                             Val => { TOM0_10 => 0, TOM1_10 => 1, ATOM0_2 => 2, ATOM1_2 => 3 },
                             Out => 'TOUT2'
                           },
                 P02_3  => { Reg => 'TOUTSEL0',
                             Pos => 6,
                             Val => { TOM0_11 => 0, TOM1_11 => 1, ATOM0_3 => 2, ATOM1_3 => 3 },
                             Out => 'TOUT3'
                           },
                 P02_4  => { Reg => 'TOUTSEL0',
                             Pos => 8,
                             Val => { TOM0_12 => 0, TOM1_12 => 1, ATOM0_4 => 2, ATOM1_4 => 3 },
                             Out => 'TOUT4'
                           },
                 P02_5  => { Reg => 'TOUTSEL0',
                             Pos => 10,
                             Val => { TOM0_13 => 0, TOM1_13 => 1, ATOM0_5 => 2, ATOM1_5 => 3 },
                             Out => 'TOUT5'
                           },
                 P02_6  => { Reg => 'TOUTSEL0',
                             Pos => 12,
                             Val => { TOM0_14 => 0, TOM1_14 => 1, ATOM0_6 => 2, ATOM1_6 => 3 },
                             Out => 'TOUT6'
                           },
                 P02_7  => { Reg => 'TOUTSEL0',
                             Pos => 14,
                             Val => { TOM0_15 => 0, TOM1_15 => 1, ATOM0_7 => 2, ATOM1_7 => 3 },
                             Out => 'TOUT7'
                           },
                 P02_8  => { Reg => 'TOUTSEL0',
                             Pos => 16,
                             Val => { TOM0_8 => 0, TOM1_0 => 1, ATOM0_0 => 2, ATOM1_0 => 3 },
                             Out => 'TOUT8'
                           },
                 P02_9  => { Reg => 'TOUTSEL7',
                             Pos => 8,
                             Val => { ATOM4_5 => 0, TOM4_5 => 1 },
                             Out => 'TOUT116'
                           },
                 P02_10 => { Reg => 'TOUTSEL7',
                             Pos => 10,
                             Val => { ATOM4_6 => 0, TOM4_6 => 1 },
                             Out => 'TOUT117'
                           },
                 P02_11 => { Reg => 'TOUTSEL7',
                             Pos => 12,
                             Val => { ATOM4_7 => 0, TOM4_7 => 1 },
                             Out => 'TOUT118'
                           },
                 P02_12  => { Val => { TOM3_14 => 0, TOM4_14 => 1, ATOM7_6 => 2, ATOM8_6 => 3 },
                              Out => 'TOUT151'
                           },
                 P02_13  => { Val => { TOM3_14 => 0, TOM4_14 => 1, ATOM7_6 => 2, ATOM8_6 => 3 },
                              Out => 'TOUT153'
                           },
                 P02_14  => { Val => { TOM3_15 => 0, TOM4_15 => 1, ATOM7_7 => 2, ATOM8_7 => 3 },
                              Out => 'TOUT154'
                           },
                 P02_15  => { Val => { TOM3_15 => 0, TOM4_15 => 1, ATOM7_7 => 2, ATOM8_7 => 3 },
                              Out => 'TOUT152'
                           },
                 # Port 10
                 P10_0  => { Reg => 'TOUTSEL6', Pos => 12, Out => 'TOUT102',
                             Val => { TOM0_4 => 0, TOM2_12 => 1, ATOM1_4 => 2, ATOM4_4 => 3 }
                           },
                 P10_1  => { Reg => 'TOUTSEL6', Pos => 14, Out => 'TOUT103',
                             Val => { TOM0_1 => 0, TOM2_9 => 1, ATOM1_1 => 2, ATOM4_1 => 3 }
                           },
                 P10_2  => { Reg => 'TOUTSEL6', Pos => 16, Out => 'TOUT104',
                             Val => { TOM0_2 => 0, TOM2_10 => 1, ATOM1_2 => 2, ATOM4_2 => 3 }
                           },
                 P10_3  => { Reg => 'TOUTSEL6', Pos => 18, Out => 'TOUT105',
                             Val => { TOM0_3 => 0, TOM2_11 => 1, ATOM1_3 => 2, ATOM4_3 => 3 }
                           },
                 P10_4  => { Reg => 'TOUTSEL6', Pos => 20, Out => 'TOUT106',
                             Val => { TOM0_6 => 0, TOM2_6 => 1, ATOM0_6 => 2, ATOM4_6 => 3 }
                           },
                 P10_5  => { Reg => 'TOUTSEL6', Pos => 22, Out => 'TOUT107',
                             Val => { TOM0_2 => 0, TOM2_10 => 1, ATOM1_2 => 2, ATOM4_2 => 3 }
                           },
                 P10_6  => { Reg => 'TOUTSEL6', Pos => 24, Out => 'TOUT108',
                             Val => { TOM0_3 => 0, TOM2_11 => 1, ATOM1_3 => 2, ATOM4_3 => 3 }
                           },
                 P10_7  => { Reg => 'TOUTSEL6', Pos => 26, Out => 'TOUT109',
                             Val => { TOM0_0 => 0, TOM2_8 => 1, ATOM1_0 => 2, ATOM4_0 => 3 }
                           },
                 P10_8  => { Reg => 'TOUTSEL6', Pos => 28, Out => 'TOUT110',
                             Val => { TOM0_5 => 0, TOM2_13 => 1, ATOM1_5 => 2, ATOM4_5 => 3 }
                           },
                 P10_9   => { Out => 'TOUT265',
                              Val => { TOM1_9 => 0, TOM3_9 => 1, ATOM5_1 => 2, ATOM7_1 => 3 }
                            },
                 P10_10  => { Out => 'TOUT266',
                             Val => { TOM1_10 => 0, TOM3_10 => 1, ATOM5_2 => 2, ATOM7_2 => 3 }
                           },
                 P10_11  => { Out => 'TOUT269',
                             Val => { TOM1_13 => 0, TOM3_13 => 1, ATOM5_5 => 2, ATOM7_5 => 3 }
                           },
#                P10_12: no connection possible
                 P10_13  => { Out => 'TOUT268',
                             Val => { TOM1_12 => 0, TOM3_12 => 1, ATOM5_4 => 2, ATOM7_4 => 3 }
                           },
                 P10_14  => { Out => 'TOUT267',
                             Val => { TOM1_11 => 0, TOM3_11 => 1, ATOM5_3 => 2, ATOM7_3 => 3 }
                           },
                 P10_15  => { Out => 'TOUT270',
                             Val => { TOM1_14 => 0, TOM3_14 => 1, ATOM5_6 => 2, ATOM7_6 => 3 }
                           },
                 # Port 11
                 P11_0  => { Reg => 'TOUTSEL7', Pos => 16, Out => 'TOUT119',
                             Val => { TOM2_0 => 0, ATOM5_0 => 2 }
                           },
                 P11_1  => { Reg => 'TOUTSEL7', Pos => 18, Out => 'TOUT120',
                             Val => { TOM2_1 => 0, ATOM5_1 => 2 }
                           },
                 P11_2  => { Reg => 'TOUTSEL5', Pos => 30, Out => 'TOUT95',
                             Val => { TOM0_8 => 0,  TOM2_1 => 1, ATOM2_1 => 2, ATOM3_1 => 3}
                           },
                 P11_3  => { Reg => 'TOUTSEL6', Pos => 0,  Out => 'TOUT96',
                             Val => { TOM0_10 => 0, TOM2_2 => 1, ATOM2_2 => 2, ATOM3_2 => 3}
                           },
                 P11_4  => { Reg => 'TOUTSEL7', Pos => 20,  Out => 'TOUT121',
                             Val => { TOM2_2 => 0, ATOM5_2 => 2 }
                           },
                 P11_5  => { Reg => 'TOUTSEL7', Pos => 22,  Out => 'TOUT122',
                             Val => { TOM2_3 => 0, ATOM5_3 => 2 }
                           },
                 P11_6  => { Reg => 'TOUTSEL6', Pos => 2, Out => 'TOUT97',
                             Val => { TOM0_11 => 0,  TOM2_3 => 1, ATOM2_3 => 2, ATOM3_3 => 3}
                           },
                 P11_7  => { Reg => 'TOUTSEL7', Pos => 22,  Out => 'TOUT123',
                             Val => { TOM2_4 => 0, ATOM5_4 => 2 }
                           },
                 P11_8  => { Reg => 'TOUTSEL7', Pos => 24,  Out => 'TOUT124',
                             Val => { TOM2_5 => 0, ATOM5_5 => 2 }
                           },
                 P11_9  => { Reg => 'TOUTSEL6', Pos => 4, Out => 'TOUT98',
                             Val => { TOM0_12 => 0,  TOM2_4 => 1, ATOM2_4 => 2, ATOM3_4 => 3}
                           },
                 P11_10 => { Reg => 'TOUTSEL6', Pos => 6, Out => 'TOUT99',
                             Val => { TOM0_13 => 0,  TOM2_5 => 1, ATOM2_5 => 2, ATOM3_5 => 3}
                           },
                 P11_11 => { Reg => 'TOUTSEL6', Pos => 8, Out => 'TOUT100',
                             Val => { TOM0_14 => 0,  TOM2_6 => 1, ATOM2_6 => 2, ATOM3_6 => 3}
                           },
                 P11_12 => { Reg => 'TOUTSEL6', Pos => 10, Out => 'TOUT101',
                             Val => { TOM0_15 => 0,  TOM2_7 => 1, ATOM2_7 => 2, ATOM3_7 => 3}
                           },
                 P11_13 => { Reg => 'TOUTSEL7', Pos => 26,  Out => 'TOUT125',
                             Val => { TOM2_6 => 0, ATOM5_6 => 2 }
                           },
                 P11_14 => { Reg => 'TOUTSEL7', Pos => 28,  Out => 'TOUT126',
                             Val => { TOM2_7 => 0, ATOM5_7 => 2 }
                           },
                 P11_15 => { Reg => 'TOUTSEL7', Pos => 30,  Out => 'TOUT127',
                             Val => { TOM2_8 => 0, ATOM6_0 => 2 }
                           },
                 # Port 12
                 P12_0  => { Reg => 'TOUTSEL8', Pos => 0,  Out => 'TOUT128',
                             Val => { TOM1_8 => 0, ATOM6_1 => 2 }
                           },
                 P12_1  => { Reg => 'TOUTSEL8', Pos => 2,  Out => 'TOUT129',
                             Val => { TOM1_9 => 0, ATOM6_2 => 2 }
                           },
                 # Port 13
                 P13_0  => { Reg => 'TOUTSEL5', Pos => 22, Out => 'TOUT91',
                             Val => { TOM0_5 => 0,  TOM2_5 => 1, ATOM2_5 => 2, ATOM3_5 => 3}
                           },
                 P13_1  => { Reg => 'TOUTSEL5', Pos => 24, Out => 'TOUT92',
                             Val => { TOM0_6 => 0,  TOM2_6 => 1, ATOM2_6 => 2, ATOM3_6 => 3}
                           },
                 P13_2  => { Reg => 'TOUTSEL5', Pos => 26, Out => 'TOUT93',
                             Val => { TOM0_7 => 0,  TOM2_7 => 1, ATOM2_7 => 2, ATOM3_7 => 3}
                           },
                 P13_3  => { Reg => 'TOUTSEL5', Pos => 28, Out => 'TOUT94',
                             Val => { TOM0_8 => 0,  TOM2_0 => 1, ATOM2_0 => 2, ATOM3_0 => 3}
                           },
                 P13_4  => { Out => 'TOUT253',
                             Val => { TOM2_3 => 0,  TOM4_3 => 1, ATOM6_3 => 2, ATOM8_3 => 3}
                           },
                 P13_5  => { Out => 'TOUT254',
                             Val => { TOM2_4 => 0,  TOM4_4 => 1, ATOM6_4 => 2, ATOM8_4 => 3}
                           },
                 P13_6  => { Out => 'TOUT255',
                             Val => { TOM2_5 => 0,  TOM4_5 => 1, ATOM6_5 => 2, ATOM8_5 => 3}
                           },
                 P13_7  => { Out => 'TOUT256',
                             Val => { TOM2_6 => 0,  TOM4_6 => 1, ATOM6_6 => 2, ATOM8_6 => 3}
                           },
#                P13_8: no connection possible
                 P13_9  => { Out => 'TOUT248',
                             Val => { TOM1_7 => 0,  TOM3_7 => 1, ATOM5_7 => 2, ATOM7_7 => 3}
                           },
                 P13_10 => { Out => 'TOUT251',
                             Val => { TOM2_1 => 0,  TOM4_1 => 1, ATOM6_1 => 2, ATOM8_1 => 3}
                           },
                 P13_11 => { Out => 'TOUT250',
                             Val => { TOM2_0 => 0,  TOM4_0 => 1, ATOM6_0 => 2, ATOM8_0 => 3}
                           },
                 P13_12 => { Out => 'TOUT249',
                             Val => { TOM1_8 => 0,  TOM3_8 => 1, ATOM5_0 => 2, ATOM7_0 => 3}
                           },
                 P13_13 => { Out => 'TOUT262',
                             Val => { TOM2_12 => 0, TOM4_12 => 1, ATOM6_5 => 2, ATOM8_5 => 3}
                           },
                 P13_14 => { Out => 'TOUT252',
                             Val => { TOM2_2 => 0,  TOM4_2 => 1, ATOM6_2 => 2, ATOM8_2 => 3}
                           },
                 P13_15 => { Out => 'TOUT264',
                             Val => { TOM2_14 => 0, TOM4_14 => 1, ATOM6_7 => 2, ATOM8_7 => 3}
                           },
                 # Port 14
                 P14_0  => { Reg => 'TOUTSEL5', Pos => 0, Out => 'TOUT80',
                             Val => { TOM0_3 => 0,  TOM1_3 => 1, ATOM1_2 => 2, ATOM4_2 => 3}
                           },
                 P14_1  => { Reg => 'TOUTSEL5', Pos => 2, Out => 'TOUT81',
                             Val => { TOM0_4 => 0,  TOM1_4 => 1, ATOM0_4 => 2, ATOM4_4 => 3}
                           },
                 P14_2  => { Reg => 'TOUTSEL5', Pos => 4, Out => 'TOUT82',
                             Val => { TOM0_5 => 0,  TOM1_5 => 1, ATOM0_3 => 2, ATOM4_3 => 3}
                           },
                 P14_3  => { Reg => 'TOUTSEL5', Pos => 6, Out => 'TOUT83',
                             Val => { TOM0_6 => 0,  TOM1_6 => 1, ATOM0_2 => 2, ATOM4_2 => 3}
                           },
                 P14_4  => { Reg => 'TOUTSEL5', Pos => 8, Out => 'TOUT84',
                             Val => { TOM0_7 => 0,  TOM1_7 => 1, ATOM0_1 => 2, ATOM4_1 => 3}
                           },
                 P14_5  => { Reg => 'TOUTSEL5', Pos => 10, Out => 'TOUT85',
                             Val => { TOM0_0 => 0,  TOM1_0 => 1, ATOM0_0 => 2, ATOM4_0 => 3}
                           },
                 P14_6  => { Reg => 'TOUTSEL5', Pos => 12, Out => 'TOUT86',
                             Val => { TOM0_1 => 0,  TOM1_1 => 1, ATOM1_1 => 2, ATOM4_1 => 3}
                           },
                 P14_7  => { Reg => 'TOUTSEL5', Pos => 14, Out => 'TOUT87',
                             Val => { TOM0_0 => 0,  TOM2_0 => 1, ATOM1_0 => 2, ATOM4_0 => 3}
                           },
                 P14_8  => { Reg => 'TOUTSEL5', Pos => 16, Out => 'TOUT88',
                             Val => { TOM0_2 => 0,  TOM2_2 => 1, ATOM2_2 => 2, ATOM3_2 => 3}
                           },
                 P14_9  => { Reg => 'TOUTSEL5', Pos => 18, Out => 'TOUT89',
                             Val => { TOM0_3 => 0,  TOM2_3 => 1, ATOM2_3 => 2, ATOM3_3 => 3}
                           },
                 P14_10 => { Reg => 'TOUTSEL5', Pos => 20, Out => 'TOUT90',
                             Val => { TOM0_4 => 0,  TOM2_4 => 1, ATOM2_4 => 2, ATOM3_4 => 3}
                           },
                 P14_11 => { Out => 'TOUT258',
                             Val => { TOM2_8 => 0,  TOM4_8 => 1, ATOM6_1 => 2, ATOM8_1 => 3}
                           },
                 P14_12 => { Out => 'TOUT261',
                             Val => { TOM2_11 => 0, TOM4_11 => 1, ATOM6_4 => 2, ATOM8_4 => 3}
                           },
                 P14_13 => { Out => 'TOUT260',
                             Val => { TOM2_10 => 0, TOM4_10 => 1, ATOM6_3 => 2, ATOM8_3 => 3}
                           },
                 P14_14 => { Out => 'TOUT259',
                             Val => { TOM2_9 => 0,  TOM4_9 => 1,  ATOM6_2 => 2, ATOM8_2 => 3}
                           },
                 P14_15 => { Out => 'TOUT263',
                             Val => { TOM2_13 => 0, TOM4_13 => 1, ATOM6_6 => 2, ATOM8_6 => 3}
                           },
                 # Port 15
                 P15_0  => { Out => 'TOUT71',
                             Val => { TOM1_3 => 0,  TOM2_11 => 1, ATOM1_3 => 2, ATOM4_3 => 3}
                           },
                 P15_1  => { Reg => 'TOUTSEL4', Pos => 16, Out => 'TOUT72',
                             Val => { TOM1_4 => 0,  TOM2_12 => 1, ATOM1_4 => 2, ATOM4_4 => 3}
                           },
                 P15_2  => { Reg => 'TOUTSEL4', Pos => 18, Out => 'TOUT73',
                             Val => { TOM1_5 => 0,  TOM2_13 => 1, ATOM1_5 => 2, ATOM4_5 => 3}
                           },
                 P15_3  => { Reg => 'TOUTSEL4', Pos => 20, Out => 'TOUT74',
                             Val => { TOM1_6 => 0,  TOM2_14 => 1, ATOM1_6 => 2, ATOM4_6 => 3}
                           },
                 P15_4  => { Reg => 'TOUTSEL4', Pos => 22, Out => 'TOUT75',
                             Val => { TOM1_7 => 0,  TOM2_15 => 1, ATOM1_7 => 2, ATOM4_7 => 3}
                           },
                 P15_5  => { Reg => 'TOUTSEL4', Pos => 24, Out => 'TOUT76',
                             Val => { TOM0_0 => 0,  TOM1_0 => 1, ATOM1_0 => 2, ATOM4_0 => 3}
                           },
                 P15_6  => { Reg => 'TOUTSEL4', Pos => 26, Out => 'TOUT77',
                             Val => { TOM0_0 => 0,  TOM1_0 => 1, ATOM1_0 => 2, ATOM4_0 => 3}
                           },
                 P15_7  => { Reg => 'TOUTSEL4', Pos => 28, Out => 'TOUT78',
                             Val => { TOM0_1 => 0,  TOM1_1 => 1, ATOM1_1 => 2, ATOM4_1 => 3}
                           },
                 P15_8  => { Reg => 'TOUTSEL4', Pos => 30, Out => 'TOUT79',
                             Val => { TOM0_2 => 0,  TOM1_2 => 1, ATOM1_1 => 2, ATOM4_1 => 3}
                           },
                 # Port 20
                 P20_0  => { Reg => 'TOUTSEL3', Pos => 22, Out => 'TOUT59',
                             Val => { TOM0_6 => 0,  TOM2_6 => 1, ATOM0_6 => 2, ATOM4_6 => 3}
                           },
                 P20_1  => { Out => 'TOUT60',
                             Val => { TOM1_11 => 0,  TOM2_3 => 1, ATOM0_3 => 2, ATOM1_3 => 3}
                           },
#                P20_2: no connection possible
                 P20_3  => { Out => 'TOUT61',
                             Val => { TOM1_12 => 0,  TOM2_4 => 1, ATOM0_4 => 2, ATOM1_4 => 3}
                           },
#                P20_4: no connection possible
#                P20_5: no connection possible
                 P20_6  => { Out => 'TOUT62',
                             Val => { TOM1_10 => 0, TOM2_10 => 1, ATOM2_6 => 2, ATOM3_6 => 3}
                           },
                 P20_7  => { Out => 'TOUT63',
                             Val => { TOM1_11 => 0, TOM2_11 => 1, ATOM2_7 => 2, ATOM3_7 => 3}
                           },
                 P20_8  => { Out => 'TOUT64',
                             Val => { TOM1_7 => 0,  TOM2_7 => 1,  ATOM0_7 => 2, ATOM4_7 => 3}
                           },
                 P20_9  => { Out => 'TOUT65',
                             Val => { TOM1_13 => 0, TOM2_13 => 1, ATOM1_5 => 2, ATOM4_5 => 3}
                           },
                 P20_10 => { Out => 'TOUT66',
                             Val => { TOM1_14 => 0, TOM2_14 => 1, ATOM1_6 => 2, ATOM4_6 => 3}
                           },
                 P20_11 => { Out => 'TOUT67',
                             Val => { TOM1_15 => 0, TOM2_15 => 1, ATOM1_7 => 2, ATOM4_7 => 3}
                           },
                 P20_12 => { Out => 'TOUT68',
                             Val => { TOM1_0 => 0,  TOM2_8 => 1,  ATOM1_0 => 2, ATOM4_0 => 3}
                           },
                 P20_13 => { Out => 'TOUT69',
                             Val => { TOM1_1 => 0,  TOM2_9 => 1,  ATOM1_1 => 2, ATOM4_1 => 3}
                           },
                 P20_14 => { Out => 'TOUT70',
                             Val => { TOM1_2 => 0,  TOM2_10 => 1, ATOM1_2 => 2, ATOM4_2 => 3}
                           },
                 # Port 21
                 P21_0  => { Reg => 'TOUTSEL3', Pos =>  6, Out => 'TOUT51',
                             Val => { TOM0_8 => 0,  TOM2_8 => 1, ATOM2_4 => 2, ATOM3_4 => 3}
                           },
                 P21_1  => { Reg => 'TOUTSEL3', Pos =>  8, Out => 'TOUT52',
                             Val => { TOM0_9 => 0,  TOM2_9 => 1, ATOM2_5 => 2, ATOM3_5 => 3}
                           },
                 P21_2  => { Reg => 'TOUTSEL3', Pos => 10, Out => 'TOUT53',
                             Val => { TOM0_0 => 0,  TOM2_0 => 1, ATOM0_0 => 2, ATOM4_0 => 3}
                           },
                 P21_3  => { Reg => 'TOUTSEL3', Pos => 12, Out => 'TOUT54',
                             Val => { TOM0_1 => 0,  TOM2_1 => 1, ATOM0_1 => 2, ATOM4_1 => 3}
                           },
                 P21_4  => { Reg => 'TOUTSEL3', Pos => 14, Out => 'TOUT55',
                             Val => { TOM0_2 => 0,  TOM2_2 => 1, ATOM0_2 => 2, ATOM4_2 => 3}
                           },
                 P21_5  => { Reg => 'TOUTSEL3', Pos => 16, Out => 'TOUT56',
                             Val => { TOM0_3 => 0,  TOM2_3 => 1, ATOM0_3 => 2, ATOM4_3 => 3}
                           },
                 P21_6  => { Reg => 'TOUTSEL3', Pos => 18, Out => 'TOUT57',
                             Val => { TOM0_4 => 0,  TOM2_4 => 1, ATOM0_4 => 2, ATOM4_4 => 3}
                           },
                 P21_7  => { Reg => 'TOUTSEL3', Pos => 20, Out => 'TOUT58',
                             Val => { TOM0_5 => 0,  TOM2_5 => 1, ATOM0_5 => 2, ATOM4_5 => 3}
                           },
                 # Port 22
                 P22_0  => { Reg => 'TOUTSEL2', Pos => 30, Out => 'TOUT47',
                             Val => { TOM0_9 => 0,  TOM2_1 => 1, ATOM0_1 => 2, ATOM4_1 => 3}
                           },
                 P22_1  => { Reg => 'TOUTSEL3', Pos =>  0, Out => 'TOUT48',
                             Val => { TOM0_8 => 0,  TOM2_0 => 1, ATOM0_0 => 2, ATOM4_0 => 3}
                           },
                 P22_2  => { Reg => 'TOUTSEL3', Pos =>  2, Out => 'TOUT49',
                             Val => { TOM0_11 => 0, TOM2_3 => 1, ATOM0_3 => 2, ATOM4_3 => 3}
                           },
                 P22_3  => { Reg => 'TOUTSEL3', Pos =>  4, Out => 'TOUT50',
                             Val => { TOM0_12 => 0, TOM2_4 => 1, ATOM0_4 => 2, ATOM4_4 => 3}
                           },
                 P22_4  => { Out => 'TOUT130',
                             Val => { TOM2_7 => 0 }
                           },
                 P22_5  => { Out => 'TOUT131',
                             Val => { TOM2_8 => 0 }
                           },
                 P22_6  => { Out => 'TOUT132',
                             Val => { TOM2_9 => 0 }
                           },
                 P22_7  => { Out => 'TOUT133',
                             Val => { TOM2_10 => 0 }
                           },
                 P22_8  => { Out => 'TOUT134',
                             Val => { TOM2_11 => 0 }
                           },
                 P22_9  => { Out => 'TOUT135',
                             Val => { TOM2_12 => 0 }
                           },
                 P22_10 => { Out => 'TOUT136',
                             Val => { TOM2_13 => 0 }
                           },
                 P22_11 => { Out => 'TOUT137',
                             Val => { TOM2_14 => 0 }
                           },
                 # Port 23
                 P23_0  => { Reg => 'TOUTSEL2', Pos => 18, Out => 'TOUT41',
                             Val => { TOM0_10 => 0, TOM1_5 => 1, ATOM0_5 => 2, ATOM1_5 => 3}
                           },
                 P23_1  => { Reg => 'TOUTSEL2', Pos => 20, Out => 'TOUT42',
                             Val => { TOM0_6 => 0, TOM0_15 => 1, ATOM0_6 => 2, ATOM1_6 => 3}
                           },
                 P23_2  => { Reg => 'TOUTSEL2', Pos => 22, Out => 'TOUT43',
                             Val => { TOM0_11 => 0, TOM1_6 => 1, ATOM2_1 => 2, ATOM3_1 => 3}
                           },
                 P23_3  => { Reg => 'TOUTSEL2', Pos => 24, Out => 'TOUT44',
                             Val => { TOM0_12 => 0, TOM1_7 => 1, ATOM2_2 => 2, ATOM3_2 => 3}
                           },
                 P23_4  => { Reg => 'TOUTSEL2', Pos => 26, Out => 'TOUT45',
                             Val => { TOM0_7 => 0, TOM1_7 => 1, ATOM0_7 => 2, ATOM1_7 => 3}
                           },
                 P23_5  => { Reg => 'TOUTSEL2', Pos => 28, Out => 'TOUT46',
                             Val => { TOM0_10 => 0, TOM2_2 => 1, ATOM0_2 => 2, ATOM4_2 => 3}
                           },
                 P23_6  => { Reg => 'TOUTSEL8', Pos => 20, Out => 'TOUT138',
                             Val => { ATOM2_5 => 0, TOM3_13 => 1 }
                           },
                 P23_7  => { Out => 'TOUT139',
                             Val => { ATOM2_6 => 0, TOM3_14 => 1 }
                           },
                 # Port 24
                 P24_0  => { Out => 'TOUT222',
                             Val => { TOM4_0 => 0, ATOM7_0 => 2 }
                           },
                 P24_1  => { Out => 'TOUT223',
                             Val => { TOM4_1 => 0, ATOM7_1 => 2 }
                           },
                 P24_2  => { Out => 'TOUT224',
                             Val => { TOM4_2 => 0, ATOM7_2 => 2 }
                           },
                 P24_3  => { Out => 'TOUT225',
                             Val => { TOM4_3 => 0, ATOM7_3 => 2 }
                           },
                 P24_4  => { Out => 'TOUT226',
                             Val => { TOM4_4 => 0, ATOM7_4 => 2 }
                           },
                 P24_5  => { Out => 'TOUT227',
                             Val => { TOM4_5 => 0, ATOM7_5 => 2 }
                           },
                 P24_6  => { Out => 'TOUT228',
                             Val => { TOM4_6 => 0, ATOM7_6 => 2 }
                           },
                 P24_7  => { Out => 'TOUT229',
                             Val => { TOM4_7 => 0, ATOM7_7 => 2 }
                           },
                 P24_8  => { Out => 'TOUT230',
                             Val => { TOM4_8 => 0, ATOM8_0 => 2 }
                           },
                 P24_9  => { Out => 'TOUT231',
                             Val => { TOM4_9 => 0, ATOM8_1 => 2 }
                           },
                 P24_10 => { Out => 'TOUT232',
                             Val => { TOM4_10 => 0, ATOM8_2 => 2 }
                           },
                 P24_11 => { Out => 'TOUT233',
                             Val => { TOM4_11 => 0, ATOM8_3 => 2 }
                           },
                 P24_12 => { Out => 'TOUT234',
                             Val => { TOM4_12 => 0, ATOM8_4 => 2 }
                           },
                 P24_13 => { Out => 'TOUT235',
                             Val => { TOM4_13 => 0, ATOM8_5 => 2 }
                           },
                 P24_14 => { Out => 'TOUT236',
                             Val => { TOM4_14 => 0, ATOM8_6 => 2 }
                           },
                 P24_15 => { Out => 'TOUT237',
                             Val => { TOM4_15 => 0, ATOM8_7 => 2 }
                           },
                 # Port 25
                 P25_0  => { Out => 'TOUT206',
                             Val => { TOM3_0 => 0, ATOM5_0 => 2 }
                           },
                 P25_1  => { Out => 'TOUT207',
                             Val => { TOM3_1 => 0, ATOM5_1 => 2 }
                           },
                 P25_2  => { Out => 'TOUT208',
                             Val => { TOM3_2 => 0, ATOM5_2 => 2 }
                           },
                 P25_3  => { Out => 'TOUT209',
                             Val => { TOM3_3 => 0, ATOM5_3 => 2 }
                           },
                 P25_4  => { Out => 'TOUT210',
                             Val => { TOM3_4 => 0, ATOM5_4 => 2 }
                           },
                 P25_5  => { Out => 'TOUT211',
                             Val => { TOM3_5 => 0, ATOM5_5 => 2 }
                           },
                 P25_6  => { Out => 'TOUT212',
                             Val => { TOM3_6 => 0, ATOM5_6 => 2 }
                           },
                 P25_7  => { Out => 'TOUT213',
                             Val => { TOM3_7 => 0, ATOM5_7 => 2 }
                           },
                 P25_8  => { Out => 'TOUT214',
                             Val => { TOM3_8 => 0, ATOM6_0 => 2 }
                           },
                 P25_9  => { Out => 'TOUT215',
                             Val => { TOM3_9 => 0, ATOM6_1 => 2 }
                           },
                 P25_10 => { Out => 'TOUT216',
                             Val => { TOM3_10 => 0, ATOM6_2 => 2 }
                           },
                 P25_11 => { Out => 'TOUT217',
                             Val => { TOM3_11 => 0, ATOM6_3 => 2 }
                           },
                 P25_12 => { Out => 'TOUT218',
                             Val => { TOM3_12 => 0, ATOM6_4 => 2 }
                           },
                 P25_13 => { Out => 'TOUT219',
                             Val => { TOM3_13 => 0, ATOM6_5 => 2 }
                           },
                 P25_14 => { Out => 'TOUT220',
                             Val => { TOM3_14 => 0, ATOM6_6 => 2 }
                           },
                 P25_15 => { Out => 'TOUT221',
                             Val => { TOM3_15 => 0, ATOM6_7 => 2 }
                           },
                 # Port 26
                 P26_0  => { Out => 'TOUT212',
                             Val => { TOM3_6 => 0, ATOM5_6 => 2 }
                           },
                 # Port 30
                 P30_0  => { Out => 'TOUT190',
                             Val => { TOM4_0 => 0, ATOM7_0 => 2 }
                           },
                 P30_1  => { Out => 'TOUT191',
                             Val => { TOM4_1 => 0, ATOM7_1 => 2 }
                           },
                 P30_2  => { Out => 'TOUT192',
                             Val => { TOM4_2 => 0, ATOM7_2 => 2 }
                           },
                 P30_3  => { Out => 'TOUT193',
                             Val => { TOM4_3 => 0, ATOM7_3 => 2 }
                           },
                 P30_4  => { Out => 'TOUT194',
                             Val => { TOM4_4 => 0, ATOM7_4 => 2 }
                           },
                 P30_5  => { Out => 'TOUT195',
                             Val => { TOM4_5 => 0, ATOM7_5 => 2 }
                           },
                 P30_6  => { Out => 'TOUT196',
                             Val => { TOM4_6 => 0, ATOM7_6 => 2 }
                           },
                 P30_7  => { Out => 'TOUT197',
                             Val => { TOM4_7 => 0, ATOM7_7 => 2 }
                           },
                 P30_8  => { Out => 'TOUT198',
                             Val => { TOM4_8 => 0, ATOM8_0 => 2 }
                           },
                 P30_9  => { Out => 'TOUT199',
                             Val => { TOM4_9 => 0, ATOM8_1 => 2 }
                           },
                 P30_10 => { Out => 'TOUT200',
                             Val => { TOM4_10 => 0, ATOM8_2 => 2 }
                           },
                 P30_11 => { Out => 'TOUT201',
                             Val => { TOM4_11 => 0, ATOM8_3 => 2 }
                           },
                 P30_12 => { Out => 'TOUT202',
                             Val => { TOM4_12 => 0, ATOM8_4 => 2 }
                           },
                 P30_13 => { Out => 'TOUT203',
                             Val => { TOM4_13 => 0, ATOM8_5 => 2 }
                           },
                 P30_14 => { Out => 'TOUT204',
                             Val => { TOM4_14 => 0, ATOM8_6 => 2 }
                           },
                 P30_15 => { Out => 'TOUT205',
                             Val => { TOM4_15 => 0, ATOM8_7 => 2 }
                           },
                 # Port 31
                 P31_0  => { Out => 'TOUT174',
                             Val => { TOM3_0 => 0, ATOM5_0 => 2 }
                           },
                 P31_1  => { Out => 'TOUT175',
                             Val => { TOM3_1 => 0, ATOM5_1 => 2 }
                           },
                 P31_2  => { Out => 'TOUT176',
                             Val => { TOM3_2 => 0, ATOM5_2 => 2 }
                           },
                 P31_3  => { Out => 'TOUT177',
                             Val => { TOM3_3 => 0, ATOM5_3 => 2 }
                           },
                 P31_4  => { Out => 'TOUT178',
                             Val => { TOM3_4 => 0, ATOM5_4 => 2 }
                           },
                 P31_5  => { Out => 'TOUT179',
                             Val => { TOM3_5 => 0, ATOM5_5 => 2 }
                           },
                 P31_6  => { Out => 'TOUT180',
                             Val => { TOM3_6 => 0, ATOM5_6 => 2 }
                           },
                 P31_7  => { Out => 'TOUT181',
                             Val => { TOM3_7 => 0, ATOM5_7 => 2 }
                           },
                 P31_8  => { Out => 'TOUT182',
                             Val => { TOM3_8 => 0, ATOM6_0 => 2 }
                           },
                 P31_9  => { Out => 'TOUT183',
                             Val => { TOM3_9 => 0, ATOM6_1 => 2 }
                           },
                 P31_10 => { Out => 'TOUT184',
                             Val => { TOM3_10 => 0, ATOM6_2 => 2 }
                           },
                 P31_11 => { Out => 'TOUT185',
                             Val => { TOM3_11 => 0, ATOM6_3 => 2 }
                           },
                 P31_12 => { Out => 'TOUT186',
                             Val => { TOM3_12 => 0, ATOM6_4 => 2 }
                           },
                 P31_13 => { Out => 'TOUT187',
                             Val => { TOM3_13 => 0, ATOM6_5 => 2 }
                           },
                 P31_14 => { Out => 'TOUT188',
                             Val => { TOM3_14 => 0, ATOM6_6 => 2 }
                           },
                 P31_15 => { Out => 'TOUT189',
                             Val => { TOM3_15 => 0, ATOM6_7 => 2 }
                           },
                 # Port 32
                 P32_0  => { Reg => 'TOUTSEL2', Pos =>  8, Out => 'TOUT36',
                             Val => { TOM1_14 => 0, TOM2_14 => 1, ATOM2_6 => 2, ATOM3_6 => 3}
                           },
#                P32_1: no connection possible
                 P32_2  => { Out => 'TOUT38',
                             Val => { TOM0_3 => 0,  TOM1_3 => 1,  ATOM0_3 => 2, ATOM1_3 => 3}
                           },
                 P32_3  => { Out => 'TOUT39',
                             Val => { TOM0_4 => 0,  TOM1_4 => 1,  ATOM0_4 => 2, ATOM1_4 => 3}
                           },
                 P32_4  => { Out => 'TOUT40',
                             Val => { TOM0_5 => 0,  TOM1_5 => 1,  ATOM0_5 => 2, ATOM1_5 => 3}
                           },
                 P32_5  => { Out => 'TOUT140',
                             Val => { ATOM2_7 => 0, TOM3_15 => 1}
                           },
                 P32_6  => { Out => 'TOUT141',
                             Val => { TOM1_8 => 0,  ATOM6_0 => 2}
                           },
                 P32_7  => { Out => 'TOUT142',
                             Val => { TOM1_9 => 0,  ATOM6_1 => 2}
                           },
                 # Port 33
                 P33_0  => { Reg => 'TOUTSEL1', Pos => 12, Out => 'TOUT22',
                             Val => { TOM0_4 => 0, TOM1_4 => 1, ATOM2_4 => 2, ATOM3_4 => 3}
                           },
                 P33_1  => { Reg => 'TOUTSEL1', Pos => 14, Out => 'TOUT23',
                             Val => { TOM0_5 => 0, TOM1_5 => 1, ATOM0_5 => 2, ATOM1_5 => 3}
                           },
                 P33_2  => { Reg => 'TOUTSEL1', Pos => 16, Out => 'TOUT24',
                             Val => { TOM0_6 => 0, TOM1_6 => 1, ATOM0_6 => 2, ATOM1_6 => 3}
                           },
                 P33_3  => { Reg => 'TOUTSEL1', Pos => 18, Out => 'TOUT25',
                             Val => { TOM0_7 => 0, TOM1_7 => 1, ATOM0_7 => 2, ATOM1_7 => 3}
                           },
                 P33_4  => { Reg => 'TOUTSEL1', Pos => 20, Out => 'TOUT26',
                             Val => { TOM0_0 => 0, TOM1_0 => 1, ATOM2_0 => 2, ATOM3_0 => 3}
                           },
                 P33_5  => { Reg => 'TOUTSEL1', Pos => 22, Out => 'TOUT27',
                             Val => { TOM0_1 => 0, TOM1_1 => 1, ATOM2_1 => 2, ATOM3_1 => 3}
                           },
                 P33_6  => { Reg => 'TOUTSEL1', Pos => 24, Out => 'TOUT28',
                             Val => { TOM0_2 => 0, TOM1_2 => 1, ATOM2_2 => 2, ATOM3_2 => 3}
                           },
                 P33_7  => { Reg => 'TOUTSEL1', Pos => 26, Out => 'TOUT29',
                             Val => { TOM0_3 => 0, TOM1_3 => 1, ATOM2_3 => 2, ATOM3_3 => 3}
                           },
                 P33_8  => { Reg => 'TOUTSEL1', Pos => 28, Out => 'TOUT30',
                             Val => { TOM0_4 => 0, TOM1_4 => 1, ATOM2_4 => 2, ATOM3_4 => 3}
                           },
                 P33_9  => { Reg => 'TOUTSEL1', Pos => 30, Out => 'TOUT31',
                             Val => { TOM0_1 => 0, TOM1_1 => 1, ATOM0_1 => 2, ATOM1_1 => 3}
                           },
                 P33_10 => { Reg => 'TOUTSEL2', Pos =>  0, Out => 'TOUT32',
                             Val => { TOM0_0 => 0, TOM1_0 => 1, ATOM2_0 => 2, ATOM3_0 => 3}
                           },
                 P33_11 => { Reg => 'TOUTSEL2', Pos =>  2, Out => 'TOUT33',
                             Val => { TOM0_2 => 0, TOM1_2 => 1, ATOM0_2 => 2, ATOM1_2 => 3}
                           },
                 P33_12 => { Reg => 'TOUTSEL2', Pos =>  4, Out => 'TOUT34',
                             Val => { TOM1_12 => 0, TOM2_12 => 1, ATOM2_4 => 2, ATOM3_4 => 3}
                           },
                 P33_13 => { Reg => 'TOUTSEL2', Pos =>  6, Out => 'TOUT35',
                             Val => { TOM1_13 => 0, TOM2_13 => 1, ATOM2_5 => 2, ATOM3_5 => 3}
                           },
                 P33_14 => { Reg => 'TOUTSEL8', Pos => 30, Out => 'TOUT143',
                             Val => { TOM1_10 => 0, ATOM6_2 => 2 }
                           },
                 P33_15 => { Reg => 'TOUTSEL9', Pos =>  0, Out => 'TOUT144',
                             Val => { TOM1_11 => 0, ATOM6_3 => 2 }
                           },
                 # Port 34
#                 P34_0  => { Reg => 'TOUTSEL9', Pos =>  2, Out => 'TOUT145',
#                             Val => { TOM1_12 => 0 }
#                           },
                 P34_1  => { Reg => 'TOUTSEL9', Pos =>  4, Out => 'TOUT146',
                             Val => { TOM1_13 => 0, ATOM6_5 => 2 }
                           },
                 P34_2  => { Reg => 'TOUTSEL9', Pos =>  6, Out => 'TOUT147',
                             Val => { TOM1_14 => 0, ATOM6_6 => 2 }
                           },
                 P34_3  => { Reg => 'TOUTSEL9', Pos =>  8, Out => 'TOUT148',
                             Val => { TOM1_15 => 0, ATOM6_7 => 2 }
                           },
                 P34_4  => { Reg => 'TOUTSEL9', Pos => 10, Out => 'TOUT149',
                             Val => { TOM2_15 => 0, ATOM7_0 => 2 }
                           },
                 P34_5  => { Reg => 'TOUTSEL9', Pos => 12, Out => 'TOUT150',
                             Val => { TOM1_15 => 0, ATOM7_1 => 2 }
                           },
                 # ADC trigger
                 ADC0_TRIG0 => { Reg => 'ADCTRIG0OUT0',
                                 Pos => 0,
                                 Val => { TOM0_6  =>  1,
                                          TOM0_7  =>  2,
                                          TOM0_13 =>  3,
                                          TOM0_14 =>  4,
                                          ATOM0_4 =>  5,
                                          ATOM0_5 =>  6,
                                          ATOM0_6 =>  7,
                                          ATOM0_7 =>  8,
                                          ATOM1_4 =>  9,
                                          ATOM1_5 => 10,
                                          ATOM1_6 => 11,
                                          ATOM1_7 => 12 }
                               },
                 ADC0_TRIG1 => { Reg => 'ADCTRIG1OUT0',
                                 Pos => 0,
                                 Val => { TOM1_6  =>  1,
                                          TOM1_7  =>  2,
                                          TOM1_13 =>  3,
                                          TOM1_14 =>  4,
                                          ATOM1_4 =>  5,
                                          ATOM1_5 =>  6,
                                          ATOM1_6 =>  7,
                                          ATOM1_7 =>  8,
                                          TOM0_14 =>  9,
                                          TOM0_15 => 10,
                                          ATOM0_4 => 11,
                                          ATOM0_5 => 12,
                                          ATOM0_6 => 13,
                                          ATOM0_7 => 14 }
                               },
                 ADC1_TRIG0 => { Reg => 'ADCTRIG0OUT0',
                                 Pos => 4,
# this is done below for reliability reasons Val => \%{$xOutCon_h{ADC0_TRIG0}{Val}}
                               },
                 ADC1_TRIG1 => { Reg => 'ADCTRIG1OUT0',
                                 Pos => 4,
# this is done below for reliability reasons Val => \%{$xOutCon_h{ADC0_TRIG1}{Val}}
                               },
                 ADC2_TRIG0 => { Reg => 'ADCTRIG0OUT0',
                                 Pos => 8,
# this is done below for reliability reasons Val => \%{$xOutCon_h{ADC0_TRIG0}{Val}}
                               },
                 ADC2_TRIG1 => { Reg => 'ADCTRIG1OUT0',
                                 Pos => 8,
# this is done below for reliability reasons Val => \%{$xOutCon_h{ADC0_TRIG1}{Val}}
                               },
                 ADC3_TRIG0 => { Reg => 'ADCTRIG0OUT0',
                                 Pos => 12,
                                 Val => { TOM0_6  =>  1,
                                          TOM0_7  =>  2,
                                          TOM0_13 =>  3,
                                          TOM0_14 =>  4,
                                          ATOM0_4 =>  5,
                                          ATOM0_5 =>  6,
                                          ATOM0_6 =>  7,
                                          ATOM0_7 =>  8,
                                          TOM1_6  =>  9,
                                          TOM1_7  => 10,
                                          ATOM2_4 => 11,
                                          ATOM2_5 => 12,
                                          ATOM3_4 => 13,
                                          ATOM3_5 => 14 }
                               },
                 ADC3_TRIG1 => { Reg => 'ADCTRIG1OUT0',
                                 Pos => 12,
                                 Val => { TOM1_6  =>  1,
                                          TOM1_7  =>  2,
                                          TOM1_13 =>  3,
                                          TOM1_14 =>  4,
                                          ATOM1_4 =>  5,
                                          ATOM1_5 =>  6,
                                          ATOM1_6 =>  7,
                                          ATOM1_7 =>  8,
                                          TOM1_14 =>  9,
                                          TOM1_15 => 10,
                                          ATOM2_6 => 11,
                                          ATOM2_7 => 12,
                                          ATOM3_6 => 13,
                                          ATOM3_7 => 14 }
                               },
                 ADC4_TRIG0 => { Reg => 'ADCTRIG0OUT0',
                                 Pos => 16,
#                                 Val => \%{$xOutCon_h{ADC3_TRIG0}{Val}}
                               },
                 ADC4_TRIG1 => { Reg => 'ADCTRIG1OUT0',
                                 Pos => 16,
#                                 Val => \%{$xOutCon_h{ADC3_TRIG1}{Val}}
                               },
                 ADC5_TRIG0 => { Reg => 'ADCTRIG0OUT0',
                                 Pos => 20,
                                 Val => { TOM0_6  =>  1,
                                          TOM0_7  =>  2,
                                          TOM0_13 =>  3,
                                          TOM0_14 =>  4,
                                          ATOM0_4 =>  5,
                                          ATOM0_5 =>  6,
                                          ATOM0_6 =>  7,
                                          ATOM0_7 =>  8,
                                          TOM1_6  =>  9,
                                          TOM1_7  => 10,
                                          ATOM4_4 => 11,
                                          ATOM4_5 => 12,
                                          ATOM3_4 => 13,
                                          ATOM3_5 => 14,
                                          TOM0_15 => 15 }
                               },
                 ADC5_TRIG1 => { Reg => 'ADCTRIG1OUT0',
                                 Pos => 20,
                                 Val => { TOM1_6  =>  1,
                                          TOM1_7  =>  2,
                                          TOM1_13 =>  3,
                                          TOM1_14 =>  4,
                                          ATOM1_4 =>  5,
                                          ATOM1_5 =>  6,
                                          ATOM1_6 =>  7,
                                          ATOM1_7 =>  8,
                                          TOM0_14 =>  9,
                                          TOM0_15 => 10,
                                          ATOM4_6 => 11,
                                          ATOM4_7 => 12,
                                          ATOM3_6 => 13,
                                          ATOM3_7 => 14 }
                               },
                 ADC6_TRIG0 => { Reg => 'ADCTRIG0OUT0',
                                 Pos => 24,
#                                 Val => \%{$xOutCon_h{ADC5_TRIG0}{Val}}
                               },
                 ADC6_TRIG1 => { Reg => 'ADCTRIG1OUT0',
                                 Pos => 24,
#                                 Val => \%{$xOutCon_h{ADC5_TRIG1}{Val}}
                               },
                 ADC7_TRIG0 => { Reg => 'ADCTRIG0OUT0',
                                 Pos => 28,
#                                 Val => \%{$xOutCon_h{ADC5_TRIG0}{Val}}
                               },
                 ADC7_TRIG1 => { Reg => 'ADCTRIG1OUT0',
                                 Pos => 28,
#                                 Val => \%{$xOutCon_h{ADC5_TRIG1}{Val}}
                               },
                 ADC8_TRIG0 => { Reg => 'ADCTRIG0OUT1',
                                 Pos => 0,
                                 Val => { TOM2_6  =>  1,
                                          TOM2_7  =>  2,
                                          TOM0_13 =>  3,
                                          TOM0_14 =>  4,
                                          ATOM4_4 =>  5,
                                          ATOM4_5 =>  6,
                                          ATOM5_4 =>  7,
                                          ATOM5_5 =>  8,
                                          TOM0_6  =>  9,
                                          TOM0_7  => 10,
                                          ATOM0_4 => 11,
                                          ATOM0_5 => 12,
                                          ATOM0_6 => 13,
                                          ATOM0_7 => 14  }
                               },
                 ADC8_TRIG1 => { Reg => 'ADCTRIG1OUT1',
                                 Pos => 0,
                                 Val => { TOM2_14 =>  1,
                                          TOM2_15 =>  2,
                                          TOM1_13 =>  3,
                                          TOM1_14 =>  4,
                                          ATOM4_6 =>  5,
                                          ATOM4_7 =>  6,
                                          ATOM5_6 =>  7,
                                          ATOM5_7 =>  8,
                                          TOM1_6  =>  9,
                                          TOM1_7  => 10,
                                          ATOM1_4 => 11,
                                          ATOM1_5 => 12,
                                          ATOM1_6 => 13,
                                          ATOM1_7 => 14  }
                               },
                 ADC9_TRIG0 => { Reg => 'ADCTRIG0OUT1',
                                 Pos => 4,
#                                 Val => \%{$xOutCon_h{ADC8_TRIG0}{Val}}
                               },
                 ADC9_TRIG1 => { Reg => 'ADCTRIG1OUT1',
                                 Pos => 4,
#                                 Val => \%{$xOutCon_h{ADC8_TRIG1}{Val}}
                               },
                 ADC10_TRIG0 => { Reg => 'ADCTRIG0OUT1',
                                  Pos => 8,
#                                 Val => \%{$xOutCon_h{ADC8_TRIG0}{Val}}
                               },
                 ADC10_TRIG1 => { Reg => 'ADCTRIG1OUT1',
                                  Pos => 8,
#                                 Val => \%{$xOutCon_h{ADC8_TRIG1}{Val}}
                               },
                 ADC11_TRIG0 => { Reg => 'ADCTRIG0OUT1',
                                  Pos => 12,
#                                 Val => \%{$xOutCon_h{ADC8_TRIG0}{Val}}
                               },
                 ADC11_TRIG1 => { Reg => 'ADCTRIG1OUT1',
                                  Pos => 12,
#                                 Val => \%{$xOutCon_h{ADC8_TRIG1}{Val}}
                               },
# ADC8 is the background ADC on IFX Dev4: Pos = 0
                 ADC_B_TRIG0 => { Reg => 'ADCTRIG0OUT1',
                                  Pos => 0,
#                                 Val => \%{$xOutCon_h{ADC8_TRIG0}{Val}}
                               },
                 ADC_B_TRIG1 => { Reg => 'ADCTRIG1OUT1',
                                  Pos => 0,
#                                 Val => \%{$xOutCon_h{ADC8_TRIG1}{Val}}
                               },
                 DSADC0_TRIG0 => { Reg => 'DSADCOUTSEL00',
                                   Pos => 0,
                                   Val => { TOM0_6  =>  0,
                                            TOM0_7  =>  1,
                                            TOM0_13 =>  2,
                                            TOM0_14 =>  3,
                                            ATOM0_4 =>  4,
                                            ATOM0_5 =>  5,
                                            ATOM0_6 =>  6,
                                            ATOM0_7 =>  7 }
                                 },
                 DSADC0_TRIG1 => { Reg => 'DSADCOUTSEL10',
                                   Pos => 0,
                                   Val => { TOM2_6  =>  0,
                                            TOM2_7  =>  1,
                                            TOM2_13 =>  2,
                                            TOM2_14 =>  3,
                                            ATOM2_4 =>  4,
                                            ATOM2_5 =>  5,
                                            ATOM2_6 =>  6,
                                            ATOM2_7 =>  7 }
                                 },
                 DSADC1_TRIG0 => { Reg => 'DSADCOUTSEL00',
                                   Pos => 4,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG0}{Val}}
                                 },
                 DSADC1_TRIG1 => { Reg => 'DSADCOUTSEL10',
                                   Pos => 4,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG1}{Val}}
                                 },
                 DSADC2_TRIG0 => { Reg => 'DSADCOUTSEL00',
                                   Pos => 8,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG0}{Val}}
                                 },
                 DSADC2_TRIG1 => { Reg => 'DSADCOUTSEL10',
                                   Pos => 8,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG1}{Val}}
                                 },
                 DSADC3_TRIG0 => { Reg => 'DSADCOUTSEL00',
                                   Pos => 12,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG0}{Val}}
                                 },
                 DSADC3_TRIG1 => { Reg => 'DSADCOUTSEL10',
                                   Pos => 12,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG1}{Val}}
                                 },
                 DSADC4_TRIG0 => { Reg => 'DSADCOUTSEL00',
                                   Pos => 16,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG0}{Val}}
                                 },
                 DSADC4_TRIG1 => { Reg => 'DSADCOUTSEL10',
                                   Pos => 16,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG1}{Val}}
                                 },
                 DSADC5_TRIG0 => { Reg => 'DSADCOUTSEL00',
                                   Pos => 20,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG0}{Val}}
                                 },
                 DSADC5_TRIG1 => { Reg => 'DSADCOUTSEL10',
                                   Pos => 20,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG1}{Val}}
                                 },
                 DSADC6_TRIG0 => { Reg => 'DSADCOUTSEL00',
                                   Pos => 24,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG0}{Val}}
                                 },
                 DSADC6_TRIG1 => { Reg => 'DSADCOUTSEL10',
                                   Pos => 24,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG1}{Val}}
                                 },
                 DSADC7_TRIG0 => { Reg => 'DSADCOUTSEL00',
                                   Pos => 28,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG0}{Val}}
                                 },
                 DSADC7_TRIG1 => { Reg => 'DSADCOUTSEL10',
                                   Pos => 28,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG1}{Val}}
                                 },
                 DSADC8_TRIG0 => { Reg => 'DSADCOUTSEL01',
                                   Pos => 0,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG0}{Val}}
                                 },
                 DSADC8_TRIG1 => { Reg => 'DSADCOUTSEL11',
                                   Pos => 0,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG1}{Val}}
                                 },
                 DSADC9_TRIG0 => { Reg => 'DSADCOUTSEL01',
                                   Pos => 4,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG0}{Val}}
                                 },
                 DSADC9_TRIG1 => { Reg => 'DSADCOUTSEL11',
                                   Pos => 4,
#                                   Val => \%{$xOutCon_h{DSADC0_TRIG1}{Val}}
                                 }
               );

  $xOutCon_h{ADC1_TRIG0}{Val} = $xOutCon_h{ADC0_TRIG0}{Val};
  $xOutCon_h{ADC1_TRIG1}{Val} = $xOutCon_h{ADC0_TRIG1}{Val};
  $xOutCon_h{ADC2_TRIG0}{Val} = $xOutCon_h{ADC0_TRIG0}{Val};
  $xOutCon_h{ADC2_TRIG1}{Val} = $xOutCon_h{ADC0_TRIG1}{Val};
  $xOutCon_h{ADC4_TRIG0}{Val} = $xOutCon_h{ADC3_TRIG0}{Val};
  $xOutCon_h{ADC4_TRIG1}{Val} = $xOutCon_h{ADC3_TRIG1}{Val};
  $xOutCon_h{ADC6_TRIG0}{Val} = $xOutCon_h{ADC5_TRIG0}{Val};
  $xOutCon_h{ADC6_TRIG1}{Val} = $xOutCon_h{ADC5_TRIG1}{Val};
  $xOutCon_h{ADC7_TRIG0}{Val} = $xOutCon_h{ADC5_TRIG0}{Val};
  $xOutCon_h{ADC7_TRIG1}{Val} = $xOutCon_h{ADC5_TRIG1}{Val};
  $xOutCon_h{ADC9_TRIG0}{Val} = $xOutCon_h{ADC8_TRIG0}{Val};
  $xOutCon_h{ADC9_TRIG1}{Val} = $xOutCon_h{ADC8_TRIG1}{Val};
  $xOutCon_h{ADC10_TRIG0}{Val} = $xOutCon_h{ADC8_TRIG0}{Val};
  $xOutCon_h{ADC10_TRIG1}{Val} = $xOutCon_h{ADC8_TRIG1}{Val};
  $xOutCon_h{ADC11_TRIG0}{Val} = $xOutCon_h{ADC8_TRIG0}{Val};
  $xOutCon_h{ADC11_TRIG1}{Val} = $xOutCon_h{ADC8_TRIG1}{Val};
# ADC11 is the background ADC on IFX Dev4
  $xOutCon_h{ADC_B_TRIG0}{Val} = $xOutCon_h{ADC8_TRIG0}{Val};
  $xOutCon_h{ADC_B_TRIG1}{Val} = $xOutCon_h{ADC8_TRIG1}{Val};
  $xOutCon_h{DSADC1_TRIG0}{Val} = $xOutCon_h{DSADC0_TRIG0}{Val};
  $xOutCon_h{DSADC1_TRIG1}{Val} = $xOutCon_h{DSADC0_TRIG1}{Val};
  $xOutCon_h{DSADC2_TRIG0}{Val} = $xOutCon_h{DSADC0_TRIG0}{Val};
  $xOutCon_h{DSADC2_TRIG1}{Val} = $xOutCon_h{DSADC0_TRIG1}{Val};
  $xOutCon_h{DSADC3_TRIG0}{Val} = $xOutCon_h{DSADC0_TRIG0}{Val};
  $xOutCon_h{DSADC3_TRIG1}{Val} = $xOutCon_h{DSADC0_TRIG1}{Val};
  $xOutCon_h{DSADC4_TRIG0}{Val} = $xOutCon_h{DSADC0_TRIG0}{Val};
  $xOutCon_h{DSADC4_TRIG1}{Val} = $xOutCon_h{DSADC0_TRIG1}{Val};
  $xOutCon_h{DSADC5_TRIG0}{Val} = $xOutCon_h{DSADC0_TRIG0}{Val};
  $xOutCon_h{DSADC5_TRIG1}{Val} = $xOutCon_h{DSADC0_TRIG1}{Val};
  $xOutCon_h{DSADC6_TRIG0}{Val} = $xOutCon_h{DSADC0_TRIG0}{Val};
  $xOutCon_h{DSADC6_TRIG1}{Val} = $xOutCon_h{DSADC0_TRIG1}{Val};
  $xOutCon_h{DSADC7_TRIG0}{Val} = $xOutCon_h{DSADC0_TRIG0}{Val};
  $xOutCon_h{DSADC7_TRIG1}{Val} = $xOutCon_h{DSADC0_TRIG1}{Val};
  $xOutCon_h{DSADC8_TRIG0}{Val} = $xOutCon_h{DSADC0_TRIG0}{Val};
  $xOutCon_h{DSADC8_TRIG1}{Val} = $xOutCon_h{DSADC0_TRIG1}{Val};
  $xOutCon_h{DSADC9_TRIG0}{Val} = $xOutCon_h{DSADC0_TRIG0}{Val};
  $xOutCon_h{DSADC9_TRIG1}{Val} = $xOutCon_h{DSADC0_TRIG1}{Val};

  # correct the hash for IFX DEV 4 B-step
  # the SARADC background module is connected differently there
  if ( $xCpuType_ph->{Type} eq "MCU_RB_IFX_UC1_DEV4_B" )
  {
    $xOutCon_h{ADC_B_TRIG0}{Pos} = 12;     # Pos = 0 on A-step, 12 on B-Step
    $xOutCon_h{ADC_B_TRIG1}{Pos} = 12;     # Pos = 0 on A-step, 12 on B-Step
  }

  # remove the 'CH' from $locOrigin_s string
  $locOrigin_s =~ s/CH//;

  # check if connection is possible
  if ( exists($xOutCon_h{$locConn_s}{Val}{$locOrigin_s}) )
  {
    # check if a port connection is requested
    if ( $locConn_s =~ m/P\d+_\d+/ )
    {
      # get output line number (e.g. TOUT234)
      $locOut_s = $xOutCon_h{$locConn_s}{Out};
      $numOut_s = rba_Gtm_Lib::GetNum($locOut_s);
      # now calculate register index and bit position based on output number
      $locReg_s = "TOUTSEL".(int($numOut_s / 16));
      $locPos_s = ($numOut_s * 2) % 32;
      $locVal_s = $xOutCon_h{$locConn_s}{Val}{$locOrigin_s};
    }
    else
    {
      $locReg_s = $xOutCon_h{$locConn_s}{Reg};
      $locPos_s = $xOutCon_h{$locConn_s}{Pos};
      $locOut_s = $xOutCon_h{$locConn_s}{Out} if ( exists($xOutCon_h{$locConn_s}{Out}) );
      $locVal_s = $xOutCon_h{$locConn_s}{Val}{$locOrigin_s};
    }
  }
#  my $marker = 0;
#  if ($marker == 0)
#  {
#    conf_process::CreateDumpFileLocalHash("c:/Temp/rba_Gtm_OutHash.txt", \%xOutCon_h);
##    conf_process::CreateDumpFile("$path_Reports_s/rba_Gtm_Dump.txt", "rba_Gtm");
##    print Dumper(\%xOutCon_h);
#    $marker = 1;
#  }

  return ('Reg' => $locReg_s, 'Pos' => $locPos_s, 'Out' => $locOut_s, 'Val' => $locVal_s);
}


####################################################################################################
# GetTimInpData()
#
# $_[0]: TIM module (TIM1)
# $_[1]: TIM channel (CH3)
# $_[2]: Input connection (P02_3)
#
# \retval  CHSEL bitfield value if connection possible, else 'undef'
####################################################################################################
sub GetTimInpData ($$$);
sub GetTimInpData ($$$)
{
  my %xGetTimChsel_h;
  my $locModule_s     = $_[0];
  my $locChannel_s    = $_[1];
  my $locConnection_s = $_[2];
  my %dataInp_h       = ();

#print "GetTimInpData: $locModule_s, $locChannel_s, $locConnection_s\n";

  %xGetTimChsel_h = (TIM0   => { CH0 => { 0            => { Reg => "TIM0INSEL", Pos =>  0, Val =>  0, CHSEL =>  0 },
                                          P00_9        => { Reg => "TIM0INSEL", Pos =>  0, Val =>  1, CHSEL =>  1 },
                                          P02_0        => { Reg => "TIM0INSEL", Pos =>  0, Val =>  2, CHSEL =>  2 },
                                          P10_7        => { Reg => "TIM0INSEL", Pos =>  0, Val =>  3, CHSEL =>  3 },
                                          P14_5        => { Reg => "TIM0INSEL", Pos =>  0, Val =>  4, CHSEL =>  4 },
                                          P14_7        => { Reg => "TIM0INSEL", Pos =>  0, Val =>  5, CHSEL =>  5 },
                                          P15_6        => { Reg => "TIM0INSEL", Pos =>  0, Val =>  6, CHSEL =>  6 },
                                          P21_2        => { Reg => "TIM0INSEL", Pos =>  0, Val =>  7, CHSEL =>  7 },
                                          P22_1        => { Reg => "TIM0INSEL", Pos =>  0, Val =>  8, CHSEL =>  8 },
                                          P33_10       => { Reg => "TIM0INSEL", Pos =>  0, Val =>  9, CHSEL =>  9 },
                                          P33_4        => { Reg => "TIM0INSEL", Pos =>  0, Val => 10, CHSEL => 10 },
                                          P13_12       => { Reg => "TIM0INSEL", Pos =>  0, Val => 11, CHSEL => 11 },
                                          SCU_PDOUT0   => { Reg => "TIM0INSEL", Pos =>  0, Val => 12, CHSEL => 12 },
#                                         reserved                                                13
                                          TIM0_MUXOUT0 => { Reg => "TIM0INSEL", Pos =>  0, Val => 14, CHSEL => 14 },
                                          VADC_C0SR0   => { Reg => "TIM0INSEL", Pos =>  0, Val => 15, CHSEL => 15 },
                                          ARU_ADR      => { Val => 0x001 },
                                        },
                                 CH1 => { 0            => { Reg => "TIM0INSEL", Pos =>  4, Val =>  0, CHSEL =>  0 },
                                          P00_10       => { Reg => "TIM0INSEL", Pos =>  4, Val =>  1, CHSEL =>  1 },
                                          P02_1        => { Reg => "TIM0INSEL", Pos =>  4, Val =>  2, CHSEL =>  2 },
                                          P10_1        => { Reg => "TIM0INSEL", Pos =>  4, Val =>  3, CHSEL =>  3 },
                                          P14_6        => { Reg => "TIM0INSEL", Pos =>  4, Val =>  4, CHSEL =>  4 },
                                          P15_7        => { Reg => "TIM0INSEL", Pos =>  4, Val =>  5, CHSEL =>  5 },
                                          P21_3        => { Reg => "TIM0INSEL", Pos =>  4, Val =>  6, CHSEL =>  6 },
                                          P22_0        => { Reg => "TIM0INSEL", Pos =>  4, Val =>  7, CHSEL =>  7 },
                                          P33_5        => { Reg => "TIM0INSEL", Pos =>  4, Val =>  8, CHSEL =>  8 },
                                          P33_9        => { Reg => "TIM0INSEL", Pos =>  4, Val =>  9, CHSEL =>  9 },
                                          P10_9        => { Reg => "TIM0INSEL", Pos =>  4, Val => 10, CHSEL => 10 },
#                                         reserved                                                11
                                          SCU_PDOUT1   => { Reg => "TIM0INSEL", Pos =>  4, Val => 12, CHSEL => 12 },
                                          CAN_INT12    => { Reg => "TIM0INSEL", Pos =>  4, Val => 13, CHSEL => 13 },
                                          TIM0_MUXOUT1 => { Reg => "TIM0INSEL", Pos =>  4, Val => 14, CHSEL => 14 },
                                          VADC_C1SR0   => { Reg => "TIM0INSEL", Pos =>  4, Val => 15, CHSEL => 15 },
                                          ARU_ADR      => { Val => 0x002 },
                                        },
                                 CH2 => { 0            => { Reg => "TIM0INSEL", Pos =>  8, Val =>  0, CHSEL =>  0 },
                                          P00_11       => { Reg => "TIM0INSEL", Pos =>  8, Val =>  1, CHSEL =>  1 },
                                          P02_2        => { Reg => "TIM0INSEL", Pos =>  8, Val =>  2, CHSEL =>  2 },
                                          P10_2        => { Reg => "TIM0INSEL", Pos =>  8, Val =>  3, CHSEL =>  3 },
                                          P10_5        => { Reg => "TIM0INSEL", Pos =>  8, Val =>  4, CHSEL =>  4 },
                                          P15_8        => { Reg => "TIM0INSEL", Pos =>  8, Val =>  5, CHSEL =>  5 },
                                          P21_4        => { Reg => "TIM0INSEL", Pos =>  8, Val =>  6, CHSEL =>  6 },
                                          P23_5        => { Reg => "TIM0INSEL", Pos =>  8, Val =>  7, CHSEL =>  7 },
                                          P33_11       => { Reg => "TIM0INSEL", Pos =>  8, Val =>  8, CHSEL =>  8 },
                                          P33_6        => { Reg => "TIM0INSEL", Pos =>  8, Val =>  9, CHSEL =>  9 },
                                          P02_9        => { Reg => "TIM0INSEL", Pos =>  8, Val => 10, CHSEL => 10 },
                                          P10_10       => { Reg => "TIM0INSEL", Pos =>  8, Val => 11, CHSEL => 11 },
                                          SCU_PDOUT2   => { Reg => "TIM0INSEL", Pos =>  8, Val => 12, CHSEL => 12 },
                                          CAN_INT13    => { Reg => "TIM0INSEL", Pos =>  8, Val => 13, CHSEL => 13 },
                                          TIM0_MUXOUT2 => { Reg => "TIM0INSEL", Pos =>  8, Val => 14, CHSEL => 14 },
                                          VADC_C0SR1   => { Reg => "TIM0INSEL", Pos =>  8, Val => 15, CHSEL => 15 },
                                          ARU_ADR      => { Val => 0x003 },
                                        },
                                 CH3 => { 0            => { Reg => "TIM0INSEL", Pos => 12, Val =>  0, CHSEL =>  0 },
                                          P00_12       => { Reg => "TIM0INSEL", Pos => 12, Val =>  1, CHSEL =>  1 },
                                          P02_3        => { Reg => "TIM0INSEL", Pos => 12, Val =>  2, CHSEL =>  2 },
                                          P10_3        => { Reg => "TIM0INSEL", Pos => 12, Val =>  3, CHSEL =>  3 },
                                          P10_6        => { Reg => "TIM0INSEL", Pos => 12, Val =>  4, CHSEL =>  4 },
                                          P14_0        => { Reg => "TIM0INSEL", Pos => 12, Val =>  5, CHSEL =>  5 },
                                          P21_5        => { Reg => "TIM0INSEL", Pos => 12, Val =>  6, CHSEL =>  6 },
                                          P22_2        => { Reg => "TIM0INSEL", Pos => 12, Val =>  7, CHSEL =>  7 },
                                          P32_2        => { Reg => "TIM0INSEL", Pos => 12, Val =>  8, CHSEL =>  8 },
                                          P33_7        => { Reg => "TIM0INSEL", Pos => 12, Val =>  9, CHSEL =>  9 },
                                          P02_10       => { Reg => "TIM0INSEL", Pos => 12, Val => 10, CHSEL => 10 },
                                          P10_14       => { Reg => "TIM0INSEL", Pos => 12, Val => 11, CHSEL => 11 },
                                          SCU_PDOUT3   => { Reg => "TIM0INSEL", Pos => 12, Val => 12, CHSEL => 12 },
                                          CAN_INT14    => { Reg => "TIM0INSEL", Pos => 12, Val => 13, CHSEL => 13 },
                                          TIM0_MUXOUT3 => { Reg => "TIM0INSEL", Pos => 12, Val => 14, CHSEL => 14 },
                                          VADC_C1SR1   => { Reg => "TIM0INSEL", Pos => 12, Val => 15, CHSEL => 15 },
                                          ARU_ADR      => { Val => 0x004 },
                                        },
                                 CH4 => { 0            => { Reg => "TIM0INSEL", Pos => 16, Val =>  0, CHSEL =>  0 },
                                          P02_4        => { Reg => "TIM0INSEL", Pos => 16, Val =>  1, CHSEL =>  1 },
                                          P10_0        => { Reg => "TIM0INSEL", Pos => 16, Val =>  2, CHSEL =>  2 },
                                          P14_1        => { Reg => "TIM0INSEL", Pos => 16, Val =>  3, CHSEL =>  3 },
                                          P22_3        => { Reg => "TIM0INSEL", Pos => 16, Val =>  4, CHSEL =>  4 },
                                          P32_3        => { Reg => "TIM0INSEL", Pos => 16, Val =>  5, CHSEL =>  5 },
                                          P33_0        => { Reg => "TIM0INSEL", Pos => 16, Val =>  6, CHSEL =>  6 },
                                          P33_8        => { Reg => "TIM0INSEL", Pos => 16, Val =>  7, CHSEL =>  7 },
                                          P21_6        => { Reg => "TIM0INSEL", Pos => 16, Val =>  8, CHSEL =>  8 },
                                          P10_13       => { Reg => "TIM0INSEL", Pos => 16, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
#                                         reserved                                                11
                                          SCU_PDOUT4   => { Reg => "TIM0INSEL", Pos => 16, Val => 12, CHSEL => 12 },
                                          CAN_INT15    => { Reg => "TIM0INSEL", Pos => 16, Val => 13, CHSEL => 13 },
                                          TIM0_MUXOUT4 => { Reg => "TIM0INSEL", Pos => 16, Val => 14, CHSEL => 14 },
                                          VADC_C0SR2   => { Reg => "TIM0INSEL", Pos => 16, Val => 15, CHSEL => 15 },
                                          ARU_ADR      => { Val => 0x005 },
                                        },
                                 CH5 => { 0            => { Reg => "TIM0INSEL", Pos => 20, Val =>  0, CHSEL =>  0 },
                                          P02_5        => { Reg => "TIM0INSEL", Pos => 20, Val =>  1, CHSEL =>  1 },
                                          P10_8        => { Reg => "TIM0INSEL", Pos => 20, Val =>  2, CHSEL =>  2 },
                                          P14_2        => { Reg => "TIM0INSEL", Pos => 20, Val =>  3, CHSEL =>  3 },
                                          P23_0        => { Reg => "TIM0INSEL", Pos => 20, Val =>  4, CHSEL =>  4 },
                                          P32_4        => { Reg => "TIM0INSEL", Pos => 20, Val =>  5, CHSEL =>  5 },
                                          P33_1        => { Reg => "TIM0INSEL", Pos => 20, Val =>  6, CHSEL =>  6 },
                                          P21_7        => { Reg => "TIM0INSEL", Pos => 20, Val =>  7, CHSEL =>  7 },
                                          P01_3        => { Reg => "TIM0INSEL", Pos => 20, Val =>  8, CHSEL =>  8 },
                                          P10_11       => { Reg => "TIM0INSEL", Pos => 20, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
#                                         reserved                                                11
                                          SCU_PDOUT5   => { Reg => "TIM0INSEL", Pos => 20, Val => 12, CHSEL => 12 },
#                                         reserved                                                13
                                          TIM0_MUXOUT5 => { Reg => "TIM0INSEL", Pos => 20, Val => 14, CHSEL => 14 },
                                          VADC_C1SR2   => { Reg => "TIM0INSEL", Pos => 20, Val => 15, CHSEL => 15 },
                                          ARU_ADR      => { Val => 0x006 },
                                        },
                                 CH6 => { 0            => { Reg => "TIM0INSEL", Pos => 24, Val =>  0, CHSEL =>  0 },
                                          P02_6        => { Reg => "TIM0INSEL", Pos => 24, Val =>  1, CHSEL =>  1 },
                                          P10_4        => { Reg => "TIM0INSEL", Pos => 24, Val =>  2, CHSEL =>  2 },
                                          P14_3        => { Reg => "TIM0INSEL", Pos => 24, Val =>  3, CHSEL =>  3 },
                                          P23_1        => { Reg => "TIM0INSEL", Pos => 24, Val =>  4, CHSEL =>  4 },
                                          P23_2        => { Reg => "TIM0INSEL", Pos => 24, Val =>  5, CHSEL =>  5 },
                                          P33_2        => { Reg => "TIM0INSEL", Pos => 24, Val =>  6, CHSEL =>  6 },
                                          P20_0        => { Reg => "TIM0INSEL", Pos => 24, Val =>  7, CHSEL =>  7 },
                                          P01_4        => { Reg => "TIM0INSEL", Pos => 24, Val =>  8, CHSEL =>  8 },
                                          P10_15       => { Reg => "TIM0INSEL", Pos => 24, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
#                                         reserved                                                11
                                          SCU_PDOUT6   => { Reg => "TIM0INSEL", Pos => 24, Val => 12, CHSEL => 12 },
#                                         reserved                                                13
                                          TIM0_MUXOUT6 => { Reg => "TIM0INSEL", Pos => 24, Val => 14, CHSEL => 14 },
                                          VADC_C0SR3   => { Reg => "TIM0INSEL", Pos => 24, Val => 15, CHSEL => 15 },
                                          ARU_ADR      => { Val => 0x007 },
                                        },
                                 CH7 => { 0            => { Reg => "TIM0INSEL", Pos => 28, Val =>  0, CHSEL =>  0 },
                                          P02_7        => { Reg => "TIM0INSEL", Pos => 28, Val =>  1, CHSEL =>  1 },
                                          P14_4        => { Reg => "TIM0INSEL", Pos => 28, Val =>  2, CHSEL =>  2 },
                                          P20_8        => { Reg => "TIM0INSEL", Pos => 28, Val =>  3, CHSEL =>  3 },
                                          P23_3        => { Reg => "TIM0INSEL", Pos => 28, Val =>  4, CHSEL =>  4 },
                                          P23_4        => { Reg => "TIM0INSEL", Pos => 28, Val =>  5, CHSEL =>  5 },
                                          P33_3        => { Reg => "TIM0INSEL", Pos => 28, Val =>  6, CHSEL =>  6 },
                                          P02_11       => { Reg => "TIM0INSEL", Pos => 28, Val =>  7, CHSEL =>  7 },
                                          P11_15       => { Reg => "TIM0INSEL", Pos => 28, Val =>  8, CHSEL =>  8 },
#                                         reserved                                                 9
#                                         reserved                                                10
#                                         reserved                                                11
                                          SCU_PDOUT7   => { Reg => "TIM0INSEL", Pos => 28, Val => 12, CHSEL => 12 },
                                          ERAY_MT      => { Reg => "TIM0INSEL", Pos => 28, Val => 13, CHSEL => 13 },
                                          ERAY_MT0     => { Reg => "TIM0INSEL", Pos => 28, Val => 13, CHSEL => 13 },
                                          TIM0_MUXOUT7 => { Reg => "TIM0INSEL", Pos => 28, Val => 14, CHSEL => 14 },
                                          VADC_C1SR3   => { Reg => "TIM0INSEL", Pos => 28, Val => 15, CHSEL => 15 },
                                          ARU_ADR      => { Val => 0x008 },
                                        },
                               },
                     TIM1   => { CH0 => { 0            => { Reg => "TIM1INSEL", Pos =>  0, Val =>  0, CHSEL =>  0 },
                                          P00_9        => { Reg => "TIM1INSEL", Pos =>  0, Val =>  1, CHSEL =>  1 },
                                          P02_0        => { Reg => "TIM1INSEL", Pos =>  0, Val =>  2, CHSEL =>  2 },
                                          P10_7        => { Reg => "TIM1INSEL", Pos =>  0, Val =>  3, CHSEL =>  3 },
                                          P14_5        => { Reg => "TIM1INSEL", Pos =>  0, Val =>  4, CHSEL =>  4 },
                                          P14_7        => { Reg => "TIM1INSEL", Pos =>  0, Val =>  5, CHSEL =>  5 },
                                          P15_6        => { Reg => "TIM1INSEL", Pos =>  0, Val =>  6, CHSEL =>  6 },
                                          P21_2        => { Reg => "TIM1INSEL", Pos =>  0, Val =>  7, CHSEL =>  7 },
                                          P22_1        => { Reg => "TIM1INSEL", Pos =>  0, Val =>  8, CHSEL =>  8 },
                                          P33_10       => { Reg => "TIM1INSEL", Pos =>  0, Val =>  9, CHSEL =>  9 },
                                          P33_4        => { Reg => "TIM1INSEL", Pos =>  0, Val => 10, CHSEL => 10 },
                                          TIM1_MUXOUT0 => { Reg => "TIM1INSEL", Pos =>  0, Val => 11, CHSEL => 11 },
                                          VADC0_ARBCNT => { Reg => "TIM1INSEL", Pos =>  0, Val => 12, CHSEL => 12 },
                                          VADC_C0SR2   => { Reg => "TIM1INSEL", Pos =>  0, Val => 12, CHSEL => 12 },
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x009 },
                                        },
                                 CH1 => { 0            => { Reg => "TIM1INSEL", Pos =>  4, Val =>  0, CHSEL =>  0 },
                                          P00_10       => { Reg => "TIM1INSEL", Pos =>  4, Val =>  1, CHSEL =>  1 },
                                          P02_1        => { Reg => "TIM1INSEL", Pos =>  4, Val =>  2, CHSEL =>  2 },
                                          P10_1        => { Reg => "TIM1INSEL", Pos =>  4, Val =>  3, CHSEL =>  3 },
                                          P14_6        => { Reg => "TIM1INSEL", Pos =>  4, Val =>  4, CHSEL =>  4 },
                                          P15_7        => { Reg => "TIM1INSEL", Pos =>  4, Val =>  5, CHSEL =>  5 },
                                          P21_3        => { Reg => "TIM1INSEL", Pos =>  4, Val =>  6, CHSEL =>  6 },
                                          P22_0        => { Reg => "TIM1INSEL", Pos =>  4, Val =>  7, CHSEL =>  7 },
                                          P33_5        => { Reg => "TIM1INSEL", Pos =>  4, Val =>  8, CHSEL =>  8 },
                                          P33_9        => { Reg => "TIM1INSEL", Pos =>  4, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
                                          TIM1_MUXOUT1 => { Reg => "TIM1INSEL", Pos =>  4, Val => 11, CHSEL => 11 },
                                          VADC2_ARBCNT => { Reg => "TIM1INSEL", Pos =>  4, Val => 12, CHSEL => 12 },
                                          VADC_C1SR2   => { Reg => "TIM1INSEL", Pos =>  4, Val => 12, CHSEL => 12 },
                                          CAN_INT12    => { Reg => "TIM1INSEL", Pos =>  4, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
                                          VADC0_ARBCNT => { Reg => "TIM1INSEL", Pos =>  4, Val => 15, CHSEL => 15 },
                                          ARU_ADR      => { Val => 0x00A },
                                        },
                                 CH2 => { 0            => { Reg => "TIM1INSEL", Pos =>  8, Val =>  0, CHSEL =>  0 },
                                          P00_11       => { Reg => "TIM1INSEL", Pos =>  8, Val =>  1, CHSEL =>  1 },
                                          P02_2        => { Reg => "TIM1INSEL", Pos =>  8, Val =>  2, CHSEL =>  2 },
                                          P10_2        => { Reg => "TIM1INSEL", Pos =>  8, Val =>  3, CHSEL =>  3 },
                                          P10_5        => { Reg => "TIM1INSEL", Pos =>  8, Val =>  4, CHSEL =>  4 },
                                          P15_8        => { Reg => "TIM1INSEL", Pos =>  8, Val =>  5, CHSEL =>  5 },
                                          P21_4        => { Reg => "TIM1INSEL", Pos =>  8, Val =>  6, CHSEL =>  6 },
                                          P23_5        => { Reg => "TIM1INSEL", Pos =>  8, Val =>  7, CHSEL =>  7 },
                                          P33_11       => { Reg => "TIM1INSEL", Pos =>  8, Val =>  8, CHSEL =>  8 },
                                          P33_6        => { Reg => "TIM1INSEL", Pos =>  8, Val =>  9, CHSEL =>  9 },
                                          P23_6        => { Reg => "TIM1INSEL", Pos =>  8, Val => 10, CHSEL => 10 },
                                          TIM1_MUXOUT2 => { Reg => "TIM1INSEL", Pos =>  8, Val => 11, CHSEL => 11 },
                                          VADC4_ARBCNT => { Reg => "TIM1INSEL", Pos =>  8, Val => 12, CHSEL => 12 },
                                          VADC_C0SR3   => { Reg => "TIM1INSEL", Pos =>  8, Val => 12, CHSEL => 12 },
                                          CAN_INT13    => { Reg => "TIM1INSEL", Pos =>  8, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x00B },
                                        },
                                 CH3 => { 0            => { Reg => "TIM1INSEL", Pos => 12, Val =>  0, CHSEL =>  0 },
                                          P00_12       => { Reg => "TIM1INSEL", Pos => 12, Val =>  1, CHSEL =>  1 },
                                          P02_3        => { Reg => "TIM1INSEL", Pos => 12, Val =>  2, CHSEL =>  2 },
                                          P10_3        => { Reg => "TIM1INSEL", Pos => 12, Val =>  3, CHSEL =>  3 },
                                          P10_6        => { Reg => "TIM1INSEL", Pos => 12, Val =>  4, CHSEL =>  4 },
                                          P14_0        => { Reg => "TIM1INSEL", Pos => 12, Val =>  5, CHSEL =>  5 },
                                          P21_5        => { Reg => "TIM1INSEL", Pos => 12, Val =>  6, CHSEL =>  6 },
                                          P22_2        => { Reg => "TIM1INSEL", Pos => 12, Val =>  7, CHSEL =>  7 },
                                          P32_2        => { Reg => "TIM1INSEL", Pos => 12, Val =>  8, CHSEL =>  8 },
                                          P33_7        => { Reg => "TIM1INSEL", Pos => 12, Val =>  9, CHSEL =>  9 },
                                          P23_7        => { Reg => "TIM1INSEL", Pos => 12, Val => 10, CHSEL => 10 }, # Dev4 B
#                                         reserved                                                11
#                                         reserved                                                12
                                          CAN_INT14    => { Reg => "TIM1INSEL", Pos => 12, Val => 13, CHSEL => 13 },
                                          TIM1_MUXOUT3 => { Reg => "TIM1INSEL", Pos => 12, Val => 14, CHSEL => 14 },
                                          VADC_C1SR3   => { Reg => "TIM1INSEL", Pos => 12, Val => 15, CHSEL => 15 },
                                          ARU_ADR      => { Val => 0x00C },
                                        },
                                 CH4 => { 0            => { Reg => "TIM1INSEL", Pos => 16, Val =>  0, CHSEL =>  0 },
                                          P02_4        => { Reg => "TIM1INSEL", Pos => 16, Val =>  1, CHSEL =>  1 },
                                          P10_0        => { Reg => "TIM1INSEL", Pos => 16, Val =>  2, CHSEL =>  2 },
                                          P14_1        => { Reg => "TIM1INSEL", Pos => 16, Val =>  3, CHSEL =>  3 },
                                          P22_3        => { Reg => "TIM1INSEL", Pos => 16, Val =>  4, CHSEL =>  4 },
                                          P32_3        => { Reg => "TIM1INSEL", Pos => 16, Val =>  5, CHSEL =>  5 },
                                          P33_0        => { Reg => "TIM1INSEL", Pos => 16, Val =>  6, CHSEL =>  6 },
                                          P33_8        => { Reg => "TIM1INSEL", Pos => 16, Val =>  7, CHSEL =>  7 },
                                          P21_6        => { Reg => "TIM1INSEL", Pos => 16, Val =>  8, CHSEL =>  8 },
#                                         reserved                                                 9
                                          VADC_C0SR0   => { Reg => "TIM1INSEL", Pos => 16, Val => 10, CHSEL => 10 },
#                                         reserved                                                11
#                                         reserved                                                12
                                          CAN_INT15    => { Reg => "TIM1INSEL", Pos => 16, Val => 13, CHSEL => 13 },
                                          TIM1_MUXOUT4 => { Reg => "TIM1INSEL", Pos => 16, Val => 14, CHSEL => 14 },
                                          VADC2_ARBCNT => { Reg => "TIM1INSEL", Pos => 16, Val => 15, CHSEL => 15 },
                                          ARU_ADR      => { Val => 0x00D },
                                        },
                                 CH5 => { 0            => { Reg => "TIM1INSEL", Pos => 20, Val =>  0, CHSEL =>  0 },
                                          P02_5        => { Reg => "TIM1INSEL", Pos => 20, Val =>  1, CHSEL =>  1 },
                                          P10_8        => { Reg => "TIM1INSEL", Pos => 20, Val =>  2, CHSEL =>  2 },
                                          P14_2        => { Reg => "TIM1INSEL", Pos => 20, Val =>  3, CHSEL =>  3 },
                                          P23_0        => { Reg => "TIM1INSEL", Pos => 20, Val =>  4, CHSEL =>  4 },
                                          P32_4        => { Reg => "TIM1INSEL", Pos => 20, Val =>  5, CHSEL =>  5 },
                                          P33_1        => { Reg => "TIM1INSEL", Pos => 20, Val =>  6, CHSEL =>  6 },
                                          P21_7        => { Reg => "TIM1INSEL", Pos => 20, Val =>  7, CHSEL =>  7 },
#                                         reserved                                                 8
#                                         reserved                                                 9
                                          VADC_C1SR0   => { Reg => "TIM1INSEL", Pos => 20, Val => 10, CHSEL => 10 },
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
                                          TIM1_MUXOUT5 => { Reg => "TIM1INSEL", Pos => 20, Val => 14, CHSEL => 14 },
                                          VADC4_ARBCNT => { Reg => "TIM1INSEL", Pos => 20, Val => 15, CHSEL => 15 },
                                          ARU_ADR      => { Val => 0x00E },
                                        },
                                 CH6 => { 0            => { Reg => "TIM1INSEL", Pos => 24, Val =>  0, CHSEL =>  0 },
                                          P02_6        => { Reg => "TIM1INSEL", Pos => 24, Val =>  1, CHSEL =>  1 },
                                          P10_4        => { Reg => "TIM1INSEL", Pos => 24, Val =>  2, CHSEL =>  2 },
                                          P14_3        => { Reg => "TIM1INSEL", Pos => 24, Val =>  3, CHSEL =>  3 },
                                          P23_1        => { Reg => "TIM1INSEL", Pos => 24, Val =>  4, CHSEL =>  4 },
                                          P23_2        => { Reg => "TIM1INSEL", Pos => 24, Val =>  5, CHSEL =>  5 },
                                          P33_2        => { Reg => "TIM1INSEL", Pos => 24, Val =>  6, CHSEL =>  6 },
                                          P20_0        => { Reg => "TIM1INSEL", Pos => 24, Val =>  7, CHSEL =>  7 },
#                                         reserved                                                 8
#                                         reserved                                                 9
                                          VADC_C0SR1   => { Reg => "TIM1INSEL", Pos => 24, Val => 10, CHSEL => 10 },
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
                                          TIM1_MUXOUT6 => { Reg => "TIM1INSEL", Pos => 24, Val => 14, CHSEL => 14 },
                                          VADC6_ARBCNT => { Reg => "TIM1INSEL", Pos => 24, Val => 15, CHSEL => 15 },
                                          ARU_ADR      => { Val => 0x00F },
                                       },
                                 CH7 => { 0            => { Reg => "TIM1INSEL", Pos => 28, Val =>  0, CHSEL =>  0 },
                                          P02_7        => { Reg => "TIM1INSEL", Pos => 28, Val =>  1, CHSEL =>  1 },
                                          P14_4        => { Reg => "TIM1INSEL", Pos => 28, Val =>  2, CHSEL =>  2 },
#                                         reserved                                                 3
                                          P23_3        => { Reg => "TIM1INSEL", Pos => 28, Val =>  4, CHSEL =>  4 },
                                          P23_4        => { Reg => "TIM1INSEL", Pos => 28, Val =>  5, CHSEL =>  5 },
                                          P33_3        => { Reg => "TIM1INSEL", Pos => 28, Val =>  6, CHSEL =>  6 },
#                                         reserved                                                 7
#                                         reserved                                                 8
#                                         reserved                                                 9
                                          VADC_C1SR1   => { Reg => "TIM1INSEL", Pos => 28, Val => 10, CHSEL => 10 },
#                                         reserved                                                11
#                                         reserved                                                12
                                          ERAY_MT      => { Reg => "TIM1INSEL", Pos => 28, Val => 13, CHSEL => 13 },
                                          ERAY_MT0     => { Reg => "TIM1INSEL", Pos => 28, Val => 13, CHSEL => 13 },
                                          TIM1_MUXOUT7 => { Reg => "TIM1INSEL", Pos => 28, Val => 14, CHSEL => 14 },
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x010 },
                                        },
                               },
                     TIM2   => { CH0 => { 0             => { Reg => "TIM2INSEL", Pos =>  0, Val =>  0, CHSEL =>  0 },
                                          P00_0         => { Reg => "TIM2INSEL", Pos =>  0, Val =>  1, CHSEL =>  1 },
                                          P02_8         => { Reg => "TIM2INSEL", Pos =>  0, Val =>  2, CHSEL =>  2 },
                                          P13_3         => { Reg => "TIM2INSEL", Pos =>  0, Val =>  3, CHSEL =>  3 },
                                          P15_5         => { Reg => "TIM2INSEL", Pos =>  0, Val =>  4, CHSEL =>  4 },
                                          P20_12        => { Reg => "TIM2INSEL", Pos =>  0, Val =>  5, CHSEL =>  5 }, # BGA 516
                                          P33_12        => { Reg => "TIM2INSEL", Pos =>  0, Val =>  6, CHSEL =>  6 },
                                          P11_0         => { Reg => "TIM2INSEL", Pos =>  0, Val =>  7, CHSEL =>  7 },
                                          P33_14        => { Reg => "TIM2INSEL", Pos =>  0, Val =>  8, CHSEL =>  8 },
#                                         reserved                                                  9
                                          VADC_C0SR0    => { Reg => "TIM2INSEL", Pos =>  0, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT0  => { Reg => "TIM2INSEL", Pos =>  0, Val => 11, CHSEL => 11 },
                                          VADC1_ARBCNT  => { Reg => "TIM2INSEL", Pos =>  0, Val => 12, CHSEL => 12 },
                                          P31_0         => { Reg => "TIM2INSEL", Pos =>  0, Val => 13, CHSEL => 13 },
#                                         reserved                                                 14
                                          VADC_CBFLOUT0 => { Reg => "TIM2INSEL", Pos =>  0, Val => 15, CHSEL => 15 },
                                          ARU_ADR       => { Val => 0x011 },
                                        },
                                 CH1 => { 0             => { Reg => "TIM2INSEL", Pos =>  4, Val =>  0, CHSEL =>  0 },
                                          P00_1         => { Reg => "TIM2INSEL", Pos =>  4, Val =>  1, CHSEL =>  1 },
                                          P00_2         => { Reg => "TIM2INSEL", Pos =>  4, Val =>  2, CHSEL =>  2 },
                                          P11_2         => { Reg => "TIM2INSEL", Pos =>  4, Val =>  3, CHSEL =>  3 },
                                          P20_13        => { Reg => "TIM2INSEL", Pos =>  4, Val =>  4, CHSEL =>  4 }, # BGA 516
                                          P33_13        => { Reg => "TIM2INSEL", Pos =>  4, Val =>  5, CHSEL =>  5 },
                                          P11_1         => { Reg => "TIM2INSEL", Pos =>  4, Val =>  6, CHSEL =>  6 },
                                          P33_15        => { Reg => "TIM2INSEL", Pos =>  4, Val =>  7, CHSEL =>  7 },
                                          P15_10        => { Reg => "TIM2INSEL", Pos =>  4, Val =>  8, CHSEL =>  8 }, # BGA 516
                                          P31_1         => { Reg => "TIM2INSEL", Pos =>  4, Val =>  9, CHSEL =>  9 },
                                          VADC_C1SR0    => { Reg => "TIM2INSEL", Pos =>  4, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT1  => { Reg => "TIM2INSEL", Pos =>  4, Val => 11, CHSEL => 11 },
                                          VADC3_ARBCNT  => { Reg => "TIM2INSEL", Pos =>  4, Val => 12, CHSEL => 12 },
                                          CAN_INT12     => { Reg => "TIM2INSEL", Pos =>  4, Val => 13, CHSEL => 13 },
#                                         reserved                                                 14
                                          VADC_CBFLOUT1 => { Reg => "TIM2INSEL", Pos =>  4, Val => 15, CHSEL => 15 },
                                          ARU_ADR       => { Val => 0x012 },
                                        },
                                 CH2 => { 0             => { Reg => "TIM2INSEL", Pos =>  8, Val =>  0, CHSEL =>  0 },
                                          P00_3         => { Reg => "TIM2INSEL", Pos =>  8, Val =>  1, CHSEL =>  1 },
                                          P11_3         => { Reg => "TIM2INSEL", Pos =>  8, Val =>  2, CHSEL =>  2 },
                                          P14_8         => { Reg => "TIM2INSEL", Pos =>  8, Val =>  3, CHSEL =>  3 },
                                          P20_14        => { Reg => "TIM2INSEL", Pos =>  8, Val =>  4, CHSEL =>  4 }, # BGA 516
                                          P32_0         => { Reg => "TIM2INSEL", Pos =>  8, Val =>  5, CHSEL =>  5 },
                                          P11_4         => { Reg => "TIM2INSEL", Pos =>  8, Val =>  6, CHSEL =>  6 },
#                                         reserved                                                  7
                                          P15_11        => { Reg => "TIM2INSEL", Pos =>  8, Val =>  8, CHSEL =>  8 }, # BGA 516
                                          P31_2         => { Reg => "TIM2INSEL", Pos =>  8, Val =>  9, CHSEL =>  9 },
                                          VADC_C0SR1    => { Reg => "TIM2INSEL", Pos =>  8, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT2  => { Reg => "TIM2INSEL", Pos =>  8, Val => 11, CHSEL => 11 },
                                          VADC5_ARBCNT  => { Reg => "TIM2INSEL", Pos =>  8, Val => 12, CHSEL => 12 },
                                          CAN_INT13     => { Reg => "TIM2INSEL", Pos =>  8, Val => 13, CHSEL => 13 },
#                                         reserved                    14
                                          VADC_CBFLOUT2 => { Reg => "TIM2INSEL", Pos =>  8, Val => 15, CHSEL => 15 },
                                          ARU_ADR       => { Val => 0x013 },
                                        },
                                 CH3 => { 0             => { Reg => "TIM2INSEL", Pos => 12, Val =>  0, CHSEL =>  0 },
                                          P00_4         => { Reg => "TIM2INSEL", Pos => 12, Val =>  1, CHSEL =>  1 },
                                          P11_6         => { Reg => "TIM2INSEL", Pos => 12, Val =>  2, CHSEL =>  2 },
                                          P14_9         => { Reg => "TIM2INSEL", Pos => 12, Val =>  3, CHSEL =>  3 },
                                          P15_0         => { Reg => "TIM2INSEL", Pos => 12, Val =>  4, CHSEL =>  4 }, # BGA 516
                                          P20_1         => { Reg => "TIM2INSEL", Pos => 12, Val =>  5, CHSEL =>  5 }, # BGA 516
                                          P15_12        => { Reg => "TIM2INSEL", Pos => 12, Val =>  6, CHSEL =>  6 }, # BGA 516
                                          P01_5         => { Reg => "TIM2INSEL", Pos => 12, Val =>  7, CHSEL =>  7 },
                                          P11_5         => { Reg => "TIM2INSEL", Pos => 12, Val =>  8, CHSEL =>  8 },
                                          P34_1         => { Reg => "TIM2INSEL", Pos => 12, Val =>  9, CHSEL =>  9 },
                                          VADC_C1SR1    => { Reg => "TIM2INSEL", Pos => 12, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT3  => { Reg => "TIM2INSEL", Pos => 12, Val => 11, CHSEL => 11 },
                                          VADC7_ARBCNT  => { Reg => "TIM2INSEL", Pos => 12, Val => 12, CHSEL => 12 },
                                          CAN_INT14     => { Reg => "TIM2INSEL", Pos => 12, Val => 13, CHSEL => 13 },
                                          P31_3         => { Reg => "TIM2INSEL", Pos => 12, Val => 14, CHSEL => 14 },
                                          VADC_CBFLOUT3 => { Reg => "TIM2INSEL", Pos => 12, Val => 15, CHSEL => 15 },
                                          ARU_ADR       => { Val => 0x014 },
                                        },
                                 CH4 => { 0             => { Reg => "TIM2INSEL", Pos => 16, Val =>  0, CHSEL =>  0 },
                                          P00_5         => { Reg => "TIM2INSEL", Pos => 16, Val =>  1, CHSEL =>  1 },
                                          P11_9         => { Reg => "TIM2INSEL", Pos => 16, Val =>  2, CHSEL =>  2 },
                                          P14_10        => { Reg => "TIM2INSEL", Pos => 16, Val =>  3, CHSEL =>  3 },
                                          P15_1         => { Reg => "TIM2INSEL", Pos => 16, Val =>  4, CHSEL =>  4 },
                                          P20_3         => { Reg => "TIM2INSEL", Pos => 16, Val =>  5, CHSEL =>  5 }, # BGA 516
                                          P21_0         => { Reg => "TIM2INSEL", Pos => 16, Val =>  6, CHSEL =>  6 },
                                          P11_7         => { Reg => "TIM2INSEL", Pos => 16, Val =>  7, CHSEL =>  7 },
                                          P34_2         => { Reg => "TIM2INSEL", Pos => 16, Val =>  8, CHSEL =>  8 },
                                          P15_13        => { Reg => "TIM2INSEL", Pos => 16, Val =>  9, CHSEL =>  9 }, # BGA 516
                                          VADC_C0SR2    => { Reg => "TIM2INSEL", Pos => 16, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT4  => { Reg => "TIM2INSEL", Pos => 16, Val => 11, CHSEL => 11 },
                                          P31_4         => { Reg => "TIM2INSEL", Pos => 16, Val => 12, CHSEL => 12 },
                                          CAN_INT15     => { Reg => "TIM2INSEL", Pos => 16, Val => 13, CHSEL => 13 },
#                                         reserved                                                 14
                                          VADC_CBFLOUT0 => { Reg => "TIM2INSEL", Pos => 16, Val => 15, CHSEL => 15 },
                                          ARU_ADR       => { Val => 0x015 },
                                        },
                                 CH5 => { 0             => { Reg => "TIM2INSEL", Pos => 20, Val =>  0, CHSEL =>  0 },
                                          P00_6         => { Reg => "TIM2INSEL", Pos => 20, Val =>  1, CHSEL =>  1 },
                                          P11_10        => { Reg => "TIM2INSEL", Pos => 20, Val =>  2, CHSEL =>  2 },
                                          P13_0         => { Reg => "TIM2INSEL", Pos => 20, Val =>  3, CHSEL =>  3 },
                                          P15_2         => { Reg => "TIM2INSEL", Pos => 20, Val =>  4, CHSEL =>  4 },
                                          P20_9         => { Reg => "TIM2INSEL", Pos => 20, Val =>  5, CHSEL =>  5 }, # BGA 516
                                          P21_1         => { Reg => "TIM2INSEL", Pos => 20, Val =>  6, CHSEL =>  6 },
                                          P01_6         => { Reg => "TIM2INSEL", Pos => 20, Val =>  7, CHSEL =>  7 },
                                          P11_8         => { Reg => "TIM2INSEL", Pos => 20, Val =>  8, CHSEL =>  8 },
                                          P34_3         => { Reg => "TIM2INSEL", Pos => 20, Val =>  9, CHSEL =>  9 },
                                          VADC_C1SR2    => { Reg => "TIM2INSEL", Pos => 20, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT5  => { Reg => "TIM2INSEL", Pos => 20, Val => 11, CHSEL => 11 },
#                                         reserved                                                 12
                                          P31_5         => { Reg => "TIM2INSEL", Pos => 20, Val => 13, CHSEL => 13 },
#                                         reserved                                                 14
                                          VADC_CBFLOUT1 => { Reg => "TIM2INSEL", Pos => 20, Val => 15, CHSEL => 15 },
                                          ARU_ADR       => { Val => 0x016 },
                                        },
                                 CH6 => { 0             => { Reg => "TIM2INSEL", Pos => 24, Val =>  0, CHSEL =>  0 },
                                          P00_7         => { Reg => "TIM2INSEL", Pos => 24, Val =>  1, CHSEL =>  1 },
                                          P11_11        => { Reg => "TIM2INSEL", Pos => 24, Val =>  2, CHSEL =>  2 },
                                          P13_1         => { Reg => "TIM2INSEL", Pos => 24, Val =>  3, CHSEL =>  3 },
                                          P15_3         => { Reg => "TIM2INSEL", Pos => 24, Val =>  4, CHSEL =>  4 },
                                          P20_6         => { Reg => "TIM2INSEL", Pos => 24, Val =>  5, CHSEL =>  5 }, # BGA 516
                                          P20_10        => { Reg => "TIM2INSEL", Pos => 24, Val =>  6, CHSEL =>  6 }, # BGA 516
                                          P11_13        => { Reg => "TIM2INSEL", Pos => 24, Val =>  7, CHSEL =>  7 },
                                          P34_4         => { Reg => "TIM2INSEL", Pos => 24, Val =>  8, CHSEL =>  8 },
#                                         reserved                                                  9
                                          VADC_C0SR3    => { Reg => "TIM2INSEL", Pos => 24, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT6  => { Reg => "TIM2INSEL", Pos => 24, Val => 11, CHSEL => 11 },
                                          P31_6         => { Reg => "TIM2INSEL", Pos => 24, Val => 12, CHSEL => 12 },
#                                         reserved                                                 13
#                                         reserved                                                 14
                                          VADC_CBFLOUT2 => { Reg => "TIM2INSEL", Pos => 24, Val => 15, CHSEL => 15 },
                                          ARU_ADR       => { Val => 0x017 },
                                        },
                                 CH7 => { 0             => { Reg => "TIM2INSEL", Pos => 28, Val =>  0, CHSEL =>  0 },
                                          P00_8         => { Reg => "TIM2INSEL", Pos => 28, Val =>  1, CHSEL =>  1 },
                                          P11_12        => { Reg => "TIM2INSEL", Pos => 28, Val =>  2, CHSEL =>  2 },
                                          P13_2         => { Reg => "TIM2INSEL", Pos => 28, Val =>  3, CHSEL =>  3 },
                                          P15_4         => { Reg => "TIM2INSEL", Pos => 28, Val =>  4, CHSEL =>  4 },
                                          P20_7         => { Reg => "TIM2INSEL", Pos => 28, Val =>  5, CHSEL =>  5 }, # BGA 516
                                          P20_11        => { Reg => "TIM2INSEL", Pos => 28, Val =>  6, CHSEL =>  6 }, # BGA 516
                                          P01_7         => { Reg => "TIM2INSEL", Pos => 28, Val =>  7, CHSEL =>  7 },
                                          P11_14        => { Reg => "TIM2INSEL", Pos => 28, Val =>  8, CHSEL =>  8 },
                                          P34_5         => { Reg => "TIM2INSEL", Pos => 28, Val =>  9, CHSEL =>  9 },
                                          VADC_C1SR3    => { Reg => "TIM2INSEL", Pos => 28, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT7  => { Reg => "TIM2INSEL", Pos => 28, Val => 11, CHSEL => 11 },
                                          P13_9         => { Reg => "TIM2INSEL", Pos => 28, Val => 12, CHSEL => 12 },
                                          ERAY_MT       => { Reg => "TIM2INSEL", Pos => 28, Val => 13, CHSEL => 13 },
                                          ERAY_MT0      => { Reg => "TIM2INSEL", Pos => 28, Val => 13, CHSEL => 13 },
                                          P31_7         => { Reg => "TIM2INSEL", Pos => 28, Val => 14, CHSEL => 14 },
                                          VADC_CBFLOUT3 => { Reg => "TIM2INSEL", Pos => 28, Val => 15, CHSEL => 15 },
                                          ARU_ADR       => { Val => 0x018 },
                                        },
                               },
                     TIM3   => { CH0 => { 0            => { Reg => "TIM3INSEL", Pos =>  0, Val =>  0, CHSEL =>  0 },
                                          P00_0        => { Reg => "TIM3INSEL", Pos =>  0, Val =>  1, CHSEL =>  1 },
                                          P02_8        => { Reg => "TIM3INSEL", Pos =>  0, Val =>  2, CHSEL =>  2 },
                                          P13_3        => { Reg => "TIM3INSEL", Pos =>  0, Val =>  3, CHSEL =>  3 },
                                          P15_5        => { Reg => "TIM3INSEL", Pos =>  0, Val =>  4, CHSEL =>  4 },
                                          P20_12       => { Reg => "TIM3INSEL", Pos =>  0, Val =>  5, CHSEL =>  5 }, # BGA 516
                                          P33_12       => { Reg => "TIM3INSEL", Pos =>  0, Val =>  6, CHSEL =>  6 },
                                          P12_0        => { Reg => "TIM3INSEL", Pos =>  0, Val =>  7, CHSEL =>  7 },
                                          P22_4        => { Reg => "TIM3INSEL", Pos =>  0, Val =>  8, CHSEL =>  8 }, # BGA 516
                                          P13_11       => { Reg => "TIM3INSEL", Pos =>  0, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
#                                         reserved                                                11
                                          P25_0        => { Reg => "TIM3INSEL", Pos =>  0, Val => 12, CHSEL => 12 },
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x019 },
                                        },
                                 CH1 => { 0            => { Reg => "TIM3INSEL", Pos =>  4, Val =>  0, CHSEL =>  0 },
                                          P00_1        => { Reg => "TIM3INSEL", Pos =>  4, Val =>  1, CHSEL =>  1 },
                                          P00_2        => { Reg => "TIM3INSEL", Pos =>  4, Val =>  2, CHSEL =>  2 },
                                          P11_2        => { Reg => "TIM3INSEL", Pos =>  4, Val =>  3, CHSEL =>  3 },
                                          P20_13       => { Reg => "TIM3INSEL", Pos =>  4, Val =>  4, CHSEL =>  4 }, # BGA 516
                                          P33_13       => { Reg => "TIM3INSEL", Pos =>  4, Val =>  5, CHSEL =>  5 },
                                          P12_1        => { Reg => "TIM3INSEL", Pos =>  4, Val =>  6, CHSEL =>  6 },
                                          P22_5        => { Reg => "TIM3INSEL", Pos =>  4, Val =>  7, CHSEL =>  7 }, # BGA 516
                                          P13_10       => { Reg => "TIM3INSEL", Pos =>  4, Val =>  8, CHSEL =>  8 },
                                          P14_11       => { Reg => "TIM3INSEL", Pos =>  4, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
                                          P25_1        => { Reg => "TIM3INSEL", Pos =>  4, Val => 11, CHSEL => 11 },
                                          VADC8_ARBCNT => { Reg => "TIM3INSEL", Pos =>  4, Val => 12, CHSEL => 12 },
                                          CAN_INT12    => { Reg => "TIM3INSEL", Pos =>  4, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x01A },
                                        },
                                 CH2 => { 0             => { Reg => "TIM3INSEL", Pos =>  8, Val =>  0, CHSEL =>  0 },
                                          P00_3         => { Reg => "TIM3INSEL", Pos =>  8, Val =>  1, CHSEL =>  1 },
                                          P11_3         => { Reg => "TIM3INSEL", Pos =>  8, Val =>  2, CHSEL =>  2 },
                                          P14_8         => { Reg => "TIM3INSEL", Pos =>  8, Val =>  3, CHSEL =>  3 },
                                          P20_14        => { Reg => "TIM3INSEL", Pos =>  8, Val =>  4, CHSEL =>  4 }, # BGA 516
                                          P32_0         => { Reg => "TIM3INSEL", Pos =>  8, Val =>  5, CHSEL =>  5 },
                                          P22_6         => { Reg => "TIM3INSEL", Pos =>  8, Val =>  6, CHSEL =>  6 }, # BGA 516
                                          P13_14        => { Reg => "TIM3INSEL", Pos =>  8, Val =>  7, CHSEL =>  7 },
                                          P14_14        => { Reg => "TIM3INSEL", Pos =>  8, Val =>  8, CHSEL =>  8 },
                                          P25_2         => { Reg => "TIM3INSEL", Pos =>  8, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                 10
#                                         reserved                                                 11
                                          VADC10_ARBCNT => { Reg => "TIM3INSEL", Pos =>  8, Val => 12, CHSEL => 12 },
                                          CAN_INT13     => { Reg => "TIM3INSEL", Pos =>  8, Val => 13, CHSEL => 13 },
#                                         reserved                                                 14
#                                         reserved                                                 15
                                          ARU_ADR       => { Val => 0x01B },
                                        },
                                 CH3 => { 0            => { Reg => "TIM3INSEL", Pos => 12, Val =>  0, CHSEL =>  0 },
                                          P00_4        => { Reg => "TIM3INSEL", Pos => 12, Val =>  1, CHSEL =>  1 },
                                          P11_6        => { Reg => "TIM3INSEL", Pos => 12, Val =>  2, CHSEL =>  2 },
                                          P14_9        => { Reg => "TIM3INSEL", Pos => 12, Val =>  3, CHSEL =>  3 },
                                          P15_0        => { Reg => "TIM3INSEL", Pos => 12, Val =>  4, CHSEL =>  4 }, # BGA 516
                                          P20_1        => { Reg => "TIM3INSEL", Pos => 12, Val =>  5, CHSEL =>  5 }, # BGA 516
                                          P14_13       => { Reg => "TIM3INSEL", Pos => 12, Val =>  6, CHSEL =>  6 },
                                          P22_7        => { Reg => "TIM3INSEL", Pos => 12, Val =>  7, CHSEL =>  7 }, # BGA 516
                                          P13_4        => { Reg => "TIM3INSEL", Pos => 12, Val =>  8, CHSEL =>  8 },
                                          P25_3        => { Reg => "TIM3INSEL", Pos => 12, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
#                                         reserved                                                11
#                                         reserved                                                12
                                          CAN_INT14    => { Reg => "TIM3INSEL", Pos => 12, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x01C },
                                        },
                                 CH4 => { 0            => { Reg => "TIM3INSEL", Pos => 16, Val =>  0, CHSEL =>  0 },
                                          P00_5        => { Reg => "TIM3INSEL", Pos => 16, Val =>  1, CHSEL =>  1 },
                                          P11_9        => { Reg => "TIM3INSEL", Pos => 16, Val =>  2, CHSEL =>  2 },
                                          P14_10       => { Reg => "TIM3INSEL", Pos => 16, Val =>  3, CHSEL =>  3 },
                                          P15_1        => { Reg => "TIM3INSEL", Pos => 16, Val =>  4, CHSEL =>  4 },
                                          P20_3        => { Reg => "TIM3INSEL", Pos => 16, Val =>  5, CHSEL =>  5 }, # BGA 516
                                          P21_0        => { Reg => "TIM3INSEL", Pos => 16, Val =>  6, CHSEL =>  6 },
                                          P22_8        => { Reg => "TIM3INSEL", Pos => 16, Val =>  7, CHSEL =>  7 }, # BGA 516
                                          P14_12       => { Reg => "TIM3INSEL", Pos => 16, Val =>  8, CHSEL =>  8 },
                                          P13_5        => { Reg => "TIM3INSEL", Pos => 16, Val =>  9, CHSEL =>  9 },
                                          P25_4        => { Reg => "TIM3INSEL", Pos => 16, Val => 10, CHSEL => 10 },
#                                         reserved                                                11
#                                         reserved                                                12
                                          CAN_INT15    => { Reg => "TIM3INSEL", Pos => 16, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x01D },
                                        },
                                 CH5 => { 0            => { Reg => "TIM3INSEL", Pos => 20, Val =>  0, CHSEL =>  0 },
                                          P00_6        => { Reg => "TIM3INSEL", Pos => 20, Val =>  1, CHSEL =>  1 },
                                          P11_10       => { Reg => "TIM3INSEL", Pos => 20, Val =>  2, CHSEL =>  2 },
                                          P13_0        => { Reg => "TIM3INSEL", Pos => 20, Val =>  3, CHSEL =>  3 },
                                          P15_2        => { Reg => "TIM3INSEL", Pos => 20, Val =>  4, CHSEL =>  4 },
                                          P20_9        => { Reg => "TIM3INSEL", Pos => 20, Val =>  5, CHSEL =>  5 }, # BGA 516
                                          P21_1        => { Reg => "TIM3INSEL", Pos => 20, Val =>  6, CHSEL =>  6 },
                                          P22_9        => { Reg => "TIM3INSEL", Pos => 20, Val =>  7, CHSEL =>  7 }, # BGA 516
                                          P32_5        => { Reg => "TIM3INSEL", Pos => 20, Val =>  8, CHSEL =>  8 },
                                          P13_13       => { Reg => "TIM3INSEL", Pos => 20, Val =>  9, CHSEL =>  9 }, # BGA 516
                                          P13_6        => { Reg => "TIM3INSEL", Pos => 20, Val => 10, CHSEL => 10 },
                                          P25_5        => { Reg => "TIM3INSEL", Pos => 20, Val => 11, CHSEL => 11 },
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x01E },
                                        },
                                 CH6 => { 0            => { Reg => "TIM3INSEL", Pos => 24, Val =>  0, CHSEL =>  0 },
                                          P00_7        => { Reg => "TIM3INSEL", Pos => 24, Val =>  1, CHSEL =>  1 },
                                          P11_11       => { Reg => "TIM3INSEL", Pos => 24, Val =>  2, CHSEL =>  2 },
                                          P13_1        => { Reg => "TIM3INSEL", Pos => 24, Val =>  3, CHSEL =>  3 },
                                          P15_3        => { Reg => "TIM3INSEL", Pos => 24, Val =>  4, CHSEL =>  4 },
                                          P20_6        => { Reg => "TIM3INSEL", Pos => 24, Val =>  5, CHSEL =>  5 }, # BGA 516
                                          P20_10       => { Reg => "TIM3INSEL", Pos => 24, Val =>  6, CHSEL =>  6 },
                                          P22_12       => { Reg => "TIM3INSEL", Pos => 24, Val =>  7, CHSEL =>  7 }, # BGA 516
                                          P32_6        => { Reg => "TIM3INSEL", Pos => 24, Val =>  8, CHSEL =>  8 },
                                          P14_15       => { Reg => "TIM3INSEL", Pos => 24, Val =>  9, CHSEL =>  9 },
                                          P13_7        => { Reg => "TIM3INSEL", Pos => 24, Val => 10, CHSEL => 10 },
                                          P26_0        => { Reg => "TIM3INSEL", Pos => 24, Val => 11, CHSEL => 11 },
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x01F },
                                        },
                                 CH7 => { 0            => { Reg => "TIM3INSEL", Pos => 28, Val =>  0, CHSEL =>  0 },
                                          P00_8        => { Reg => "TIM3INSEL", Pos => 28, Val =>  1, CHSEL =>  1 },
                                          P11_12       => { Reg => "TIM3INSEL", Pos => 28, Val =>  2, CHSEL =>  2 },
                                          P13_2        => { Reg => "TIM3INSEL", Pos => 28, Val =>  3, CHSEL =>  3 },
                                          P15_4        => { Reg => "TIM3INSEL", Pos => 28, Val =>  4, CHSEL =>  4 },
                                          P20_7        => { Reg => "TIM3INSEL", Pos => 28, Val =>  5, CHSEL =>  5 }, # BGA 516
                                          P20_11       => { Reg => "TIM3INSEL", Pos => 28, Val =>  6, CHSEL =>  6 }, # BGA 516
                                          P22_11       => { Reg => "TIM3INSEL", Pos => 28, Val =>  7, CHSEL =>  7 }, # BGA 516
                                          P32_7        => { Reg => "TIM3INSEL", Pos => 28, Val =>  8, CHSEL =>  8 },
                                          P13_15       => { Reg => "TIM3INSEL", Pos => 28, Val =>  9, CHSEL =>  9 }, # BGA 516
                                          P25_7        => { Reg => "TIM3INSEL", Pos => 28, Val => 10, CHSEL => 10 },
#                                         reserved                                                11
#                                         reserved                                                12
                                          ERAY_MT0     => { Reg => "TIM3INSEL", Pos => 28, Val => 13, CHSEL => 13 }, # seems a typo in Dev3 UM V1.2 2012-10
                                          ERAY_MT      => { Reg => "TIM3INSEL", Pos => 28, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x020 },
                                        },
                               },
                     TIM4   => { CH0 => { 0            => { Reg => "TIM4INSEL", Pos =>  0, Val =>  0, CHSEL =>  0 },
                                          P00_13       => { Reg => "TIM4INSEL", Pos =>  0, Val =>  1, CHSEL =>  1 },
                                          P01_12       => { Reg => "TIM4INSEL", Pos =>  0, Val =>  2, CHSEL =>  2 },
                                          P02_12       => { Reg => "TIM4INSEL", Pos =>  0, Val =>  3, CHSEL =>  3 },
                                          P11_0        => { Reg => "TIM4INSEL", Pos =>  0, Val =>  4, CHSEL =>  4 },
                                          P12_0        => { Reg => "TIM4INSEL", Pos =>  0, Val =>  5, CHSEL =>  5 },
                                          P13_12       => { Reg => "TIM4INSEL", Pos =>  0, Val =>  6, CHSEL =>  6 },
#                                         reserved                                                 7
                                          P24_0        => { Reg => "TIM4INSEL", Pos =>  0, Val =>  8, CHSEL =>  8 },
                                          P25_8        => { Reg => "TIM4INSEL", Pos =>  0, Val =>  9, CHSEL =>  9 },
                                          P30_0        => { Reg => "TIM4INSEL", Pos =>  0, Val => 10, CHSEL => 10 },
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x021 },
                                        },
                                 CH1 => { 0            => { Reg => "TIM4INSEL", Pos =>  4, Val =>  0, CHSEL =>  0 },
                                          P00_15       => { Reg => "TIM4INSEL", Pos =>  4, Val =>  1, CHSEL =>  1 },
                                          P01_1        => { Reg => "TIM4INSEL", Pos =>  4, Val =>  2, CHSEL =>  2 },
                                          P02_15       => { Reg => "TIM4INSEL", Pos =>  4, Val =>  3, CHSEL =>  3 },
                                          P10_9        => { Reg => "TIM4INSEL", Pos =>  4, Val =>  4, CHSEL =>  4 },
                                          P11_1        => { Reg => "TIM4INSEL", Pos =>  4, Val =>  5, CHSEL =>  5 },
                                          P12_1        => { Reg => "TIM4INSEL", Pos =>  4, Val =>  6, CHSEL =>  6 },
                                          P15_10       => { Reg => "TIM4INSEL", Pos =>  4, Val =>  7, CHSEL =>  7 }, # BGA 516
                                          P24_1        => { Reg => "TIM4INSEL", Pos =>  4, Val =>  8, CHSEL =>  8 },
                                          P25_9        => { Reg => "TIM4INSEL", Pos =>  4, Val =>  9, CHSEL =>  9 },
                                          P30_1        => { Reg => "TIM4INSEL", Pos =>  4, Val => 10, CHSEL => 10 },
#                                         reserved                                                11
                                          VADC9_ARBCNT => { Reg => "TIM4INSEL", Pos =>  4, Val => 12, CHSEL => 12 },
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x022 },
                                        },
                                 CH2 => { 0            => { Reg => "TIM4INSEL", Pos =>  8, Val =>  0, CHSEL =>  0 },
                                          P01_9        => { Reg => "TIM4INSEL", Pos =>  8, Val =>  1, CHSEL =>  1 },
                                          P02_9        => { Reg => "TIM4INSEL", Pos =>  8, Val =>  2, CHSEL =>  2 },
                                          P02_13       => { Reg => "TIM4INSEL", Pos =>  8, Val =>  3, CHSEL =>  3 },
                                          P10_10       => { Reg => "TIM4INSEL", Pos =>  8, Val =>  4, CHSEL =>  4 },
                                          P11_4        => { Reg => "TIM4INSEL", Pos =>  8, Val =>  5, CHSEL =>  5 },
                                          P15_11       => { Reg => "TIM4INSEL", Pos =>  8, Val =>  6, CHSEL =>  6 }, # BGA 516
                                          P23_6        => { Reg => "TIM4INSEL", Pos =>  8, Val =>  7, CHSEL =>  7 },
                                          P24_2        => { Reg => "TIM4INSEL", Pos =>  8, Val =>  8, CHSEL =>  8 },
                                          P25_10       => { Reg => "TIM4INSEL", Pos =>  8, Val =>  9, CHSEL =>  9 },
                                          P30_2        => { Reg => "TIM4INSEL", Pos =>  8, Val => 10, CHSEL => 10 },
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x023 },
                                        },
                                 CH3 => { 0            => { Reg => "TIM4INSEL", Pos => 12, Val =>  0, CHSEL =>  0 },
                                          P01_13       => { Reg => "TIM4INSEL", Pos => 12, Val =>  1, CHSEL =>  1 },
                                          P02_10       => { Reg => "TIM4INSEL", Pos => 12, Val =>  2, CHSEL =>  2 },
                                          P02_14       => { Reg => "TIM4INSEL", Pos => 12, Val =>  3, CHSEL =>  3 },
                                          P10_14       => { Reg => "TIM4INSEL", Pos => 12, Val =>  4, CHSEL =>  4 },
                                          P11_5        => { Reg => "TIM4INSEL", Pos => 12, Val =>  5, CHSEL =>  5 },
                                          P15_12       => { Reg => "TIM4INSEL", Pos => 12, Val =>  6, CHSEL =>  6 }, # BGA 516
                                          P23_7        => { Reg => "TIM4INSEL", Pos => 12, Val =>  7, CHSEL =>  7 }, # BGA 516
                                          P24_3        => { Reg => "TIM4INSEL", Pos => 12, Val =>  8, CHSEL =>  8 },
                                          P25_11       => { Reg => "TIM4INSEL", Pos => 12, Val =>  9, CHSEL =>  9 },
                                          P30_3        => { Reg => "TIM4INSEL", Pos => 12, Val => 10, CHSEL => 10 },
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x024 },
                                        },
                                 CH4 => { 0            => { Reg => "TIM4INSEL", Pos => 16, Val =>  0, CHSEL =>  0 },
                                          P01_0        => { Reg => "TIM4INSEL", Pos => 16, Val =>  1, CHSEL =>  1 },
                                          P01_8        => { Reg => "TIM4INSEL", Pos => 16, Val =>  2, CHSEL =>  2 },
                                          P02_11       => { Reg => "TIM4INSEL", Pos => 16, Val =>  3, CHSEL =>  3 },
                                          P10_13       => { Reg => "TIM4INSEL", Pos => 16, Val =>  4, CHSEL =>  4 },
                                          P11_7        => { Reg => "TIM4INSEL", Pos => 16, Val =>  5, CHSEL =>  5 },
                                          P15_13       => { Reg => "TIM4INSEL", Pos => 16, Val =>  6, CHSEL =>  6 }, # BGA 516
                                          P24_4        => { Reg => "TIM4INSEL", Pos => 16, Val =>  7, CHSEL =>  7 },
                                          P25_12       => { Reg => "TIM4INSEL", Pos => 16, Val =>  8, CHSEL =>  8 },
                                          P30_4        => { Reg => "TIM4INSEL", Pos => 16, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x025 },
                                        },
                                 CH5 => { 0            => { Reg => "TIM4INSEL", Pos => 20, Val =>  0, CHSEL =>  0 },
                                          P01_2        => { Reg => "TIM4INSEL", Pos => 20, Val =>  1, CHSEL =>  1 },
                                          P01_3        => { Reg => "TIM4INSEL", Pos => 20, Val =>  2, CHSEL =>  2 },
                                          P01_10       => { Reg => "TIM4INSEL", Pos => 20, Val =>  3, CHSEL =>  3 },
                                          P10_11       => { Reg => "TIM4INSEL", Pos => 20, Val =>  4, CHSEL =>  4 },
                                          P11_8        => { Reg => "TIM4INSEL", Pos => 20, Val =>  5, CHSEL =>  5 },
                                          P15_14       => { Reg => "TIM4INSEL", Pos => 20, Val =>  6, CHSEL =>  6 }, # BGA 516
                                          P24_5        => { Reg => "TIM4INSEL", Pos => 20, Val =>  7, CHSEL =>  7 },
                                          P25_13       => { Reg => "TIM4INSEL", Pos => 20, Val =>  8, CHSEL =>  8 },
                                          P30_5        => { Reg => "TIM4INSEL", Pos => 20, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x026 },
                                        },
                                 CH6 => { 0            => { Reg => "TIM4INSEL", Pos => 24, Val =>  0, CHSEL =>  0 },
                                          P01_15       => { Reg => "TIM4INSEL", Pos => 24, Val =>  1, CHSEL =>  1 },
                                          P01_4        => { Reg => "TIM4INSEL", Pos => 24, Val =>  2, CHSEL =>  2 },
                                          P01_14       => { Reg => "TIM4INSEL", Pos => 24, Val =>  3, CHSEL =>  3 },
                                          P10_15       => { Reg => "TIM4INSEL", Pos => 24, Val =>  4, CHSEL =>  4 },
                                          P11_13       => { Reg => "TIM4INSEL", Pos => 24, Val =>  5, CHSEL =>  5 },
                                          P15_15       => { Reg => "TIM4INSEL", Pos => 24, Val =>  6, CHSEL =>  6 }, # BGA 516
                                          P24_6        => { Reg => "TIM4INSEL", Pos => 24, Val =>  7, CHSEL =>  7 },
                                          P25_14       => { Reg => "TIM4INSEL", Pos => 24, Val =>  8, CHSEL =>  8 },
                                          P30_6        => { Reg => "TIM4INSEL", Pos => 24, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x027 },
                                        },
                                 CH7 => { 0            => { Reg => "TIM4INSEL", Pos => 28, Val =>  0, CHSEL =>  0 },
                                          P00_14       => { Reg => "TIM4INSEL", Pos => 28, Val =>  1, CHSEL =>  1 },
                                          P01_11       => { Reg => "TIM4INSEL", Pos => 28, Val =>  2, CHSEL =>  2 },
#                                         reserved                                                 3
                                          P11_14       => { Reg => "TIM4INSEL", Pos => 28, Val =>  4, CHSEL =>  4 },
                                          P11_15       => { Reg => "TIM4INSEL", Pos => 28, Val =>  5, CHSEL =>  5 },
                                          P13_9        => { Reg => "TIM4INSEL", Pos => 28, Val =>  6, CHSEL =>  6 },
                                          P24_7        => { Reg => "TIM4INSEL", Pos => 28, Val =>  7, CHSEL =>  7 },
                                          P25_15       => { Reg => "TIM4INSEL", Pos => 28, Val =>  8, CHSEL =>  8 },
                                          P30_7        => { Reg => "TIM4INSEL", Pos => 28, Val =>  9, CHSEL =>  9 },
                                          P02_11       => { Reg => "TIM4INSEL", Pos => 28, Val => 10, CHSEL => 10 },
#                                         reserved                                                11
#                                         reserved                                                12
                                          ERAY_MT1     => { Reg => "TIM4INSEL", Pos => 28, Val => 13, CHSEL => 13 },
                                          ERAY_MT      => { Reg => "TIM4INSEL", Pos => 28, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x028 },
                                        },
                               },
                     TIM5   => { CH0 => { 0            => { Reg => "TIM5INSEL", Pos =>  0, Val =>  0, CHSEL =>  0 },
                                          P00_13       => { Reg => "TIM5INSEL", Pos =>  0, Val =>  1, CHSEL =>  1 },
                                          P01_12       => { Reg => "TIM5INSEL", Pos =>  0, Val =>  2, CHSEL =>  2 },
                                          P02_12       => { Reg => "TIM5INSEL", Pos =>  0, Val =>  3, CHSEL =>  3 },
#                                         reserved                                                 4
                                          P24_8        => { Reg => "TIM5INSEL", Pos =>  0, Val =>  5, CHSEL =>  5 },
                                          P30_8        => { Reg => "TIM5INSEL", Pos =>  0, Val =>  6, CHSEL =>  6 },
                                          P31_8        => { Reg => "TIM5INSEL", Pos =>  0, Val =>  7, CHSEL =>  7 },
                                          P33_14       => { Reg => "TIM5INSEL", Pos =>  0, Val =>  8, CHSEL =>  8 },
                                          P13_11       => { Reg => "TIM5INSEL", Pos =>  0, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x021 },
                                        },
                                 CH1 => { 0            => { Reg => "TIM5INSEL", Pos =>  4, Val =>  0, CHSEL =>  0 },
                                          P00_15       => { Reg => "TIM5INSEL", Pos =>  4, Val =>  1, CHSEL =>  1 },
                                          P01_1        => { Reg => "TIM5INSEL", Pos =>  4, Val =>  2, CHSEL =>  2 },
                                          P02_15       => { Reg => "TIM5INSEL", Pos =>  4, Val =>  3, CHSEL =>  3 },
                                          P14_11       => { Reg => "TIM5INSEL", Pos =>  4, Val =>  4, CHSEL =>  4 },
                                          P13_10       => { Reg => "TIM5INSEL", Pos =>  4, Val =>  5, CHSEL =>  5 },
                                          P24_9        => { Reg => "TIM5INSEL", Pos =>  4, Val =>  6, CHSEL =>  6 },
                                          P30_9        => { Reg => "TIM5INSEL", Pos =>  4, Val =>  7, CHSEL =>  7 },
                                          P31_9        => { Reg => "TIM5INSEL", Pos =>  4, Val =>  8, CHSEL =>  8 },
                                          P33_15       => { Reg => "TIM5INSEL", Pos =>  4, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x022 },
                                        },
                                 CH2 => { 0            => { Reg => "TIM5INSEL", Pos =>  8, Val =>  0, CHSEL =>  0 },
                                          P01_9        => { Reg => "TIM5INSEL", Pos =>  8, Val =>  1, CHSEL =>  1 },
                                          P02_13       => { Reg => "TIM5INSEL", Pos =>  8, Val =>  2, CHSEL =>  2 },
                                          P14_14       => { Reg => "TIM5INSEL", Pos =>  8, Val =>  3, CHSEL =>  3 },
                                          P13_14       => { Reg => "TIM5INSEL", Pos =>  8, Val =>  4, CHSEL =>  4 },
                                          P24_10       => { Reg => "TIM5INSEL", Pos =>  8, Val =>  5, CHSEL =>  5 },
                                          P30_10       => { Reg => "TIM5INSEL", Pos =>  8, Val =>  6, CHSEL =>  6 },
                                          P31_10       => { Reg => "TIM5INSEL", Pos =>  8, Val =>  7, CHSEL =>  7 },
#                                         reserved                                                 8
#                                         reserved                                                 9
#                                         reserved                                                10
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x023 },
                                        },
                                 CH3 => { 0            => { Reg => "TIM5INSEL", Pos => 12, Val =>  0, CHSEL =>  0 },
                                          P01_13       => { Reg => "TIM5INSEL", Pos => 12, Val =>  1, CHSEL =>  1 },
                                          P01_5        => { Reg => "TIM5INSEL", Pos => 12, Val =>  2, CHSEL =>  2 },
                                          P02_14       => { Reg => "TIM5INSEL", Pos => 12, Val =>  3, CHSEL =>  3 },
                                          P13_4        => { Reg => "TIM5INSEL", Pos => 12, Val =>  4, CHSEL =>  4 },
                                          P14_13       => { Reg => "TIM5INSEL", Pos => 12, Val =>  5, CHSEL =>  5 },
                                          P24_11       => { Reg => "TIM5INSEL", Pos => 12, Val =>  6, CHSEL =>  6 },
                                          P30_11       => { Reg => "TIM5INSEL", Pos => 12, Val =>  7, CHSEL =>  7 },
                                          P31_11       => { Reg => "TIM5INSEL", Pos => 12, Val =>  8, CHSEL =>  8 },
                                          P34_1        => { Reg => "TIM5INSEL", Pos => 12, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x024 },
                                        },
                                 CH4 => { 0            => { Reg => "TIM5INSEL", Pos => 16, Val =>  0, CHSEL =>  0 },
                                          P01_0        => { Reg => "TIM5INSEL", Pos => 16, Val =>  1, CHSEL =>  1 },
                                          P01_8        => { Reg => "TIM5INSEL", Pos => 16, Val =>  2, CHSEL =>  2 },
#                                         reserved                                                 3
                                          P13_5        => { Reg => "TIM5INSEL", Pos => 16, Val =>  4, CHSEL =>  4 },
                                          P14_12       => { Reg => "TIM5INSEL", Pos => 16, Val =>  5, CHSEL =>  5 },
                                          P24_12       => { Reg => "TIM5INSEL", Pos => 16, Val =>  6, CHSEL =>  6 },
                                          P30_12       => { Reg => "TIM5INSEL", Pos => 16, Val =>  7, CHSEL =>  7 },
                                          P31_12       => { Reg => "TIM5INSEL", Pos => 16, Val =>  8, CHSEL =>  8 },
                                          P34_2        => { Reg => "TIM5INSEL", Pos => 16, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x025 },
                                        },
                                 CH5 => { 0            => { Reg => "TIM5INSEL", Pos => 20, Val =>  0, CHSEL =>  0 },
                                          P01_2        => { Reg => "TIM5INSEL", Pos => 20, Val =>  1, CHSEL =>  1 },
                                          P01_10       => { Reg => "TIM5INSEL", Pos => 20, Val =>  2, CHSEL =>  2 },
                                          P01_6        => { Reg => "TIM5INSEL", Pos => 20, Val =>  3, CHSEL =>  3 },
                                          P13_6        => { Reg => "TIM5INSEL", Pos => 20, Val =>  4, CHSEL =>  4 },
                                          P13_13       => { Reg => "TIM5INSEL", Pos => 20, Val =>  5, CHSEL =>  5 }, # BGA 516
                                          P24_13       => { Reg => "TIM5INSEL", Pos => 20, Val =>  6, CHSEL =>  6 },
                                          P30_13       => { Reg => "TIM5INSEL", Pos => 20, Val =>  7, CHSEL =>  7 },
                                          P31_13       => { Reg => "TIM5INSEL", Pos => 20, Val =>  8, CHSEL =>  8 },
                                          P32_5        => { Reg => "TIM5INSEL", Pos => 20, Val =>  9, CHSEL =>  9 },
                                          P34_3        => { Reg => "TIM5INSEL", Pos => 20, Val => 10, CHSEL => 10 },
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x026 },
                                        },
                                 CH6 => { 0            => { Reg => "TIM5INSEL", Pos => 24, Val =>  0, CHSEL =>  0 },
                                          P01_15       => { Reg => "TIM5INSEL", Pos => 24, Val =>  1, CHSEL =>  1 },
                                          P01_6        => { Reg => "TIM5INSEL", Pos => 24, Val =>  2, CHSEL =>  2 },
                                          P01_14       => { Reg => "TIM5INSEL", Pos => 24, Val =>  3, CHSEL =>  3 },
                                          P13_7        => { Reg => "TIM5INSEL", Pos => 24, Val =>  4, CHSEL =>  4 },
                                          P14_15       => { Reg => "TIM5INSEL", Pos => 24, Val =>  5, CHSEL =>  5 },
                                          P24_14       => { Reg => "TIM5INSEL", Pos => 24, Val =>  6, CHSEL =>  6 },
                                          P30_14       => { Reg => "TIM5INSEL", Pos => 24, Val =>  7, CHSEL =>  7 },
                                          P31_14       => { Reg => "TIM5INSEL", Pos => 24, Val =>  8, CHSEL =>  8 },
                                          P32_6        => { Reg => "TIM5INSEL", Pos => 24, Val =>  9, CHSEL =>  9 },
                                          P34_4        => { Reg => "TIM5INSEL", Pos => 24, Val => 10, CHSEL => 10 },
#                                         reserved                                                11
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x027 },
                                        },
                                 CH7 => { 0            => { Reg => "TIM5INSEL", Pos => 28, Val =>  0, CHSEL =>  0 },
                                          P00_14       => { Reg => "TIM5INSEL", Pos => 28, Val =>  1, CHSEL =>  1 },
                                          P01_7        => { Reg => "TIM5INSEL", Pos => 28, Val =>  2, CHSEL =>  2 },
                                          P01_11       => { Reg => "TIM5INSEL", Pos => 28, Val =>  3, CHSEL =>  3 },
                                          P13_15       => { Reg => "TIM5INSEL", Pos => 28, Val =>  4, CHSEL =>  4 }, # BGA 516
                                          P24_15       => { Reg => "TIM5INSEL", Pos => 28, Val =>  5, CHSEL =>  5 },
                                          P30_15       => { Reg => "TIM5INSEL", Pos => 28, Val =>  6, CHSEL =>  6 },
                                          P31_15       => { Reg => "TIM5INSEL", Pos => 28, Val =>  7, CHSEL =>  7 },
                                          P32_7        => { Reg => "TIM5INSEL", Pos => 28, Val =>  8, CHSEL =>  8 },
                                          P34_5        => { Reg => "TIM5INSEL", Pos => 28, Val =>  9, CHSEL =>  9 },
#                                         reserved                                                10
#                                         reserved                                                11
#                                         reserved                                                12
                                          ERAY_MT1     => { Reg => "TIM5INSEL", Pos => 28, Val => 13, CHSEL => 13 },
                                          ERAY_MT      => { Reg => "TIM5INSEL", Pos => 28, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x028 },
                                        },
                               },
              );
  # adjust $locConnection_s, add leading '0' to pin
#print "1: $locConnection_s --> ";
  $locConnection_s =~ s/P(ORT_)?(\d+)_0?(\d+)/P$2_$3/;
#print "$locConnection_s\n";

  # prepare DSADC connections, these connections are routed through an additional input MUX
  if ( $locConnection_s =~ m/DSADC/ )
  {
    # create new input string
    $locConnection_s = "${locModule_s}_MUXOUT".rba_Gtm_Lib::GetNum($locChannel_s);
  }
  # get data
  if ( exists($xGetTimChsel_h{$locModule_s}{$locChannel_s}{$locConnection_s}{Val}) )
  {
    %dataInp_h = %{$xGetTimChsel_h{$locModule_s}{$locChannel_s}{$locConnection_s}};
  }
  return %dataInp_h;
}



####################################################################################################
# InitNumCheckHash()
#
# Initialise global GTM num-check hash. This hash is used to determine various specific
# numbers like numbers of TIM channels per TIm module etc.
#
# \retval  Device 3 GTM number check hash
####################################################################################################
sub InitNumCheckHash ($)
{
  my $xPbVar_pa = $_[0];
  my %xGtmNumCheck_h;

  $xGtmNumCheck_h{GTM}{Rvsn}       =        105;            # GTM revision 1.5.5 for Dev4 B
  $xGtmNumCheck_h{GTM}{Address}    = 0xF0100000;            # GTM base address
  $xGtmNumCheck_h{TIM}{Modules}    =          6;            # number of TIM modules 0 .. 5
  $xGtmNumCheck_h{TIM}{Channels}   =          8;            # number of TIM channels per TIM module
  $xGtmNumCheck_h{TOM}{Modules}    =          5;            # number of TOM modules
  $xGtmNumCheck_h{TOM}{Channels}   =         16;            # number of TOM channels per TOM module
  $xGtmNumCheck_h{ATOM}{Modules}   =          9;            # number of ATOM modules
  $xGtmNumCheck_h{ATOM}{Channels}  =          8;            # number of ATOM channels per ATOM module
  $xGtmNumCheck_h{MCS}{Modules}    =          6;            # number of MCS sequencers
  $xGtmNumCheck_h{MCS}{Channels}   =          8;            # number of channels per sequencer
  $xGtmNumCheck_h{TBU}{Modules}    =          3;            # number of TBU modules
  $xGtmNumCheck_h{BRC}{Modules}    =          1;            # number of BRC modules
  $xGtmNumCheck_h{BRC}{Channels}   =         12;            # number of BRC source channels
  $xGtmNumCheck_h{BRC}{Outputs}    =         22;            # number of BRC output/destination channels
  $xGtmNumCheck_h{FIFO}{Modules}   =          2;            # number of FIFO modules
  $xGtmNumCheck_h{FIFO}{Channels}  =          8;            # number of FIFO channels per module
  $xGtmNumCheck_h{FIFO}{Mem}       =       1024;            # number of entries per FIFO module
  $xGtmNumCheck_h{EXTCLK}{Outputs} =          3;            # number of EXTCLK outputs
  $xGtmNumCheck_h{SPE}{Modules}    =          4;            # number of SPE modules
  $xGtmNumCheck_h{Num}{Msc}        =          3;            # number of connected MSC buses
  $xGtmNumCheck_h{Num}{MscSet}     =          6;            # number of MSC connection nodes (SETs)
  $xGtmNumCheck_h{Num}{TOutSel}    =         17;            # number of Port output registers
  $xGtmNumCheck_h{ARU}{RttFactor}  =        113;            # ARU round trip time factor
  $xGtmNumCheck_h{Num}{Pb}         = scalar @{$xPbVar_pa};  # number of Pb variants
  @{$xGtmNumCheck_h{Pb}{Vars}}     = @{$xPbVar_pa};         # array of Pb variant names

  return %xGtmNumCheck_h;
}


sub InitConfigurationHashes
{
  my %Tim_h;

  $Tim_h{TIM0}{CH0}{CTRL}   = 0;
  $Tim_h{TIM0}{CH0}{FLT_RE} = 0;
  $Tim_h{TIM0}{CH0}{FLT_FE} = 0;
  $Tim_h{TIM0}{CH0}{TDU}    = 0;

}

####################################################################################################
# InitFifoRegsHash()
#
# Initialise global GPTA FIFO register hash. This hash is pre-filled with all FIFO registers
# containing 0x0 default values.
#
# \retval  TC1793 GPTA FIFO register hash
####################################################################################################
sub InitOutConnHash ()
{
  my %xFifoRegs_h;
  # pre-fill hash with FIFO registers common for all machine types
  $xFifoRegs_h{Regs}{ADCTRIG0OUT0}  = 0x0;
  $xFifoRegs_h{Regs}{ADCTRIG1OUT0}  = 0x0;
  $xFifoRegs_h{Regs}{ADCTRIG0OUT1}  = 0x0;
  $xFifoRegs_h{Regs}{ADCTRIG1OUT1}  = 0x0;
  $xFifoRegs_h{Regs}{DSADCOUTSEL00} = 0x0;
  $xFifoRegs_h{Regs}{DSADCOUTSEL10} = 0x0;
  $xFifoRegs_h{Regs}{DSADCOUTSEL01} = 0x0;
  $xFifoRegs_h{Regs}{DSADCOUTSEL11} = 0x0;
  $xFifoRegs_h{Regs}{MSC0INLCON}    = 0x0;
  $xFifoRegs_h{Regs}{MSC0INHCON}    = 0x0;
  $xFifoRegs_h{Regs}{MSC1INLCON}    = 0x0;
  $xFifoRegs_h{Regs}{MSC1INHCON}    = 0x0;
  $xFifoRegs_h{Regs}{MSC2INLCON}    = 0x0;
  $xFifoRegs_h{Regs}{MSC2INHCON}    = 0x0;
#  $xFifoRegs_h{Num}{Msc}            = 3;           # number of MSC buses
  $xFifoRegs_h{Regs}{MSCSET1CON0}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET1CON1}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET1CON2}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET1CON3}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET2CON0}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET2CON1}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET2CON2}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET2CON3}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET3CON0}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET3CON1}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET3CON2}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET3CON3}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET4CON0}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET4CON1}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET4CON2}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET4CON3}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET5CON0}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET5CON1}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET5CON2}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET5CON3}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET6CON0}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET6CON1}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET6CON2}   = 0x0;
  $xFifoRegs_h{Regs}{MSCSET6CON3}   = 0x0;
#  $xFifoRegs_h{Num}{MscSet}         = 6;           # number of MSCSET blocks
  $xFifoRegs_h{Regs}{PSI5OUTSEL0}   = 0x0;
  $xFifoRegs_h{Regs}{PSI5SOUTSEL}   = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL0}      = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL1}      = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL2}      = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL3}      = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL4}      = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL5}      = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL6}      = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL7}      = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL8}      = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL9}      = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL10}     = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL11}     = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL12}     = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL13}     = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL14}     = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL15}     = 0x0;
  $xFifoRegs_h{Regs}{TOUTSEL16}     = 0x0;
#  $xFifoRegs_h{Num}{TOutSel}        = 15;          # number of TOUTSEL registers
  $xFifoRegs_h{Regs}{TTCANOUTSEL}   = 0x0;

  return %xFifoRegs_h;
}

# returns SELx bitfield contents for MSCSETaCONb register initialisation
sub GetSetInputSel ($$)
{
  my $xSetNr_s  = uc($_[0]);         # SET1, SET2, ...
  my $xSource_S = uc($_[1]);         # like TOM2_CH14
  my $xSelVal_s = undef;
  my %xSetSelOffs_h;
  my $xModule_s;
  my $xChan_s;

  $xSource_S =~ m/^(\D+\d)_CH(\d+)$/;
  $xModule_s = $1;
  $xChan_s   = $2;

#  print "GetSetInputSel: $xSource_S: $xModule_s, $xChan_s ($xSetNr_s)\n";

  %xSetSelOffs_h = ( SET1 => { TOM0  => 0,
                               TOM1  => 'none',
                               TOM2  => 'none',
                               TOM3  => 'none',
                               ATOM0 => 16,
                               ATOM1 => 'none',
                               ATOM2 => 24,
                               ATOM3 => 'none',
                               ATOM4 => 'none',
                               ATOM5 => 'none',
                               ATOM6 => 'none',
                               ATOM7 => 'none',
                               ATOM8 => 'none'  },
                     SET2 => { TOM0  => 'none',
                               TOM1  => 0,
                               TOM2  => 'none',
                               TOM3  => 'none',
                               ATOM0 => 'none',
                               ATOM1 => 16,
                               ATOM2 => 'none',
                               ATOM3 => 24,
                               ATOM4 => 'none',
                               ATOM5 => 'none',
                               ATOM6 => 'none',
                               ATOM7 => 'none',
                               ATOM8 => 'none'  },
                     SET3 => { TOM0  => 'none',
                               TOM1  => 'none',
                               TOM2  => 0,
                               TOM3  => 'none',
                               ATOM0 => 'none',
                               ATOM1 => 'none',
                               ATOM2 => 'none',
                               ATOM3 => 24,
                               ATOM4 => 16,
                               ATOM5 => 'none',
                               ATOM6 => 'none',
                               ATOM7 => 'none',
                               ATOM8 => 'none'  },
                     SET4 => { TOM0  => 'none',
                               TOM1  => 'none',
                               TOM2  => 'none',
                               TOM3  => 'none',
                               ATOM0 =>  0,
                               ATOM1 =>  8,
                               ATOM2 => 16,
                               ATOM3 => 'none',
                               ATOM4 => 'none',
                               ATOM5 => 24,
                               ATOM6 => 'none',
                               ATOM7 => 'none',
                               ATOM8 => 'none'  },
                     SET5 => { TOM0  => 'none',
                               TOM1  => 'none',
                               TOM2  => 'none',
                               TOM3  => 0,
                               ATOM0 => 'none',
                               ATOM1 => 'none',
                               ATOM2 => 'none',
                               ATOM3 => 'none',
                               ATOM4 => 'none',
                               ATOM5 => 16,
                               ATOM6 => 24,
                               ATOM7 => 'none',
                               ATOM8 => 'none'  },
                     SET6 => { TOM0  => 'none',
                               TOM1  => 'none',
                               TOM2  => 'none',
                               TOM3  => 'none',
                               ATOM0 => 'none',
                               ATOM1 => 'none',
                               ATOM2 => 'none',
                               ATOM3 => 'none',
                               ATOM4 => 0,
                               ATOM5 => 'none',
                               ATOM6 => 8,
                               ATOM7 => 16,
                               ATOM8 => 24  }
                    );

  if ( $xSetSelOffs_h{$xSetNr_s}{$xModule_s} ne 'none' )
  {
    $xSelVal_s = $xSetSelOffs_h{$xSetNr_s}{$xModule_s} + $xChan_s;
  }
  return $xSelVal_s;
}

sub GetEclkConn()
{
  my $numEclk_s = $_[0];
  my $xPort_s;

  $xPort_s = "PORT_23_01" if ($numEclk_s == 0);
  $xPort_s = "PORT_32_04" if ($numEclk_s == 1);
  $xPort_s = "PORT_11_12" if ($numEclk_s == 2);

  return $xPort_s;
}



# anonymous function, don't delete
{
  1;
}
