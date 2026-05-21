use strict;
use warnings;

package rba_Gtm_Mcs;

sub McsAsm
{
  my $xSrcFile_s  = $_[0];
  my $xOutDir_s   = $_[1];
  my $xAsmDir_s   = $_[2];
  my $xRprtDir_s  = $_[3];
  my $xPbVar_s    = $_[4];
  my $xNumMod_s   = $_[5];
  my $xCpuType_ph = $_[6];
  my $xArrName_s;
  my $xPathExe_s = $xAsmDir_s."\\rba_Gtm_McsAsm.exe";
  my $xFileNameC_s;
  my $xFileNameH_s;
  my $xFileNameLog_s;
  my $xAsmOut_s;

  $xArrName_s  = "${xPbVar_s}_Mcs${xNumMod_s}Ram_acu32";
  $xFileNameC_s = "${xPbVar_s}_Mcs${xNumMod_s}.c";
  $xFileNameH_s = "${xPbVar_s}_Mcs${xNumMod_s}.h";
  $xFileNameLog_s = "${xPbVar_s}_Mcs${xNumMod_s}.txt";

  # temporal workaround for SDOM file class issue
  if (!(-e $xPathExe_s))
  {
    $xPathExe_s = $xAsmDir_s."\\rba_Gtm_McsAsm_process.exe";
  }

  # call assembler
  # asm-mcs [<options>] <ASMFILE>
  # -o    output file name
  # -ofmt output format is 'c'
  # -odef generate header file with RAM access macros
  # -log  log file name
  # -W    warn always
  # -olbl C-structure name
  # -arch target architecture (mcs24-1)
  # -I    include path for standard *.inc file

  # distinquish between the different GTM architectures
  if  ( $xCpuType_ph->{Device} eq "MCU_RB_ST_UC1_DEV3PLUS_ALL" )
  {
#    print STDOUT "$xPathExe_s -o $xOutDir_s\\$xFileNameC_s -adrmax 0x2FF8 -ofmt c -odef $xOutDir_s\\$xFileNameH_s -log $xRprtDir_s\\$xFileNameLog_s -W -olbl $xArrName_s -arch mcs24-3 -I$xAsmDir_s $xAsmDir_s\\$xSrcFile_s";
    $xAsmOut_s = `$xPathExe_s -o $xOutDir_s\\$xFileNameC_s -adrmax 0x2FF8 -ofmt c -odef $xOutDir_s\\$xFileNameH_s -log $xRprtDir_s\\$xFileNameLog_s -W -olbl $xArrName_s -arch mcs24-3 -I$xAsmDir_s $xOutDir_s\\$xSrcFile_s`;
  }
  else
  {
#    print STDOUT "$xPathExe_s -o $xOutDir_s\\$xFileNameC_s -adrmax 0x2FF8 -ofmt c -odef $xOutDir_s\\$xFileNameH_s -log $xRprtDir_s\\$xFileNameLog_s -W -olbl $xArrName_s -arch mcs24-1 -I$xAsmDir_s $xAsmDir_s\\$xSrcFile_s";
    $xAsmOut_s = `$xPathExe_s -o $xOutDir_s\\$xFileNameC_s -adrmax 0x2FF8 -ofmt c -odef $xOutDir_s\\$xFileNameH_s -log $xRprtDir_s\\$xFileNameLog_s -W -olbl $xArrName_s -arch mcs24-1 -I$xAsmDir_s $xOutDir_s\\$xSrcFile_s`;
  }

#  print "\nxAsmOut_s: $xAsmOut_s\n";

  return $xAsmOut_s;
}

####################################################################################################
# Anonymous function
####################################################################################################
{
  1;
}

