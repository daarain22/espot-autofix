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
# IFX Device 3 GTM I/O matrix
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
# \retval  Infineon Device 3 BGA-292 output hash
####################################################################################################
sub GetOutputConnection ($$)
{
  my %xOutCon_h;
  my $locOrigin_s = $_[0];
  my $locConn_s   = $_[1];
#                   $_[2]  $ptrCpuType_pch not used
#                   $_[3]  $path_scripts_s not used
  my $logReg_s    = "";
  my $logPos_s    = "";
  my $logOut_s    = "";
  my $logVal_s    = "";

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
                 # Port 1
                 P01_3  => { Reg => 'TOUTSEL6', Pos => 30, Out => 'TOUT111',
                             Val => { ATOM3_1 => 0 },
                           }, # BGA-292 only
                 P01_4  => { Reg => 'TOUTSEL7', Pos => 0, Out => 'TOUT112',
                             Val => { ATOM3_2 => 0 }
                           }, # BGA-292 only
                 P01_5  => { Reg => 'TOUTSEL7', Pos => 2, Out => 'TOUT113',
                             Val => { ATOM3_3 => 0 },
                           }, # BGA-292 only
                 P01_6  => { Reg => 'TOUTSEL7', Pos => 4, Out => 'TOUT114',
                             Val => { ATOM3_4 => 0 },
                           }, # BGA-292 only
                 P01_7  => { Reg => 'TOUTSEL7', Pos => 6, Out => 'TOUT115',
                             Val => { ATOM3_5 => 0 },
                           }, # BGA-292 only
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
                             Val => { ATOM4_5 => 0 },
                             Out => 'TOUT116'
                           }, # BGA-292 only
                 P02_10 => { Reg => 'TOUTSEL7',
                             Pos => 10,
                             Val => { ATOM4_6 => 0 },
                             Out => 'TOUT117'
                           }, # BGA-292 only
                 P02_11 => { Reg => 'TOUTSEL7',
                             Pos => 12,
                             Val => { ATOM4_7 => 0 },
                             Out => 'TOUT118'
                           }, # BGA-292 only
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
                 # Port 11
                 P11_0  => { Reg => 'TOUTSEL7', Pos => 16, Out => 'TOUT119',
                             Val => { TOM2_0 => 0 }
                           },
                 P11_1  => { Reg => 'TOUTSEL7', Pos => 18, Out => 'TOUT120',
                             Val => { TOM2_1 => 0 }
                           },
                 P11_2  => { Reg => 'TOUTSEL5', Pos => 30, Out => 'TOUT95',
                             Val => { TOM0_8 => 0,  TOM2_1 => 1, ATOM2_1 => 2, ATOM3_1 => 3}
                           },
                 P11_3  => { Reg => 'TOUTSEL6', Pos => 0,  Out => 'TOUT96',
                             Val => { TOM0_10 => 0, TOM2_2 => 1, ATOM2_2 => 2, ATOM3_2 => 3}
                           },
                 P11_4  => { Reg => 'TOUTSEL7', Pos => 20,  Out => 'TOUT121',
                             Val => { TOM2_2 => 0 }
                           },
                 P11_5  => { Reg => 'TOUTSEL7', Pos => 22,  Out => 'TOUT122',
                             Val => { TOM2_3 => 0 }
                           },
                 P11_6  => { Reg => 'TOUTSEL6', Pos => 2, Out => 'TOUT97',
                             Val => { TOM0_11 => 0,  TOM2_3 => 1, ATOM2_3 => 2, ATOM3_3 => 3}
                           },
                 P11_7  => { Reg => 'TOUTSEL7', Pos => 22,  Out => 'TOUT123',
                             Val => { TOM2_4 => 0 }
                           },
                 P11_8  => { Reg => 'TOUTSEL7', Pos => 24,  Out => 'TOUT124',
                             Val => { TOM2_5 => 0 }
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
                             Val => { TOM2_6 => 0 }
                           },
                 P11_14 => { Reg => 'TOUTSEL7', Pos => 28,  Out => 'TOUT126',
                             Val => { TOM2_7 => 0 }
                           },
                 P11_15 => { Reg => 'TOUTSEL7', Pos => 30,  Out => 'TOUT127',
                             Val => { TOM2_8 => 0 }
                           },
                 # Port 12
                 P12_0  => { Reg => 'TOUTSEL8', Pos => 0,  Out => 'TOUT128',
                             Val => { TOM1_8 => 0 }
                           },
                 P12_1  => { Reg => 'TOUTSEL8', Pos => 2,  Out => 'TOUT129',
                             Val => { TOM1_9 => 0 }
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
                 # Port 15
                 P15_0  => { Reg => 'TOUTSEL4', Pos => 14, Out => 'TOUT71',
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
                 P20_1  => { Reg => 'TOUTSEL3', Pos => 24, Out => 'TOUT60',
                             Val => { TOM1_11 => 0,  TOM2_3 => 1, ATOM0_3 => 2, ATOM1_3 => 3}
                           },
#                P20_2: no connection possible
                 P20_3  => { Reg => 'TOUTSEL3', Pos => 26, Out => 'TOUT61',
                             Val => { TOM1_12 => 0,  TOM2_4 => 1, ATOM0_4 => 2, ATOM1_4 => 3}
                           },
#                P20_4: no connection possible
#                P20_5: no connection possible
                 P20_6  => { Reg => 'TOUTSEL3', Pos => 28, Out => 'TOUT62',
                             Val => { TOM1_10 => 0,  TOM2_10 => 1, ATOM2_6 => 2, ATOM3_6 => 3}
                           },
                 P20_7  => { Reg => 'TOUTSEL3', Pos => 30, Out => 'TOUT63',
                             Val => { TOM1_11 => 0,  TOM2_11 => 1, ATOM2_7 => 2, ATOM3_7 => 3}
                           },
                 P20_8  => { Reg => 'TOUTSEL4', Pos =>  0, Out => 'TOUT64',
                             Val => { TOM1_7 => 0,  TOM2_7 => 1, ATOM0_7 => 2, ATOM4_7 => 3}
                           },
                 P20_9  => { Reg => 'TOUTSEL4', Pos =>  2, Out => 'TOUT65',
                             Val => { TOM1_13 => 0,  TOM2_13 => 1, ATOM1_5 => 2, ATOM4_5 => 3}
                           },
                 P20_10 => { Reg => 'TOUTSEL4', Pos =>  4, Out => 'TOUT66',
                             Val => { TOM1_14 => 0,  TOM2_14 => 1, ATOM1_6 => 2, ATOM4_6 => 3}
                           },
                 P20_11 => { Reg => 'TOUTSEL4', Pos =>  6, Out => 'TOUT67',
                             Val => { TOM1_15 => 0,  TOM2_15 => 1, ATOM1_7 => 2, ATOM4_7 => 3}
                           },
                 P20_12 => { Reg => 'TOUTSEL4', Pos =>  8, Out => 'TOUT68',
                             Val => { TOM1_0 => 0,  TOM2_8 => 1, ATOM1_0 => 2, ATOM4_0 => 3}
                           },
                 P20_13 => { Reg => 'TOUTSEL4', Pos => 10, Out => 'TOUT69',
                             Val => { TOM1_1 => 0,  TOM2_9 => 1, ATOM1_1 => 2, ATOM4_1 => 3}
                           },
                 P20_14 => { Reg => 'TOUTSEL4', Pos => 12, Out => 'TOUT70',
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
                 P22_4  => { Reg => 'TOUTSEL8', Pos =>  4, Out => 'TOUT130',
                             Val => { TOM2_7 => 0 }
                           },
                 P22_5  => { Reg => 'TOUTSEL8', Pos =>  6, Out => 'TOUT131',
                             Val => { TOM2_8 => 0 }
                           },
                 P22_6  => { Reg => 'TOUTSEL8', Pos =>  8, Out => 'TOUT132',
                             Val => { TOM2_9 => 0 }
                           },
                 P22_7  => { Reg => 'TOUTSEL8', Pos => 10, Out => 'TOUT133',
                             Val => { TOM2_10 => 0 }
                           },
                 P22_8  => { Reg => 'TOUTSEL8', Pos => 12, Out => 'TOUT134',
                             Val => { TOM2_11 => 0 }
                           },
                 P22_9  => { Reg => 'TOUTSEL8', Pos => 14, Out => 'TOUT135',
                             Val => { TOM2_12 => 0 }
                           },
                 P22_10 => { Reg => 'TOUTSEL8', Pos => 16, Out => 'TOUT136',
                             Val => { TOM2_13 => 0 }
                           },
                 P22_11 => { Reg => 'TOUTSEL8', Pos => 18, Out => 'TOUT137',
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
                             Val => { ATOM2_5 => 0}
                           },
                 P23_7  => { Reg => 'TOUTSEL8', Pos => 22, Out => 'TOUT139',
                             Val => { ATOM2_6 => 0}
                           },
                 # Port 32
                 P32_0  => { Reg => 'TOUTSEL2', Pos =>  8, Out => 'TOUT36',
                             Val => { TOM1_14 => 0, TOM2_14 => 1, ATOM2_6 => 2, ATOM3_6 => 3}
                           },
                 # P32_1: no connection possible
                 P32_2  => { Reg => 'TOUTSEL2', Pos => 12, Out => 'TOUT38',
                             Val => { TOM0_3 => 0, TOM1_3 => 1, ATOM0_3 => 2, ATOM1_3 => 3}
                           },
                 P32_3  => { Reg => 'TOUTSEL2', Pos => 14, Out => 'TOUT39',
                             Val => { TOM0_4 => 0, TOM1_4 => 1, ATOM0_4 => 2, ATOM1_4 => 3}
                           },
                 P32_4  => { Reg => 'TOUTSEL2', Pos => 16, Out => 'TOUT40',
                             Val => { TOM0_5 => 0, TOM1_5 => 1, ATOM0_5 => 2, ATOM1_5 => 3}
                           },
                 P32_5  => { Reg => 'TOUTSEL8', Pos => 24, Out => 'TOUT140',
                             Val => { ATOM2_7 => 0}
                           },
                 P32_6  => { Reg => 'TOUTSEL8', Pos => 26, Out => 'TOUT141',
                             Val => { TOM1_8 => 0}
                           },
                 P32_7  => { Reg => 'TOUTSEL8', Pos => 28, Out => 'TOUT142',
                             Val => { TOM1_9 => 0}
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
                             Val => { TOM1_10 => 0 }
                           },
                 P33_15 => { Reg => 'TOUTSEL9', Pos =>  0, Out => 'TOUT144',
                             Val => { TOM1_11 => 0 }
                           },
                 # Port 34
                 P34_0  => { Reg => 'TOUTSEL9', Pos =>  2, Out => 'TOUT145',
                             Val => { TOM1_12 => 0 }
                           },
                 P34_1  => { Reg => 'TOUTSEL9', Pos =>  4, Out => 'TOUT146',
                             Val => { TOM1_13 => 0 }
                           },
                 P34_2  => { Reg => 'TOUTSEL9', Pos =>  6, Out => 'TOUT147',
                             Val => { TOM1_14 => 0 }
                           },
                 P34_3  => { Reg => 'TOUTSEL9', Pos =>  8, Out => 'TOUT148',
                             Val => { TOM1_15 => 0 }
                           },
                 P34_4  => { Reg => 'TOUTSEL9', Pos => 10, Out => 'TOUT149',
                             Val => { TOM2_15 => 0 }
                           },
                 P34_5  => { Reg => 'TOUTSEL9', Pos => 12, Out => 'TOUT150',
                             Val => { TOM1_15 => 0 }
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
                                          ATOM3_5 => 14 }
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
                                          ATOM1_4 => 11,
                                          ATOM1_5 => 12 }
                               },
                 ADC8_TRIG1 => { Reg => 'ADCTRIG1OUT1',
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
                                          ATOM1_6 => 11,
                                          ATOM1_7 => 12 }
                               },
