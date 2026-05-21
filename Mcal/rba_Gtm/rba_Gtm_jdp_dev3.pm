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
# JDP Device 3 GTM I/O matrix
#
# Author: CDG-SMT/ESA1 - Geß
####################################################################################################

package rba_Gtm_ActMachineType;

use strict;
use warnings;
use Data::Dumper;

sub GetOutputConnection ()
{
  my %xOutCon_h;
  my $locOrigin_s    = $_[0];      # TOM4_CH5
  my $locConn_s      = $_[1];      # PORT_A_01, DSPI4_DSI0
#                      $_[2]       # $ptrCpuType_pch not used
  my $path_scripts_s = $_[3];
  my $locReg_s       = "";
  my $locVal_s       = "";
  my $IfxPort_s      = "undef";
  my $xIoTable_s     = rba_Gtm_ActMachineType_Siul::GetIoTable();

  # modify connection to JDP table needs, escape non letter chars with quotemeta
  $locOrigin_s =~ s/CH//;
  $locConn_s =~ s/^P(ORT_)?(\D+)_0?(\d+)/P$2\[$3\]/;
  $locConn_s = quotemeta $locConn_s;

#print "\n\nlocConnection_s: $locOrigin_s / $locConn_s / ";

  # check what kind of connection is required (Port or other)
  if ( $locConn_s =~ m/^P\D+\.*/ )
  {
#print "\n\nPort: locConnection_s: $locOrigin_s / $locConn_s / ";
    # extract port piece for faster processing (from PX[y] to PX[y+1])
    # $xIoTable_s =~ s/\s+(\d+\.\d+\s+$locConn_s.+?\d+\.\d+\s+P\D\[\d+\]).+/$1/s;
    if ($xIoTable_s =~ m/\s+(\d+\.\d+\s+$locConn_s.+?\d+\.\d+\s+P\D\[\d+\]).+/s)
    {
      $xIoTable_s = $1;
#print "[BEGIN xPortTable_s]: $xPortTable_s [END xPortTable_s]\n";
      # check if origin and connection are part of the extraction
      if ( ($xIoTable_s =~ m/$locConn_s/) && ($xIoTable_s =~ m/$locOrigin_s/) )
      {
        # now extract IfxPort, MSCR register number and SSS bitfield contents
        $xIoTable_s =~ m/(\d+\.\d+)\s+$locConn_s\s+(\d+).+\s+(\d+)_(\d+)\s+$locOrigin_s.+/sg;
        $IfxPort_s    = $1;
        $locReg_s     = $2;
        $locVal_s     = "0b".$3.$4;
        $locVal_s     = oct($locVal_s);
      }
    }
  }
  else
  {
    my $Conn1_s;
    my $Conn2_s;
    # split connection into two parts for JDP table access:
    # DSPI_4_4       -> DSPI_4,   DSI4
    # SDADC2         -> SDADC_2,  DMA_INTERN (also accept this old style)
    # SDADC_2_DMAINT -> SDADC_2,  DMA_INTERN
    $locConn_s =~ s/SDADC(\d+)/SDADC_$1_DMAINT/;
    # SARADC_5_INJ   -> SARADC_5, IND_INJECTION_TRG
    # SARADC_5_START -> SARADC_5, IND_START_TRG
    # SARADC_B_INJ   -> SARADC_B, IND_INJECTION_TRG
    $locConn_s =~ m/(DSPI|SDADC|SARADC)_(\d+|\D)_(?:\d+|INJ|START|DMAINT|NORM)/;
    $Conn1_s   = $1 . "_" . $2;
    $Conn2_s   = "DSI$1"          if ($locConn_s =~ m/DSPI_\d+_(\d+)/);
    $Conn2_s   = "INJECTION_TRIG" if ($locConn_s =~ m/INJ/);
    $Conn2_s   = "NORMAL_TRIG"    if ($locConn_s =~ m/NORM/);
    $Conn2_s   = "NORMAL_TRIG"    if ($locConn_s =~ m/START/);
    $Conn2_s   = "DMA_IRQ_EN"     if ($locConn_s =~ m/DMAINT/);

    # extract lower (input) part, drop the firt part
    $xIoTable_s =~ s/.+#\sTIM\sinput\stable(.+)/$1/s;
    # check if connection target exists
    if ( ($xIoTable_s =~ m/$Conn1_s\s+$Conn2_s/) )
    {
      # extract TIM/SDADC/SARADC/DSPI block and MSCR register
      $xIoTable_s =~ s/.+($Conn1_s\s+$Conn2_s\s+(\d+).+?)(\D+_\d+\s+.+\s+\d+\s+).+/$1/s;
      $locReg_s   = $2;
      # now scan each line and extract SSS bitfield content
      #                     .*DSPI_4\s+DSI0\s+\d+.+?(\d+)_(\d+)\s+GTM\s+TOM0_1.*
      if ( $xIoTable_s =~ m/.*$Conn1_s\s+$Conn2_s\s+\d+.+?(\d+)_(\d+)\s+GTM\s+$locOrigin_s.*/s )
      {
        $locVal_s = oct("0b".$1.$2);
      }
    }
  }
  return ('Reg' => $locReg_s, 'Pos' => 0, 'Out' => "", 'Val' => $locVal_s, 'IfxPort' => $IfxPort_s);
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
  my $path_scripts_s  = $_[3];
  my %dataInp_h       = ();
  my $IfxPort_s       = "undef";
  my $xIoTable_s      = rba_Gtm_ActMachineType_Siul::GetIoTable();

  # entries are based on the table attaced to DEV3 manual: McKinley_RM Rev. 4, 19. Dec 2012
  # Input Multiplexing Table, Rev. 2, 19.12.2012
  %xGetTimChsel_h = (TIM0   => { CH0 => { 0            => { Reg => 512, Pos => 0, Val =>  0 },
                                          PD_14        => { Reg => 512, Pos => 0, Val =>  1 },
                                          PE_04        => { Reg => 512, Pos => 0, Val =>  2 },
                                          PF_01        => { Reg => 512, Pos => 0, Val =>  3 },
                                          PB_09        => { Reg => 512, Pos => 0, Val =>  4 },
                                          PF_10        => { Reg => 512, Pos => 0, Val =>  5 },
                                          PF_13        => { Reg => 512, Pos => 0, Val =>  6 },
                                          PH_03        => { Reg => 512, Pos => 0, Val =>  7 },
                                          PH_10        => { Reg => 512, Pos => 0, Val =>  8 },
                                          PH_13        => { Reg => 512, Pos => 0, Val =>  9 },
                                          PM_09        => { Reg => 512, Pos => 0, Val => 10 },
                                          SARADC0_WLT0 => { Reg => 512, Pos => 0, Val => 48 },
                                          SDADC0_WLT   => { Reg => 512, Pos => 0, Val => 49 },
                                          ARU_ADR      => { Val => 0x001 },
                                        },
                                 CH1 => { 0            => { Reg => 513, Pos => 0, Val =>  0 },
                                          PD_15        => { Reg => 513, Pos => 0, Val =>  1 },
                                          PG_00        => { Reg => 513, Pos => 0, Val =>  2 },
                                          PF_00        => { Reg => 513, Pos => 0, Val =>  3 },
                                          PB_10        => { Reg => 513, Pos => 0, Val =>  4 },
                                          PF_09        => { Reg => 513, Pos => 0, Val =>  5 },
                                          PD_07        => { Reg => 513, Pos => 0, Val =>  6 },
                                          PH_00        => { Reg => 513, Pos => 0, Val =>  7 },
                                          PH_04        => { Reg => 513, Pos => 0, Val =>  8 },
                                          PF_04        => { Reg => 513, Pos => 0, Val =>  9 },
                                          SARADC2_WLT0 => { Reg => 513, Pos => 0, Val => 48 },
                                          SDADC1_WLT   => { Reg => 513, Pos => 0, Val => 49 },
                                          ARU_ADR      => { Val => 0x002 },
                                        },
                                 CH2 => { 0            => { Reg => 514, Pos => 0, Val =>  0 },
                                          PC_09        => { Reg => 514, Pos => 0, Val =>  1 },
                                          PI_08        => { Reg => 514, Pos => 0, Val =>  2 },
                                          PD_09        => { Reg => 514, Pos => 0, Val =>  3 },
                                          PB_08        => { Reg => 514, Pos => 0, Val =>  4 },
                                          PH_06        => { Reg => 514, Pos => 0, Val =>  5 },
                                          PD_06        => { Reg => 514, Pos => 0, Val =>  6 },
                                          PH_01        => { Reg => 514, Pos => 0, Val =>  7 },
                                          PF_05        => { Reg => 514, Pos => 0, Val =>  8 },
                                          PF_03        => { Reg => 514, Pos => 0, Val =>  9 },
                                          PL_01        => { Reg => 514, Pos => 0, Val => 10 },
                                          SARADC6_WLT0 => { Reg => 514, Pos => 0, Val => 48 },
                                          SDADC2_WLT   => { Reg => 514, Pos => 0, Val => 49 },
                                          ARU_ADR      => { Val => 0x003 },
                                        },
                                 CH3 => { 0            => { Reg => 515, Pos => 0, Val =>  0 },
                                          PC_08        => { Reg => 515, Pos => 0, Val =>  1 },
                                          PI_09        => { Reg => 515, Pos => 0, Val =>  2 },
                                          PD_10        => { Reg => 515, Pos => 0, Val =>  3 },
                                          PJ_00        => { Reg => 515, Pos => 0, Val =>  4 },
                                          PF_11        => { Reg => 515, Pos => 0, Val =>  5 },
                                          PA_14        => { Reg => 515, Pos => 0, Val =>  6 },
                                          PA_10        => { Reg => 515, Pos => 0, Val =>  7 },
                                          PF_02        => { Reg => 515, Pos => 0, Val =>  8 },
                                          PL_00        => { Reg => 515, Pos => 0, Val =>  9 },
                                          PM_10        => { Reg => 515, Pos => 0, Val => 10 },
                                          SARADC0_WLT0 => { Reg => 515, Pos => 0, Val => 48 },
                                          SDADC3_WLT   => { Reg => 515, Pos => 0, Val => 49 },
                                          ARU_ADR      => { Val => 0x004 },
                                        },
                                 CH4 => { 0            => { Reg => 516, Pos => 0, Val =>  0 },
                                          PC_07        => { Reg => 516, Pos => 0, Val =>  1 },
                                          PI_13        => { Reg => 516, Pos => 0, Val =>  2 },
                                          PB_11        => { Reg => 516, Pos => 0, Val =>  3 },
                                          PJ_01        => { Reg => 516, Pos => 0, Val =>  4 },
                                          PF_12        => { Reg => 516, Pos => 0, Val =>  5 },
                                          PA_08        => { Reg => 516, Pos => 0, Val =>  6 },
                                          PA_11        => { Reg => 516, Pos => 0, Val =>  7 },
                                          PH_15        => { Reg => 516, Pos => 0, Val =>  8 },
                                          SARADC2_WLT0 => { Reg => 516, Pos => 0, Val => 48 },
                                          SDADC4_WLT   => { Reg => 516, Pos => 0, Val => 49 },
                                          ARU_ADR      => { Val => 0x005 },
                                        },
                                 CH5 => { 0            => { Reg => 517, Pos => 0, Val =>  0 },
                                          PC_06        => { Reg => 517, Pos => 0, Val =>  1 },
                                          PI_12        => { Reg => 517, Pos => 0, Val =>  2 },
                                          PA_15        => { Reg => 517, Pos => 0, Val =>  3 },
                                          PJ_02        => { Reg => 517, Pos => 0, Val =>  4 },
                                          PA_09        => { Reg => 517, Pos => 0, Val =>  5 },
                                          PH_02        => { Reg => 517, Pos => 0, Val =>  6 },
                                          PH_12        => { Reg => 517, Pos => 0, Val =>  7 },
                                          PL_04        => { Reg => 517, Pos => 0, Val =>  8 },  # only BGA-292
                                          SARADC6_WLT0 => { Reg => 517, Pos => 0, Val => 47 },  # is 47 according to table
                                          SDADC5_WLT   => { Reg => 517, Pos => 0, Val => 49 },
                                          ARU_ADR      => { Val => 0x006 },
                                        },
                                 CH6 => { 0            => { Reg => 518, Pos => 0, Val =>  0 },
                                          PC_05        => { Reg => 518, Pos => 0, Val =>  1 },
                                          PI_11        => { Reg => 518, Pos => 0, Val =>  2 },
                                          PF_08        => { Reg => 518, Pos => 0, Val =>  3 },
                                          PJ_03        => { Reg => 518, Pos => 0, Val =>  4 },
                                          PF_14        => { Reg => 518, Pos => 0, Val =>  5 },
                                          PE_10        => { Reg => 518, Pos => 0, Val =>  6 },
                                          PH_14        => { Reg => 518, Pos => 0, Val =>  7 },
                                          PL_03        => { Reg => 518, Pos => 0, Val =>  8 },
                                          ARU_ADR      => { Val => 0x007 },
                                        },
                                 CH7 => { 0            => { Reg => 519, Pos => 0, Val =>  0 },
                                          PC_04        => { Reg => 519, Pos => 0, Val =>  1 },
                                          PI_10        => { Reg => 519, Pos => 0, Val =>  2 },
                                          PJ_04        => { Reg => 519, Pos => 0, Val =>  3 },
                                          PH_05        => { Reg => 519, Pos => 0, Val =>  4 },
                                          PE_05        => { Reg => 519, Pos => 0, Val =>  5 },
                                          PE_11        => { Reg => 519, Pos => 0, Val =>  6 },
                                          PL_02        => { Reg => 519, Pos => 0, Val =>  7 },
                                          PM_02        => { Reg => 519, Pos => 0, Val =>  8 },
                                          ARU_ADR      => { Val => 0x008 },
                                        },
                               },
                     TIM1   => { CH0 => { 0            => { Reg => 520, Pos => 0, Val =>  0 },
                                          PD_14        => { Reg => 520, Pos => 0, Val =>  1 },
                                          PE_04        => { Reg => 520, Pos => 0, Val =>  2 },
                                          PF_01        => { Reg => 520, Pos => 0, Val =>  3 },
                                          PB_09        => { Reg => 520, Pos => 0, Val =>  4 },
                                          PF_10        => { Reg => 520, Pos => 0, Val =>  5 },
                                          PF_13        => { Reg => 520, Pos => 0, Val =>  6 },
                                          PH_03        => { Reg => 520, Pos => 0, Val =>  7 },
                                          PH_10        => { Reg => 520, Pos => 0, Val =>  8 },
                                          PH_13        => { Reg => 520, Pos => 0, Val =>  9 },
                                          PM_09        => { Reg => 520, Pos => 0, Val => 10 },
                                          SDADC0_VDA   => { Reg => 520, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 520, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 520, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 520, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 520, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 520, Pos => 0, Val => 21 },
                                          SARADC0_WLT3 => { Reg => 520, Pos => 0, Val => 48 },
                                          SDADC0_WLT   => { Reg => 520, Pos => 0, Val => 49 },
                                          ARU_ADR      => { Val => 0x009 },
                                        },
                                 CH1 => { 0            => { Reg => 521, Pos => 0, Val =>  0 },
                                          PD_15        => { Reg => 521, Pos => 0, Val =>  1 },
                                          PG_00        => { Reg => 521, Pos => 0, Val =>  2 },
                                          PF_00        => { Reg => 521, Pos => 0, Val =>  3 },
                                          PB_10        => { Reg => 521, Pos => 0, Val =>  4 },
                                          PF_09        => { Reg => 521, Pos => 0, Val =>  5 },
                                          PD_07        => { Reg => 521, Pos => 0, Val =>  6 },
                                          PH_00        => { Reg => 521, Pos => 0, Val =>  7 },
                                          PH_04        => { Reg => 521, Pos => 0, Val =>  8 },
                                          PF_04        => { Reg => 521, Pos => 0, Val =>  9 },
                                          SDADC0_VDA   => { Reg => 521, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 521, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 521, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 521, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 521, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 521, Pos => 0, Val => 21 },
                                          SARADC2_WLT3 => { Reg => 521, Pos => 0, Val => 48 },
                                          SDADC1_WLT   => { Reg => 521, Pos => 0, Val => 49 },
                                          ARU_ADR      => { Val => 0x00A },
                                        },
                                 CH2 => { 0            => { Reg => 522, Pos => 0, Val =>  0 },
                                          PC_09        => { Reg => 522, Pos => 0, Val =>  1 },
                                          PI_08        => { Reg => 522, Pos => 0, Val =>  2 },
                                          PD_09        => { Reg => 522, Pos => 0, Val =>  3 },
                                          PB_08        => { Reg => 522, Pos => 0, Val =>  4 },
                                          PH_06        => { Reg => 522, Pos => 0, Val =>  5 },
                                          PD_06        => { Reg => 522, Pos => 0, Val =>  6 },
                                          PH_01        => { Reg => 522, Pos => 0, Val =>  7 },
                                          PF_05        => { Reg => 522, Pos => 0, Val =>  8 },
                                          PF_03        => { Reg => 522, Pos => 0, Val =>  9 },
                                          PJ_09        => { Reg => 522, Pos => 0, Val => 10 },
                                          SDADC0_VDA   => { Reg => 522, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 522, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 522, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 522, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 522, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 522, Pos => 0, Val => 21 },
                                          SARADC6_WLT3 => { Reg => 522, Pos => 0, Val => 48 },
                                          SDADC2_WLT   => { Reg => 522, Pos => 0, Val => 49 },
                                          ARU_ADR      => { Val => 0x00B },
                                        },
                                 CH3 => { 0            => { Reg => 523, Pos => 0, Val =>  0 },
                                          PC_08        => { Reg => 523, Pos => 0, Val =>  1 },
                                          PI_09        => { Reg => 523, Pos => 0, Val =>  2 },
                                          PD_10        => { Reg => 523, Pos => 0, Val =>  3 },
                                          PJ_00        => { Reg => 523, Pos => 0, Val =>  4 },
                                          PF_11        => { Reg => 523, Pos => 0, Val =>  5 },
                                          PA_14        => { Reg => 523, Pos => 0, Val =>  6 },
                                          PA_10        => { Reg => 523, Pos => 0, Val =>  7 },
                                          PF_02        => { Reg => 523, Pos => 0, Val =>  8 },
                                          PJ_08        => { Reg => 523, Pos => 0, Val =>  9 },
                                          PM_10        => { Reg => 523, Pos => 0, Val => 10 },
                                          SDADC0_VDA   => { Reg => 523, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 523, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 523, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 523, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 523, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 523, Pos => 0, Val => 21 },
                                          SARADC0_WLT3 => { Reg => 523, Pos => 0, Val => 48 },
                                          SDADC3_WLT   => { Reg => 523, Pos => 0, Val => 49 },
                                          ARU_ADR      => { Val => 0x00C },
                                        },
                                 CH4 => { 0            => { Reg => 524, Pos => 0, Val =>  0 },
                                          PC_07        => { Reg => 524, Pos => 0, Val =>  1 },
                                          PI_13        => { Reg => 524, Pos => 0, Val =>  2 },
                                          PB_11        => { Reg => 524, Pos => 0, Val =>  3 },
                                          PJ_01        => { Reg => 524, Pos => 0, Val =>  4 },
                                          PF_12        => { Reg => 524, Pos => 0, Val =>  5 },
                                          PA_08        => { Reg => 524, Pos => 0, Val =>  6 },
                                          PA_11        => { Reg => 524, Pos => 0, Val =>  7 },
                                          PH_15        => { Reg => 524, Pos => 0, Val =>  8 },
                                          SDADC0_VDA   => { Reg => 524, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 524, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 524, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 524, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 524, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 524, Pos => 0, Val => 21 },
                                          SARADC2_WLT3 => { Reg => 524, Pos => 0, Val => 48 },
                                          SDADC4_WLT   => { Reg => 524, Pos => 0, Val => 49 },
                                          ARU_ADR      => { Val => 0x00D },
                                        },
                                 CH5 => { 0            => { Reg => 525, Pos => 0, Val =>  0 },
                                          PC_06        => { Reg => 525, Pos => 0, Val =>  1 },
                                          PI_12        => { Reg => 525, Pos => 0, Val =>  2 },
                                          PA_15        => { Reg => 525, Pos => 0, Val =>  3 },
                                          PJ_02        => { Reg => 525, Pos => 0, Val =>  4 },
                                          PA_09        => { Reg => 525, Pos => 0, Val =>  5 },
                                          PH_02        => { Reg => 525, Pos => 0, Val =>  6 },
                                          PH_12        => { Reg => 525, Pos => 0, Val =>  7 },
                                          SDADC0_VDA   => { Reg => 525, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 525, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 525, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 525, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 525, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 525, Pos => 0, Val => 21 },
                                          SARADC6_WLT3 => { Reg => 525, Pos => 0, Val => 48 },
                                          SDADC5_WLT   => { Reg => 525, Pos => 0, Val => 49 },
                                          ARU_ADR      => { Val => 0x00E },
                                        },
                                 CH6 => { 0            => { Reg => 526, Pos => 0, Val =>  0 },
                                          PC_05        => { Reg => 526, Pos => 0, Val =>  1 },
                                          PI_11        => { Reg => 526, Pos => 0, Val =>  2 },
                                          PF_08        => { Reg => 526, Pos => 0, Val =>  3 },
                                          PJ_03        => { Reg => 526, Pos => 0, Val =>  4 },
                                          PF_14        => { Reg => 526, Pos => 0, Val =>  5 },
                                          PE_10        => { Reg => 526, Pos => 0, Val =>  6 },
                                          PH_14        => { Reg => 526, Pos => 0, Val =>  7 },
                                          SDADC0_VDA   => { Reg => 526, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 526, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 526, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 526, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 526, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 526, Pos => 0, Val => 21 },
                                          ARU_ADR      => { Val => 0x00F },
                                       },
                                 CH7 => { 0            => { Reg => 527, Pos => 0, Val =>  0 },
                                          PC_04        => { Reg => 527, Pos => 0, Val =>  1 },
                                          PI_10        => { Reg => 527, Pos => 0, Val =>  2 },
                                          PJ_04        => { Reg => 527, Pos => 0, Val =>  3 },
                                          PH_05        => { Reg => 527, Pos => 0, Val =>  4 },
                                          PE_05        => { Reg => 527, Pos => 0, Val =>  5 },
                                          PE_11        => { Reg => 527, Pos => 0, Val =>  6 },
                                          SDADC0_VDA   => { Reg => 527, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 527, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 527, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 527, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 527, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 527, Pos => 0, Val => 21 },
                                          ARU_ADR      => { Val => 0x010 },
                                        },
                               },
                     TIM2   => { CH0 => { 0            => { Reg => 528, Pos => 0, Val =>  0 },
                                          PC_03        => { Reg => 528, Pos => 0, Val =>  1 },
                                          PC_02        => { Reg => 528, Pos => 0, Val =>  2 },
                                          PA_03        => { Reg => 528, Pos => 0, Val =>  3 },
                                          PD_05        => { Reg => 528, Pos => 0, Val =>  4 },
                                          PG_15        => { Reg => 528, Pos => 0, Val =>  5 },
                                          PD_00        => { Reg => 528, Pos => 0, Val =>  6 },
                                          PM_05        => { Reg => 528, Pos => 0, Val =>  7 },
                                          PL_14        => { Reg => 528, Pos => 0, Val =>  8 },
                                          SDADC0_VDA   => { Reg => 528, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 528, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 528, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 528, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 528, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 528, Pos => 0, Val => 21 },
                                          SARADC0_WLT2 => { Reg => 528, Pos => 0, Val => 48 },
                                          ARU_ADR      => { Val => 0x011 },
                                        },
                                 CH1 => { 0            => { Reg => 529, Pos => 0, Val =>  0 },
                                          PC_01        => { Reg => 529, Pos => 0, Val =>  1 },
                                          PC_00        => { Reg => 529, Pos => 0, Val =>  2 },
                                          PD_08        => { Reg => 529, Pos => 0, Val =>  3 },
                                          PE_08        => { Reg => 529, Pos => 0, Val =>  4 },
                                          PE_12        => { Reg => 529, Pos => 0, Val =>  5 },
                                          PM_04        => { Reg => 529, Pos => 0, Val =>  6 },
                                          PL_15        => { Reg => 529, Pos => 0, Val =>  7 },
                                          PH_08        => { Reg => 529, Pos => 0, Val => 15 },
                                          SDADC0_VDA   => { Reg => 529, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 529, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 529, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 529, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 529, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 529, Pos => 0, Val => 21 },
                                          SARADC2_WLT2 => { Reg => 529, Pos => 0, Val => 48 },
                                          ARU_ADR      => { Val => 0x012 },
                                        },
                                 CH2 => { 0            => { Reg => 530, Pos => 0, Val =>  0 },
                                          PE_00        => { Reg => 530, Pos => 0, Val =>  1 },
                                          PF_06        => { Reg => 530, Pos => 0, Val =>  2 },
                                          PE_09        => { Reg => 530, Pos => 0, Val =>  3 },
                                          PH_09        => { Reg => 530, Pos => 0, Val =>  4 },
                                          PC_15        => { Reg => 530, Pos => 0, Val =>  5 },
                                          PM_06        => { Reg => 530, Pos => 0, Val =>  6 },
#                                         reserved                                        7 - 10
                                          PI_08        => { Reg => 530, Pos => 0, Val => 11 },
                                          PD_09        => { Reg => 530, Pos => 0, Val => 12 },
                                          PB_08        => { Reg => 530, Pos => 0, Val => 13 },
#                                         reserved                                       14
                                          PH_07        => { Reg => 530, Pos => 0, Val => 15 },
                                          SDADC0_VDA   => { Reg => 530, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 530, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 530, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 530, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 530, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 530, Pos => 0, Val => 21 },
                                          SARRDC6_WLT2 => { Reg => 530, Pos => 0, Val => 48 },
                                          ARU_ADR      => { Val => 0x013 },
                                        },
                                 CH3 => { 0            => { Reg => 531, Pos => 0, Val =>  0 },
                                          PE_01        => { Reg => 531, Pos => 0, Val =>  1 },
                                          PF_07        => { Reg => 531, Pos => 0, Val =>  2 },
                                          PH_11        => { Reg => 531, Pos => 0, Val =>  3 },
                                          PA_02        => { Reg => 531, Pos => 0, Val =>  4 },
                                          PH_08        => { Reg => 531, Pos => 0, Val =>  5 },
                                          PC_14        => { Reg => 531, Pos => 0, Val =>  6 },
                                          PL_05        => { Reg => 531, Pos => 0, Val =>  7 },
                                          PK_14        => { Reg => 531, Pos => 0, Val =>  8 },
                                          PL_09        => { Reg => 531, Pos => 0, Val =>  9 },
                                          PH_09        => { Reg => 531, Pos => 0, Val => 15 },
                                          SDADC0_VDA   => { Reg => 531, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 531, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 531, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 531, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 531, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 531, Pos => 0, Val => 21 },
                                          SARADC0_WLT2 => { Reg => 531, Pos => 0, Val => 48 },
                                          ARU_ADR      => { Val => 0x014 },
                                        },
                                 CH4 => { 0            => { Reg => 532, Pos => 0, Val =>  0 },
                                          PE_02        => { Reg => 532, Pos => 0, Val =>  1 },
                                          PI_14        => { Reg => 532, Pos => 0, Val =>  2 },
                                          PF_15        => { Reg => 532, Pos => 0, Val =>  3 },
                                          PA_01        => { Reg => 532, Pos => 0, Val =>  4 },
                                          PH_07        => { Reg => 532, Pos => 0, Val =>  5 },
                                          PC_13        => { Reg => 532, Pos => 0, Val =>  6 },
                                          PK_15        => { Reg => 532, Pos => 0, Val =>  7 },
                                          PL_10        => { Reg => 532, Pos => 0, Val =>  8 },
                                          SDADC0_VDA   => { Reg => 532, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 532, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 532, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 532, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 532, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 532, Pos => 0, Val => 21 },
                                          SARADC2_WLT2 => { Reg => 532, Pos => 0, Val => 48 },
                                          ARU_ADR      => { Val => 0x015 },
                                        },
                                 CH5 => { 0            => { Reg => 533, Pos => 0, Val =>  0 },
                                          PD_12        => { Reg => 533, Pos => 0, Val =>  1 },
                                          PI_15        => { Reg => 533, Pos => 0, Val =>  2 },
                                          PE_06        => { Reg => 533, Pos => 0, Val =>  3 },
                                          PA_12        => { Reg => 533, Pos => 0, Val =>  4 },
                                          PD_03        => { Reg => 533, Pos => 0, Val =>  5 },
                                          PC_12        => { Reg => 533, Pos => 0, Val =>  6 },
                                          PL_06        => { Reg => 533, Pos => 0, Val =>  7 },
                                          PM_01        => { Reg => 533, Pos => 0, Val =>  8 },
                                          PL_11        => { Reg => 533, Pos => 0, Val =>  9 },
                                          SDADC0_VDA   => { Reg => 533, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 533, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 533, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 533, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 533, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 533, Pos => 0, Val => 21 },
                                          SARADC6_WLT2 => { Reg => 533, Pos => 0, Val => 48 },
                                          ARU_ADR      => { Val => 0x016 },
                                        },
                                 CH6 => { 0            => { Reg => 534, Pos => 0, Val =>  0 },
                                          PD_13        => { Reg => 534, Pos => 0, Val =>  1 },
                                          PG_13        => { Reg => 534, Pos => 0, Val =>  2 },
                                          PE_07        => { Reg => 534, Pos => 0, Val =>  3 },
                                          PA_13        => { Reg => 534, Pos => 0, Val =>  4 },
                                          PD_02        => { Reg => 534, Pos => 0, Val =>  5 },
                                          PC_11        => { Reg => 534, Pos => 0, Val =>  6 },
                                          PM_03        => { Reg => 534, Pos => 0, Val =>  7 },
                                          PL_12        => { Reg => 534, Pos => 0, Val =>  8 },
                                          SDADC0_VDA   => { Reg => 534, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 534, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 534, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 534, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 534, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 534, Pos => 0, Val => 21 },
                                          ARU_ADR      => { Val => 0x017 },
                                        },
                                 CH7 => { 0            => { Reg => 535, Pos => 0, Val =>  0 },
                                          PE_03        => { Reg => 535, Pos => 0, Val =>  1 },
                                          PG_14        => { Reg => 535, Pos => 0, Val =>  2 },
                                          PD_04        => { Reg => 535, Pos => 0, Val =>  3 },
                                          PA_00        => { Reg => 535, Pos => 0, Val =>  4 },
                                          PD_01        => { Reg => 535, Pos => 0, Val =>  5 },
                                          PC_10        => { Reg => 535, Pos => 0, Val =>  6 },
                                          PL_07        => { Reg => 535, Pos => 0, Val =>  7 },
                                          PM_00        => { Reg => 535, Pos => 0, Val =>  8 },
                                          PL_13        => { Reg => 535, Pos => 0, Val =>  9 },
                                          SDADC0_VDA   => { Reg => 535, Pos => 0, Val => 16 },
                                          SDADC1_VDA   => { Reg => 535, Pos => 0, Val => 17 },
                                          SDADC2_VDA   => { Reg => 535, Pos => 0, Val => 18 },
                                          SDADC3_VDA   => { Reg => 535, Pos => 0, Val => 19 },
                                          SDADC4_VDA   => { Reg => 535, Pos => 0, Val => 20 },
                                          SDADC5_VDA   => { Reg => 535, Pos => 0, Val => 21 },
                                          ARU_ADR      => { Val => 0x018 },
                                        },
                               },
                     TIM3   => { CH0 => { 0            => { Reg => 536, Pos => 0, Val =>  0 },
                                          PC_03        => { Reg => 536, Pos => 0, Val =>  1 },
                                          PC_02        => { Reg => 536, Pos => 0, Val =>  2 },
                                          PA_03        => { Reg => 536, Pos => 0, Val =>  3 },
                                          PD_05        => { Reg => 536, Pos => 0, Val =>  4 },
                                          PG_15        => { Reg => 536, Pos => 0, Val =>  5 },
                                          PD_00        => { Reg => 536, Pos => 0, Val =>  6 },
                                          PM_08        => { Reg => 536, Pos => 0, Val =>  7 },
                                          PJ_10        => { Reg => 536, Pos => 0, Val =>  8 },
                                          ARU_ADR      => { Val => 0x019 },
                                        },
                                 CH1 => { 0            => { Reg => 537, Pos => 0, Val =>  0 },
                                          PC_01        => { Reg => 537, Pos => 0, Val =>  1 },
                                          PC_00        => { Reg => 537, Pos => 0, Val =>  2 },
                                          PD_08        => { Reg => 537, Pos => 0, Val =>  3 },
                                          PE_08        => { Reg => 537, Pos => 0, Val =>  4 },
                                          PE_12        => { Reg => 537, Pos => 0, Val =>  5 },
                                          PM_07        => { Reg => 537, Pos => 0, Val =>  6 },
                                          PJ_11        => { Reg => 537, Pos => 0, Val =>  7 },
                                          ARU_ADR      => { Val => 0x01A },
                                        },
                                 CH2 => { 0            => { Reg => 538, Pos => 0, Val =>  0 },
                                          PE_00        => { Reg => 538, Pos => 0, Val =>  1 },
                                          PF_06        => { Reg => 538, Pos => 0, Val =>  2 },
                                          PE_09        => { Reg => 538, Pos => 0, Val =>  3 },
                                          PH_09        => { Reg => 538, Pos => 0, Val =>  4 },
                                          PC_15        => { Reg => 538, Pos => 0, Val =>  5 },
                                          PJ_13        => { Reg => 538, Pos => 0, Val =>  6 },
                                          ARU_ADR      => { Val => 0x01B },
                                        },
                                 CH3 => { 0            => { Reg => 539, Pos => 0, Val =>  0 },
                                          PE_01        => { Reg => 539, Pos => 0, Val =>  1 },
                                          PF_07        => { Reg => 539, Pos => 0, Val =>  2 },
                                          PH_11        => { Reg => 539, Pos => 0, Val =>  3 },
                                          PA_02        => { Reg => 539, Pos => 0, Val =>  4 },
                                          PH_08        => { Reg => 539, Pos => 0, Val =>  5 },
                                          PC_14        => { Reg => 539, Pos => 0, Val =>  6 },
                                          PJ_12        => { Reg => 539, Pos => 0, Val =>  7 },
                                          ARU_ADR      => { Val => 0x01C },
                                        },
                                 CH4 => { 0            => { Reg => 540, Pos => 0, Val =>  0 },
                                          PE_02        => { Reg => 540, Pos => 0, Val =>  1 },
                                          PI_14        => { Reg => 540, Pos => 0, Val =>  2 },
                                          PF_15        => { Reg => 540, Pos => 0, Val =>  3 },
                                          PA_01        => { Reg => 540, Pos => 0, Val =>  4 },
                                          PH_07        => { Reg => 540, Pos => 0, Val =>  5 },
                                          PC_13        => { Reg => 540, Pos => 0, Val =>  6 },
                                          PJ_15        => { Reg => 540, Pos => 0, Val =>  7 },
                                          ARU_ADR      => { Val => 0x01D },
                                        },
                                 CH5 => { 0            => { Reg => 541, Pos => 0, Val =>  0 },
                                          PD_12        => { Reg => 541, Pos => 0, Val =>  1 },
                                          PI_15        => { Reg => 541, Pos => 0, Val =>  2 },
                                          PE_06        => { Reg => 541, Pos => 0, Val =>  3 },
                                          PA_12        => { Reg => 541, Pos => 0, Val =>  4 },
                                          PD_03        => { Reg => 541, Pos => 0, Val =>  5 },
                                          PC_12        => { Reg => 541, Pos => 0, Val =>  6 },
                                          PJ_14        => { Reg => 541, Pos => 0, Val =>  7 },
                                          PJ_06        => { Reg => 541, Pos => 0, Val =>  8 },
                                          ARU_ADR      => { Val => 0x01E },
                                        },
                                 CH6 => { 0            => { Reg => 542, Pos => 0, Val =>  0 },
                                          PD_13        => { Reg => 542, Pos => 0, Val =>  1 },
                                          PG_13        => { Reg => 542, Pos => 0, Val =>  2 },
                                          PE_07        => { Reg => 542, Pos => 0, Val =>  3 },
                                          PA_13        => { Reg => 542, Pos => 0, Val =>  4 },
                                          PD_02        => { Reg => 542, Pos => 0, Val =>  5 },
                                          PC_11        => { Reg => 542, Pos => 0, Val =>  6 },
                                          PK_13        => { Reg => 542, Pos => 0, Val =>  7 },
                                          PL_14        => { Reg => 542, Pos => 0, Val =>  8 },
                                          PJ_07        => { Reg => 542, Pos => 0, Val =>  9 },
                                          ARU_ADR      => { Val => 0x01F },
                                        },
                                 CH7 => { 0            => { Reg => 543, Pos => 0, Val =>  0 },
                                          PE_03        => { Reg => 543, Pos => 0, Val =>  1 },
                                          PG_14        => { Reg => 543, Pos => 0, Val =>  2 },
                                          PD_04        => { Reg => 543, Pos => 0, Val =>  3 },
                                          PA_00        => { Reg => 543, Pos => 0, Val =>  4 },
                                          PD_01        => { Reg => 543, Pos => 0, Val =>  5 },
                                          PC_10        => { Reg => 543, Pos => 0, Val =>  6 },
                                          PK_12        => { Reg => 543, Pos => 0, Val =>  7 },
                                          PL_15        => { Reg => 543, Pos => 0, Val =>  8 },
                                          PJ_05        => { Reg => 543, Pos => 0, Val =>  9 },
                                          ARU_ADR      => { Val => 0x020 },
                                        },
                               },
              );


  # do the translation to IFX port (this is done in the upper part of the table)
  if ($locConnection_s =~ m/P(ORT_)?(\D+)_0?(\d+)/)
  {
    # work on local, reduced copy
    my $xPin_s = "P$2\[$3\]";
    my $locIoTable_s = $xIoTable_s;
    $xPin_s = quotemeta $xPin_s;       # escape [ and ]
    $locIoTable_s =~ s/(.+)#\sTIM\sinput\stable.+/$1/g;
    $locIoTable_s =~ m/\s.(\d+\.\d+)\s+$xPin_s\s+.+/;
    $IfxPort_s = $1;
  }

  # adjust $locConnection_s
#print "1: $locConnection_s --> ";
  $locConnection_s =~ s/P(ORT_)?([A-Z])_(\d+)/P$2_$3/;
#print "$locConnection_s\n";
  # tolerate missing 0s for port pin numbers < 10
  if ($locConnection_s =~ m/(P[A-Z])_0?(\d+)/)
  {
    if ( $2 < 10 )
    {
      $locConnection_s = $1."_0".$2;
    }
  }
#print "intern: $locModule_s / $locChannel_s / $locConnection_s\n";
  if ( exists($xGetTimChsel_h{$locModule_s}{$locChannel_s}{$locConnection_s}{Val}) )
  {
    %dataInp_h = %{$xGetTimChsel_h{$locModule_s}{$locChannel_s}{$locConnection_s}};
    $dataInp_h{IfxPort} = $IfxPort_s;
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

  $xGtmNumCheck_h{GTM}{Rvsn}       =        105;            # GTM revision 1.5.5 for Dev3 Cut2
  $xGtmNumCheck_h{GTM}{Address}    = 0xFFD00000;            # GTM base address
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


sub GetEclkConn()
{
  my $numEclk_s = $_[0];
  my $xPort_s;

  $xPort_s = "PORT_F_08" if ($numEclk_s == 0);
  $xPort_s = "PORT_A_15" if ($numEclk_s == 1);
  $xPort_s = "PORT_C_10" if ($numEclk_s == 2);

  return $xPort_s;
}

# anonymous function, don't delete
{
  1;
}
