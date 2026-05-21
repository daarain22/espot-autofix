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
# ST Device 3+ GTM I/O matrix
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
  my $locConn_s      = $_[1];      # PORT_A_01, DSPI_4_0, SARADC_0_INJ, SARADC_1_START, SDADC0, SDADC_4_DAMINT
#                      $_[2]       # $ptrCpuType_pch not used
  my $path_scripts_s = $_[3];
  my $locReg_s       = "";
  my $locVal_s       = "";
  my $IfxPort_s      = "undef";
  my $xIoTable_s     = rba_Gtm_ActMachineType_Siul::GetIoTable();

  # modify connection to JDP table needs, escape non letter chars with quotemeta
  $locOrigin_s =~ s/CH//;
  # check for a negated output connection request like:
  #  - PORT_C_04N
  #  - SARADC_0_STARTN
  if ( $locConn_s =~ m/.+N$/ )
  {
    # remove the 'N' from the origin and add it to the source
    $locConn_s   =~ s/(.+)N$/$1/;
    $locOrigin_s .= "N";
  }
  $locConn_s =~ s/^P(ORT_)?(\D+)_0?(\d+)/P$2\[$3\]/;
  $locConn_s = quotemeta $locConn_s;

#print "\n2: locConnection_s: $locOrigin_s / $locConn_s / ";

  # check what kind of connection is required (Port or other)
  if ( $locConn_s =~ m/^P\D+\.*/ )
  {
#print "\n\nPort: locConnection_s: $locOrigin_s / $locConn_s / ";
    # extract port piece for faster processing (from 'PX[y]  MSCR' to 'PX[y] MSCR')
    # $xIoTable_s =~ s/\s+(\d+\.\d+\s+$locConn_s.+?\d+\.\d+\s+P\D\[\d+\]).+/$1/s;
    if ($xIoTable_s =~ m/\s+(\d+\.\d+\s+$locConn_s.+?\d+\.\d+\s+P\D\[\d+\]\s+\d+\s+).+/s)
    {
      $xIoTable_s = $1;
#print "[BEGIN xPortTable_s]: $xIoTable_s [END xPortTable_s]\n";
      # check if origin and connection are part of the extraction
      if ( ($xIoTable_s =~ m/$locConn_s/) && ($xIoTable_s =~ m/$locOrigin_s/) )
      {
        # now extract IfxPort, MSCR register number and SSS bitfield contents
        $xIoTable_s =~ m/(\d+\.\d+)\s+$locConn_s\s+?(\d+).+(\d+)_(\d+)\s+$locOrigin_s.+/sg;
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
    if ($locConn_s =~ m/SDADC/)
    {
      # SDADC2         -> SDADC2_DMAINT (also accept this old style, process like a DMAINT request)
      $locConn_s =~ s/SDADC(\d+)/SDADC_$1_DMAINT/;
      # SDADC_2_DMAINT -> ADCSD_DIG_2,  DMA_INTERN
      # SDADC_2_MUXADV -> ADCSD_DIG_2,  MUX_ADV
      $locConn_s =~ m/SDADC_(\d+)_(DMAINT|MUXADV)/;
      $Conn1_s   = "ADCSD_DIG_$1";
      $Conn2_s   = $2;
      $Conn2_s   = "MUX_ADV"   if ($Conn2_s eq "MUXADV");
      $Conn2_s   = "DMA_INTEN" if ($Conn2_s eq "DMAINT");
    }
    elsif ($locConn_s =~ m/SARADC/)
    {
      # SARADC_5_INJ     -> ADCSAR_DIG_5,   IND_INJECTION_TRG
      # SARADC_5_START   -> ADCSAR_DIG_5,   IND_START_TRG
      # SARADC_B_INJ     -> ADCSAR_DIG_B,   IND_INJECTION_TRG
      # SARADC10_3_INJ   -> ADCSAR10_DIG_3, IND_INJECTION_TRG
      # SARADC10_3_START -> ADCSAR10_DIG_3, IND_INJECTION_TRG
      $locConn_s =~ m/(SARADC|SARADC10)_(\d+|\D)_(INJ|START|NORM)/;
      $Conn1_s = "$1_DIG_$2";
      $Conn2_s = $3;
      $Conn1_s =~ s/SARADC/ADCSAR/;
      $Conn2_s = "IND_INJECTION_TRG" if ($Conn2_s =~ m/INJ/);
      $Conn2_s = "IND_START_TRG"     if ($Conn2_s =~ m/START/);
      $Conn2_s = "IND_START_TRG"     if ($Conn2_s =~ m/NORM/);
    }
    elsif ($locConn_s =~ m/DSPI/)
    {
      # DSPI_4_4 -> DSPI_4, DSI4
      $locConn_s =~ m/DSPI_(\d+)_(\d+)/;
      $Conn1_s   = "DSPI_$1";
      $Conn2_s   = "DSI$2";
    }

#print "new: $Conn1_s / $Conn2_s / $locOrigin_s\n";

    # extract lower (input) part, drop the firt part
    $xIoTable_s =~ s/.+#\sTIM\sinput\stable(.+)/$1/s;
    # check if connection target exists
    if ( $xIoTable_s =~ m/$Conn1_s\s+$Conn2_s/ )
    {
      # extract TIM/SDADC/SARADC/DSPI block and MSCR register
      $xIoTable_s =~ s/.+($Conn1_s\s+$Conn2_s\s+MSCR\[(\d+)\].+?)MSCR.+/$1/s;
      $locReg_s   = $2;
#print "\n\nPort: locConnection_s: $locOrigin_s / $locConn_s / ";
#print "[BEGIN xPortTable_s]: $xIoTable_s [END xPortTable_s]\n";

      # now scan each line and extract SSS bitfield content
      #                     .*DSPI_4\s+DSI0\s+\d+.+?(\d+)_(\d+)\s+GTM\s+TOM0_1.*
      #      this \s+ (***) is required to distinguish between 'N' and 'none-N' connections! -->  ***
      if ( $xIoTable_s =~ m/.*$Conn1_s\s+$Conn2_s\s+MSCR\[\d+\].+?(\d+)_(\d+)\s+GTM\s+$locOrigin_s\s+.*/s )
      {
        $locVal_s = oct("0b".$1.$2);
      }
#print "\nresult: $locReg_s / $locVal_s\n";
#exit if ($Conn1_s =~ m/ADCSAR_DIG_1/);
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
sub GetTimInpData ()
{
  my %xGetTimChsel_h;
  my $locModule_s     = $_[0];                  # TIM3
  my $locChannel_s    = $_[1];                  # CH4
  my $locConnection_s = $_[2];
  my $xPort_s;
  my $xPin_s;
  my $path_scripts_s  = $_[3];
  my %dataInp_h       = ();
  my $Reg_s;
  my $Sss_s;
  my $IfxPort_s       = "undef";
  my $xIoTable_s      = rba_Gtm_ActMachineType_Siul::GetIoTable();
  # modify connection to JDP table needs, split connection for easier serach
  # PORT_A_09     -> IO_PAD             PA[9]
  # SDADC5_WLT    -> SDADC_5            WATCHDOG_LIMIT_TRIGGER
  # SARADC0_WLT0  -> SARADC_0           WATCHDOG_LIMIT_TRIGGER 0
  # SDADC4_VDA    -> SDADC_4            VALID_DATA_AVAILABLE
  $locChannel_s    =~ s/CH//;
  if ($locConnection_s =~ m/P(ORT_)?(\D+)_0?(\d+)/)
  {
    $xPort_s = "I/O-Pad";
    $xPin_s  = "P$2\[$3\]";
  }
  if ($locConnection_s =~ m/SDADC(\d+)_WLT/)
  {
    $xPort_s = "ADCSD_DIG_$1";
    $xPin_s  = "WATCHDOG_LIMIT_TRIGGER";
  }
  if ($locConnection_s =~ m/SDADC(\d+)_VDA/)
  {
    $xPort_s = "ADCSD_DIG_$1";
    $xPin_s  = "VALID_DATA_AVAILABLE";
  }
  if ($locConnection_s =~ m/SARADC(\d+)_WLT(\d+)/)
  {
    $xPort_s = "ADCSAR_DIG_$1";
    $xPin_s  = "WATCHDOG_LIMIT_TRIGGER_$2";
  }
  # escape non letter chars with quotemeta
  $xPort_s = quotemeta $xPort_s;
  $xPin_s  = quotemeta $xPin_s;

  # do the translation to IFX port (this is done in the upper part of the table)
  if ($xPort_s =~ m/Pad/)
  {
    # work on local, reduced copy
    my $locIoTable_s = $xIoTable_s;
#    $locIoTable_s =~ s/(.+)#\sTIM\sinput\stable.+/$1/g;
    $locIoTable_s =~ m/\s.(\d+\.\d+)\s+$xPin_s\s+.+/;
    $IfxPort_s = $1;
  }

  # extract lower (input) part, drop the firt part
#  $xIoTable_s =~ s/.+#\sTIM\sinput\stable(.+)/$1/g;

  # extract TIM block and MSCR register
  $xIoTable_s =~ s/.+(GTM\s+${locModule_s}_$locChannel_s\s+MSCR\[(\d+)\].+?GTM).+/$1/s;
  $Reg_s      = $2;

  # now scan each line and extract SSS bitfield content
  if ( $xIoTable_s =~ m/.+\s+(\d+)_(\d+)\s+$xPort_s\s+$xPin_s.+/ )
  {
    $Sss_s = oct("0b".$1.$2);
    %dataInp_h = ( Reg => $Reg_s, Pos => 0, Val => $Sss_s, IfxPort => $IfxPort_s );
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

  $xGtmNumCheck_h{GTM}{Rvsn}       =        300;            # GTM revision 3.0.3 for ST Dev3 Cut1
  $xGtmNumCheck_h{GTM}{Address}    = 0xF7D00000;            # GTM base address
  $xGtmNumCheck_h{DTM}{Modules}    =         16;            # number of ATOM channels per ATOM module
  $xGtmNumCheck_h{DTM}{Channels}   =          4;            # number of ATOM channels per ATOM module
  %{$xGtmNumCheck_h{DTM}{Instances}} = map { $_ => 1 } (0, 1, 4, 5, 8, 9, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33);    # existing DTM
  $xGtmNumCheck_h{TIM}{Modules}    =          5;            # number of TIM modules
  $xGtmNumCheck_h{TIM}{Channels}   =          8;            # number of TIM channels per TIM module
  $xGtmNumCheck_h{TOM}{Modules}    =          4;            # number of TOM modules
  $xGtmNumCheck_h{TOM}{Channels}   =         16;            # number of TOM channels per TOM module
  $xGtmNumCheck_h{ATOM}{Modules}   =          5;            # number of ATOM modules
  $xGtmNumCheck_h{ATOM}{Channels}  =          8;            # number of ATOM channels per ATOM module
  $xGtmNumCheck_h{MCS}{Modules}    =          5;            # number of MCS sequencers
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
  $xGtmNumCheck_h{ARU}{RttFactor}  =         86;            # ARU round trip time factor
  $xGtmNumCheck_h{Num}{Pb}         = scalar @{$xPbVar_pa};  # number of Pb variants
  @{$xGtmNumCheck_h{Pb}{Vars}}     = @{$xPbVar_pa};         # array of Pb variant names

  return %xGtmNumCheck_h;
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