# ADC_B is the same as ADC8 on IFX Dev3 !
                 ADC_B_TRIG0 => { Reg => 'ADCTRIG0OUT1',
                                  Pos => 0,
#                                 Val => \%{$xOutCon_h{ADC5_TRIG0}{Val}}
                               },
                 ADC_B_TRIG1 => { Reg => 'ADCTRIG1OUT1',
                                  Pos => 0,
#                                 Val => \%{$xOutCon_h{ADC5_TRIG1}{Val}}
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

  # remove the 'CH' from $locOrigin_s string
  $locOrigin_s =~ s/CH//;

  if ( exists($xOutCon_h{$locConn_s}{Val}{$locOrigin_s})  )
  {
    $logReg_s = $xOutCon_h{$locConn_s}{Reg};
    $logPos_s = $xOutCon_h{$locConn_s}{Pos};
    $logOut_s = $xOutCon_h{$locConn_s}{Out} if ( exists($xOutCon_h{$locConn_s}{Out}) );
    $logVal_s = $xOutCon_h{$locConn_s}{Val}{$locOrigin_s};

  }
#  my $marker = 0;
#  if ($marker == 0)
#  {
#    conf_process::CreateDumpFileLocalHash("c:/Temp/rba_Gtm_OutHash.txt", \%xOutCon_h);
##    conf_process::CreateDumpFile("$path_Reports_s/rba_Gtm_Dump.txt", "rba_Gtm");
##    print Dumper(\%xOutCon_h);
#    $marker = 1;
#  }

  return ('Reg' => $logReg_s, 'Pos' => $logPos_s, 'Out' => $logOut_s, 'Val' => $logVal_s);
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
#                                         reserved                                                11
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
#                                         reserved                                                10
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
                                          P02_9        => { Reg => "TIM0INSEL", Pos =>  8, Val => 10, CHSEL => 10 },  # only BGA-292
#                                         reserved                                                11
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
                                          P02_10       => { Reg => "TIM0INSEL", Pos => 12, Val => 10, CHSEL => 10 },  # only BGA-292
#                                         reserved                                                11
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
#                                         reserved                                                 9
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
                                          P01_3        => { Reg => "TIM0INSEL", Pos => 20, Val =>  8, CHSEL =>  8 },  # only BGA-292
#                                         reserved                                                 9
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
                                          P01_4        => { Reg => "TIM0INSEL", Pos => 24, Val =>  8, CHSEL =>  8 },  # only BGA-292
#                                         reserved                                                 9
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
                                          P02_11       => { Reg => "TIM0INSEL", Pos => 28, Val =>  7, CHSEL =>  7 },  # only BGA-292
                                          P11_15       => { Reg => "TIM0INSEL", Pos => 28, Val =>  8, CHSEL =>  8 },  # only BGA-292
#                                         reserved                                                 9
#                                         reserved                                                10
#                                         reserved                                                11
                                          SCU_PDOUT7   => { Reg => "TIM0INSEL", Pos => 28, Val => 12, CHSEL => 12 },
                                          ERAY_MT      => { Reg => "TIM0INSEL", Pos => 28, Val => 13, CHSEL => 13 },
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
                                          P23_6        => { Reg => "TIM1INSEL", Pos =>  8, Val => 10, CHSEL => 10 },  # only BGA-292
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
                                          P23_7        => { Reg => "TIM1INSEL", Pos => 12, Val => 10, CHSEL => 10 },  # only BGA-292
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
                                          P20_8        => { Reg => "TIM1INSEL", Pos => 28, Val =>  3, CHSEL =>  3 },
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
                                          TIM1_MUXOUT7 => { Reg => "TIM1INSEL", Pos => 28, Val => 14, CHSEL => 14 },
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x010 },
                                        },
                               },
                     TIM2   => { CH0 => { 0            => { Reg => "TIM2INSEL", Pos =>  0, Val =>  0, CHSEL =>  0 },
                                          P00_0        => { Reg => "TIM2INSEL", Pos =>  0, Val =>  1, CHSEL =>  1 },
                                          P02_8        => { Reg => "TIM2INSEL", Pos =>  0, Val =>  2, CHSEL =>  2 },
                                          P13_3        => { Reg => "TIM2INSEL", Pos =>  0, Val =>  3, CHSEL =>  3 },
                                          P15_5        => { Reg => "TIM2INSEL", Pos =>  0, Val =>  4, CHSEL =>  4 },
                                          P20_12       => { Reg => "TIM2INSEL", Pos =>  0, Val =>  5, CHSEL =>  5 },
                                          P33_12       => { Reg => "TIM2INSEL", Pos =>  0, Val =>  6, CHSEL =>  6 },
                                          P11_0        => { Reg => "TIM2INSEL", Pos =>  0, Val =>  7, CHSEL =>  7 },
                                          P33_14       => { Reg => "TIM2INSEL", Pos =>  0, Val =>  8, CHSEL =>  8 },
#                                         reserved                                                 9
                                          VADC_C0SR0   => { Reg => "TIM2INSEL", Pos =>  0, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT0 => { Reg => "TIM2INSEL", Pos =>  0, Val => 11, CHSEL => 11 },
                                          VADC1_ARBCNT => { Reg => "TIM2INSEL", Pos =>  0, Val => 12, CHSEL => 12 },
#                                         reserved                                                14
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x011 },
                                        },
                                 CH1 => { 0            => { Reg => "TIM2INSEL", Pos =>  4, Val =>  0, CHSEL =>  0 },
                                          P00_1        => { Reg => "TIM2INSEL", Pos =>  4, Val =>  1, CHSEL =>  1 },
                                          P00_2        => { Reg => "TIM2INSEL", Pos =>  4, Val =>  2, CHSEL =>  2 },
                                          P11_2        => { Reg => "TIM2INSEL", Pos =>  4, Val =>  3, CHSEL =>  3 },
                                          P20_13       => { Reg => "TIM2INSEL", Pos =>  4, Val =>  4, CHSEL =>  4 },
                                          P33_13       => { Reg => "TIM2INSEL", Pos =>  4, Val =>  5, CHSEL =>  5 },
                                          P11_1        => { Reg => "TIM2INSEL", Pos =>  4, Val =>  6, CHSEL =>  6 },
                                          P33_15       => { Reg => "TIM2INSEL", Pos =>  4, Val =>  7, CHSEL =>  7 },
#                                         reserved                                                 8
#                                         reserved                                                 9
                                          VADC_C1SR0   => { Reg => "TIM2INSEL", Pos =>  4, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT1 => { Reg => "TIM2INSEL", Pos =>  4, Val => 11, CHSEL => 11 },
                                          VADC3_ARBCNT => { Reg => "TIM2INSEL", Pos =>  4, Val => 12, CHSEL => 12 },
                                          CAN_INT12    => { Reg => "TIM2INSEL", Pos =>  4, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x012 },
                                        },
                                 CH2 => { 0            => { Reg => "TIM2INSEL", Pos =>  8, Val =>  0, CHSEL =>  0 },
                                          P00_3        => { Reg => "TIM2INSEL", Pos =>  8, Val =>  1, CHSEL =>  1 },
                                          P11_3        => { Reg => "TIM2INSEL", Pos =>  8, Val =>  2, CHSEL =>  2 },
                                          P14_8        => { Reg => "TIM2INSEL", Pos =>  8, Val =>  3, CHSEL =>  3 },
                                          P20_14       => { Reg => "TIM2INSEL", Pos =>  8, Val =>  4, CHSEL =>  4 },
                                          P32_0        => { Reg => "TIM2INSEL", Pos =>  8, Val =>  5, CHSEL =>  5 },
                                          P11_4        => { Reg => "TIM2INSEL", Pos =>  8, Val =>  6, CHSEL =>  6 },
                                          P34_0        => { Reg => "TIM2INSEL", Pos =>  8, Val =>  7, CHSEL =>  7 },  # removed in IFX Dev3 B
#                                         reserved                                                 8
#                                         reserved                                                 9
                                          VADC_C0SR1   => { Reg => "TIM2INSEL", Pos =>  8, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT2 => { Reg => "TIM2INSEL", Pos =>  8, Val => 11, CHSEL => 11 },
                                          VADC5_ARBCNT => { Reg => "TIM2INSEL", Pos =>  8, Val => 12, CHSEL => 12 },
                                          CAN_INT13    => { Reg => "TIM2INSEL", Pos =>  8, Val => 13, CHSEL => 13 },
#                                         reserved                   14
#                                         reserved                   15
                                          ARU_ADR      => { Val => 0x013 },
                                        },
                                 CH3 => { 0            => { Reg => "TIM2INSEL", Pos => 12, Val =>  0, CHSEL =>  0 },
                                          P00_4        => { Reg => "TIM2INSEL", Pos => 12, Val =>  1, CHSEL =>  1 },
                                          P11_6        => { Reg => "TIM2INSEL", Pos => 12, Val =>  2, CHSEL =>  2 },
                                          P14_9        => { Reg => "TIM2INSEL", Pos => 12, Val =>  3, CHSEL =>  3 },
                                          P15_0        => { Reg => "TIM2INSEL", Pos => 12, Val =>  4, CHSEL =>  4 },
                                          P20_1        => { Reg => "TIM2INSEL", Pos => 12, Val =>  5, CHSEL =>  5 },
#                                         reserved                                                 6
                                          P01_5        => { Reg => "TIM2INSEL", Pos => 12, Val =>  7, CHSEL =>  7 },
                                          P11_5        => { Reg => "TIM2INSEL", Pos => 12, Val =>  8, CHSEL =>  8 },
                                          P34_1        => { Reg => "TIM2INSEL", Pos => 12, Val =>  9, CHSEL =>  9 },
                                          VADC_C1SR1   => { Reg => "TIM2INSEL", Pos => 12, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT3 => { Reg => "TIM2INSEL", Pos => 12, Val => 11, CHSEL => 11 },
                                          VADC7_ARBCNT => { Reg => "TIM2INSEL", Pos => 12, Val => 12, CHSEL => 12 },
                                          CAN_INT14    => { Reg => "TIM2INSEL", Pos => 12, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x014 },
                                        },
                                 CH4 => { 0            => { Reg => "TIM2INSEL", Pos => 16, Val =>  0, CHSEL =>  0 },
                                          P00_5        => { Reg => "TIM2INSEL", Pos => 16, Val =>  1, CHSEL =>  1 },
                                          P11_9        => { Reg => "TIM2INSEL", Pos => 16, Val =>  2, CHSEL =>  2 },
                                          P14_10       => { Reg => "TIM2INSEL", Pos => 16, Val =>  3, CHSEL =>  3 },
                                          P15_1        => { Reg => "TIM2INSEL", Pos => 16, Val =>  4, CHSEL =>  4 },
                                          P20_3        => { Reg => "TIM2INSEL", Pos => 16, Val =>  5, CHSEL =>  5 },
                                          P21_0        => { Reg => "TIM2INSEL", Pos => 16, Val =>  6, CHSEL =>  6 },
                                          P11_7        => { Reg => "TIM2INSEL", Pos => 16, Val =>  7, CHSEL =>  7 },
                                          P34_2        => { Reg => "TIM2INSEL", Pos => 16, Val =>  8, CHSEL =>  8 },
#                                         reserved                                                 9
                                          VADC_C0SR2   => { Reg => "TIM2INSEL", Pos => 16, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT4 => { Reg => "TIM2INSEL", Pos => 16, Val => 11, CHSEL => 11 },
#                                         reserved                                                12
                                          CAN_INT15    => { Reg => "TIM2INSEL", Pos => 16, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x015 },
                                        },
                                 CH5 => { 0            => { Reg => "TIM2INSEL", Pos => 20, Val =>  0, CHSEL =>  0 },
                                          P00_6        => { Reg => "TIM2INSEL", Pos => 20, Val =>  1, CHSEL =>  1 },
                                          P11_10       => { Reg => "TIM2INSEL", Pos => 20, Val =>  2, CHSEL =>  2 },
                                          P13_0        => { Reg => "TIM2INSEL", Pos => 20, Val =>  3, CHSEL =>  3 },
                                          P15_2        => { Reg => "TIM2INSEL", Pos => 20, Val =>  4, CHSEL =>  4 },
                                          P20_9        => { Reg => "TIM2INSEL", Pos => 20, Val =>  5, CHSEL =>  5 },
                                          P21_1        => { Reg => "TIM2INSEL", Pos => 20, Val =>  6, CHSEL =>  6 },
                                          P01_6        => { Reg => "TIM2INSEL", Pos => 20, Val =>  7, CHSEL =>  7 },
                                          P11_8        => { Reg => "TIM2INSEL", Pos => 20, Val =>  8, CHSEL =>  8 },
                                          P34_3        => { Reg => "TIM2INSEL", Pos => 20, Val =>  9, CHSEL =>  9 },
                                          P34_5        => { Reg => "TIM2INSEL", Pos => 20, Val => 10, CHSEL => 10 }, # removed in Dev3 B
                                          VADC_C1SR2   => { Reg => "TIM2INSEL", Pos => 20, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT5 => { Reg => "TIM2INSEL", Pos => 20, Val => 11, CHSEL => 11 },
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x016 },
                                        },
                                 CH6 => { 0            => { Reg => "TIM2INSEL", Pos => 24, Val =>  0, CHSEL =>  0 },
                                          P00_7        => { Reg => "TIM2INSEL", Pos => 24, Val =>  1, CHSEL =>  1 },
                                          P11_11       => { Reg => "TIM2INSEL", Pos => 24, Val =>  2, CHSEL =>  2 },
                                          P13_1        => { Reg => "TIM2INSEL", Pos => 24, Val =>  3, CHSEL =>  3 },
                                          P15_3        => { Reg => "TIM2INSEL", Pos => 24, Val =>  4, CHSEL =>  4 },
                                          P20_6        => { Reg => "TIM2INSEL", Pos => 24, Val =>  5, CHSEL =>  5 },
                                          P21_10       => { Reg => "TIM2INSEL", Pos => 24, Val =>  6, CHSEL =>  6 },
                                          P11_13       => { Reg => "TIM2INSEL", Pos => 24, Val =>  7, CHSEL =>  7 },
                                          P34_4        => { Reg => "TIM2INSEL", Pos => 24, Val =>  8, CHSEL =>  8 },
#                                         reserved                                                 9
                                          VADC_C0SR3   => { Reg => "TIM2INSEL", Pos => 24, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT6 => { Reg => "TIM2INSEL", Pos => 24, Val => 11, CHSEL => 11 },
#                                         reserved                                                12
#                                         reserved                                                13
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x017 },
                                        },
                                 CH7 => { 0            => { Reg => "TIM2INSEL", Pos => 28, Val =>  0, CHSEL =>  0 },
                                          P00_8        => { Reg => "TIM2INSEL", Pos => 28, Val =>  1, CHSEL =>  1 },
                                          P11_12       => { Reg => "TIM2INSEL", Pos => 28, Val =>  2, CHSEL =>  2 },
                                          P13_2        => { Reg => "TIM2INSEL", Pos => 28, Val =>  3, CHSEL =>  3 },
                                          P15_4        => { Reg => "TIM2INSEL", Pos => 28, Val =>  4, CHSEL =>  4 },
                                          P20_7        => { Reg => "TIM2INSEL", Pos => 28, Val =>  5, CHSEL =>  5 },
                                          P20_11       => { Reg => "TIM2INSEL", Pos => 28, Val =>  6, CHSEL =>  6 },
                                          P01_7        => { Reg => "TIM2INSEL", Pos => 28, Val =>  7, CHSEL =>  7 },
                                          P11_14       => { Reg => "TIM2INSEL", Pos => 28, Val =>  8, CHSEL =>  8 },
                                          P34_5        => { Reg => "TIM2INSEL", Pos => 28, Val =>  9, CHSEL =>  9 },
                                          VADC_C1SR3   => { Reg => "TIM2INSEL", Pos => 28, Val => 10, CHSEL => 10 },
                                          TIM2_MUXOUT7 => { Reg => "TIM2INSEL", Pos => 28, Val => 11, CHSEL => 11 },
#                                         reserved                                                12
                                          ERAY_MT      => { Reg => "TIM2INSEL", Pos => 28, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x018 },
                                        },
                               },
                     TIM3   => { CH0 => { 0            => { Reg => "TIM3INSEL", Pos =>  0, Val =>  0, CHSEL =>  0 },
                                          P00_0        => { Reg => "TIM3INSEL", Pos =>  0, Val =>  1, CHSEL =>  1 },
                                          P02_8        => { Reg => "TIM3INSEL", Pos =>  0, Val =>  2, CHSEL =>  2 },
                                          P13_3        => { Reg => "TIM3INSEL", Pos =>  0, Val =>  3, CHSEL =>  3 },
                                          P15_5        => { Reg => "TIM3INSEL", Pos =>  0, Val =>  4, CHSEL =>  4 },
                                          P20_12       => { Reg => "TIM3INSEL", Pos =>  0, Val =>  5, CHSEL =>  5 },
                                          P33_12       => { Reg => "TIM3INSEL", Pos =>  0, Val =>  6, CHSEL =>  6 },
                                          P12_0        => { Reg => "TIM3INSEL", Pos =>  0, Val =>  7, CHSEL =>  7 },
                                          P22_4        => { Reg => "TIM3INSEL", Pos =>  0, Val =>  8, CHSEL =>  8 },
#                                         reserved                                                 9
#                                         reserved                                                10
#                                         reserved                                                11
#                                         reserved                                                12
                                          ERAY_MT      => { Reg => "TIM3INSEL", Pos =>  0, Val => 13, CHSEL => 13 }, # removed in Dev3 B
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x019 },
                                        },
                                 CH1 => { 0            => { Reg => "TIM3INSEL", Pos =>  4, Val =>  0, CHSEL =>  0 },
                                          P00_1        => { Reg => "TIM3INSEL", Pos =>  4, Val =>  1, CHSEL =>  1 },
                                          P00_2        => { Reg => "TIM3INSEL", Pos =>  4, Val =>  2, CHSEL =>  2 },
                                          P11_2        => { Reg => "TIM3INSEL", Pos =>  4, Val =>  3, CHSEL =>  3 },
                                          P20_13       => { Reg => "TIM3INSEL", Pos =>  4, Val =>  4, CHSEL =>  4 },
                                          P33_13       => { Reg => "TIM3INSEL", Pos =>  4, Val =>  5, CHSEL =>  5 },
                                          P12_1        => { Reg => "TIM3INSEL", Pos =>  4, Val =>  6, CHSEL =>  6 },
                                          P22_5        => { Reg => "TIM3INSEL", Pos =>  4, Val =>  7, CHSEL =>  7 },
#                                         reserved                                                 8
#                                         reserved                                                 9
#                                         reserved                                                10
#                                         reserved                                                11
#                                         reserved                                                12
                                          CAN_INT12    => { Reg => "TIM3INSEL", Pos =>  4, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x01A },
                                        },
                                 CH2 => { 0            => { Reg => "TIM3INSEL", Pos =>  8, Val =>  0, CHSEL =>  0 },
                                          P00_3        => { Reg => "TIM3INSEL", Pos =>  8, Val =>  1, CHSEL =>  1 },
                                          P11_3        => { Reg => "TIM3INSEL", Pos =>  8, Val =>  2, CHSEL =>  2 },
                                          P14_8        => { Reg => "TIM3INSEL", Pos =>  8, Val =>  3, CHSEL =>  3 },
                                          P20_14       => { Reg => "TIM3INSEL", Pos =>  8, Val =>  4, CHSEL =>  4 },
                                          P32_0        => { Reg => "TIM3INSEL", Pos =>  8, Val =>  5, CHSEL =>  5 },
                                          P22_6        => { Reg => "TIM3INSEL", Pos =>  8, Val =>  6, CHSEL =>  6 },
#                                         reserved                                                 7
#                                         reserved                                                 8
#                                         reserved                                                 9
#                                         reserved                                                10
#                                         reserved                                                11
#                                         reserved                                                12
                                          CAN_INT13    => { Reg => "TIM3INSEL", Pos =>  8, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x01B },
                                        },
                                 CH3 => { 0            => { Reg => "TIM3INSEL", Pos => 12, Val =>  0, CHSEL =>  0 },
                                          P00_4        => { Reg => "TIM3INSEL", Pos => 12, Val =>  1, CHSEL =>  1 },
                                          P11_6        => { Reg => "TIM3INSEL", Pos => 12, Val =>  2, CHSEL =>  2 },
                                          P14_9        => { Reg => "TIM3INSEL", Pos => 12, Val =>  3, CHSEL =>  3 },
                                          P15_0        => { Reg => "TIM3INSEL", Pos => 12, Val =>  4, CHSEL =>  4 },
                                          P20_1        => { Reg => "TIM3INSEL", Pos => 12, Val =>  5, CHSEL =>  5 },
#                                         reserved                                                 6
                                          P22_7        => { Reg => "TIM3INSEL", Pos => 12, Val =>  7, CHSEL =>  7 },
#                                         reserved                                                 8
#                                         reserved                                                 9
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
                                          P20_3        => { Reg => "TIM3INSEL", Pos => 16, Val =>  5, CHSEL =>  5 },
                                          P21_0        => { Reg => "TIM3INSEL", Pos => 16, Val =>  6, CHSEL =>  6 },
                                          P22_8        => { Reg => "TIM3INSEL", Pos => 16, Val =>  7, CHSEL =>  7 },
#                                         reserved                                                 8
#                                         reserved                                                 9
#                                         reserved                                                10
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
                                          P20_9        => { Reg => "TIM3INSEL", Pos => 20, Val =>  5, CHSEL =>  5 },
                                          P21_1        => { Reg => "TIM3INSEL", Pos => 20, Val =>  6, CHSEL =>  6 },
                                          P22_9        => { Reg => "TIM3INSEL", Pos => 20, Val =>  7, CHSEL =>  7 },
                                          P32_5        => { Reg => "TIM3INSEL", Pos => 20, Val =>  8, CHSEL =>  8 },
#                                         reserved                                                 9
#                                         reserved                                                10
#                                         reserved                                                11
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
                                          P20_6        => { Reg => "TIM3INSEL", Pos => 24, Val =>  5, CHSEL =>  5 },
                                          P20_10       => { Reg => "TIM3INSEL", Pos => 24, Val =>  6, CHSEL =>  6 },
                                          P22_10       => { Reg => "TIM3INSEL", Pos => 24, Val =>  7, CHSEL =>  7 },
                                          P32_6        => { Reg => "TIM3INSEL", Pos => 24, Val =>  8, CHSEL =>  8 },
#                                         reserved                                                 9
#                                         reserved                                                10
#                                         reserved                                                11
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
                                          P20_7        => { Reg => "TIM3INSEL", Pos => 28, Val =>  5, CHSEL =>  5 },
                                          P20_11       => { Reg => "TIM3INSEL", Pos => 28, Val =>  6, CHSEL =>  6 },
                                          P22_11       => { Reg => "TIM3INSEL", Pos => 28, Val =>  7, CHSEL =>  7 },
                                          P32_7        => { Reg => "TIM3INSEL", Pos => 28, Val =>  8, CHSEL =>  8 },
#                                         reserved                                                 9
#                                         reserved                                                10
#                                         reserved                                                11
#                                         reserved                                                12
                                          ERAY_MT0     => { Reg => "TIM3INSEL", Pos => 28, Val => 13, CHSEL => 13 }, # seems a typo in Dev3 UM V1.2 2012-10
                                          ERAY_MT      => { Reg => "TIM3INSEL", Pos => 28, Val => 13, CHSEL => 13 },
#                                         reserved                                                14
#                                         reserved                                                15
                                          ARU_ADR      => { Val => 0x020 },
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

  $xGtmNumCheck_h{GTM}{Rvsn}       =        105;            # GTM revision 1.5.x for Dev3 C,D
  $xGtmNumCheck_h{GTM}{Address}    = 0xF0100000;            # GTM base address
  $xGtmNumCheck_h{TIM}{Modules}    =          4;            # number of TIM modules 0 .. 3
  $xGtmNumCheck_h{TIM}{Channels}   =          8;            # number of TIM channels per TIM module
  $xGtmNumCheck_h{TOM}{Modules}    =          3;            # number of TOM modules
  $xGtmNumCheck_h{TOM}{Channels}   =         16;            # number of TOM channels per TOM module
  $xGtmNumCheck_h{ATOM}{Modules}   =          5;            # number of ATOM modules
  $xGtmNumCheck_h{ATOM}{Channels}  =          8;            # number of ATOM channels per ATOM module
  $xGtmNumCheck_h{MCS}{Modules}    =          4;            # number of MCS sequencers
  $xGtmNumCheck_h{MCS}{Channels}   =          8;            # number of channels per sequencer
  $xGtmNumCheck_h{TBU}{Modules}    =          3;            # number of TBU modules
  $xGtmNumCheck_h{BRC}{Modules}    =          1;            # number of BRC modules
  $xGtmNumCheck_h{BRC}{Channels}   =         12;            # number of BRC source channels
  $xGtmNumCheck_h{BRC}{Outputs}    =         22;            # number of BRC output/destination channels
  $xGtmNumCheck_h{FIFO}{Modules}   =          1;            # number of FIFO modules
  $xGtmNumCheck_h{FIFO}{Channels}  =          8;            # number of FIFO channels per module
  $xGtmNumCheck_h{FIFO}{Mem}       =       1024;            # number of entries per FIFO module
  $xGtmNumCheck_h{EXTCLK}{Outputs} =          3;            # number of EXTCLK outputs
  $xGtmNumCheck_h{SPE}{Modules}    =          2;            # number of SPE modules
  $xGtmNumCheck_h{Num}{Msc}        =          2;            # number of connected MSC buses
  $xGtmNumCheck_h{Num}{MscSet}     =          4;            # number of MSC connection nodes (SETs)
  $xGtmNumCheck_h{Num}{TOutSel}    =         15;            # number of Port output registers
  $xGtmNumCheck_h{ARU}{RttFactor}  =         73;            # ARU round trip time factor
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
  $xFifoRegs_h{Regs}{MSC0INLCON}    = 0x0;
  $xFifoRegs_h{Regs}{MSC0INHCON}    = 0x0;
  $xFifoRegs_h{Regs}{MSC1INLCON}    = 0x0;
  $xFifoRegs_h{Regs}{MSC1INHCON}    = 0x0;
  $xFifoRegs_h{Num}{Msc}            = 2;           # number of MSC buses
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
  $xFifoRegs_h{Num}{MscSet}         = 4;           # number of MSCSET blocks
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
  $xFifoRegs_h{Num}{TOutSel}        = 15;          # number of TOUTSEL registers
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

  %xSetSelOffs_h = ( SET1 => { TOM0 => 0,      TOM1 => 'none', TOM2 => 'none', ATOM0 => 16,     ATOM1 => 'none', ATOM2 => 24,     ATOM3 => 'none', ATOM4 => 'none' },
                     SET2 => { TOM0 => 'none', TOM1 => 0,      TOM2 => 'none', ATOM0 => 'none', ATOM1 => 16,     ATOM2 => 'none', ATOM3 => 24,     ATOM4 => 'none' },
                     SET3 => { TOM0 => 'none', TOM1 => 'none', TOM2 => 0,      ATOM0 => 'none', ATOM1 => 'none', ATOM2 => 'none', ATOM3 => 24,     ATOM4 => 16     },
                     SET4 => { TOM0 => 'none', TOM1 => 'none', TOM2 => 'none', ATOM0 => 0,      ATOM1 =>  8,     ATOM2 => 16,     ATOM3 => 'none', ATOM4 => 24     }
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
