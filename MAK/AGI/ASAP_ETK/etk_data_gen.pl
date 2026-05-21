#############################################################################
#
#                      ROBERT BOSCH GMBH
#                          STUTTGART
#
#                     All rights reserved
#
##############################################################################
#
#  Purpose:      generate interface data for ASAP2-file generation derived from
#                CORE-configuration
#
#  History:
#
#  19-03-2015    CDG-SMT/ESS2 - Wollny
#                Patch CpuType TC29x for XETK-S and EcuTrigRegPollRate for BR-XETK-S1
#  25-11-2014    CDG-SMT/ESA1 - Wollny
#                Add BR-XETK and XETK-S3x support
#  17-06.2014    CDG-SMT/ESA1 - Wollny  
#                Add JDP LFAST support ETK-S21
#  17-06.2014    CDG-SMT/ESA1 - Wollny  
#                Change behaviour generation of performance limits
#  11-06.2014    CDG-SMT/ESA1 - Wollny  
#                Add sorting of Raster
#  19-03-2014    CDG-SMT/ESA1 - Wollny
#                Introduction of XETK support
#  19-04-2013    CDG-SMT/ESA1 - Wollny
#                Introduction DISTAB V17
#  09-05-2012    CDG-SMT/ESA1 - Wollny
#                Introduction XETK AML 2.0 for ETKS20
#  19-04-2007    GS-EC/ESA2 - Wollny
#                Change "DstBereich" to "RamBereich" for Bypass Vector/Channel in RAM
#  19-09-2006    GS-EC/ESA2 - Wollny
#                Introduction of ETK AML V1.7
#  11-07-2005    GS-EC/ESA2 - Wollny
#                generate out of export file
#  30-09-2004    DS/ESQ3 - Aberfeld
#                complete rework, interface changed
#  19-07-2004,   DS/ESQ3 - Aberfeld
#                remove work around for exRAM
#  06-07-2004,   DS/ESQ3 - Aberfeld
#                initial version
#
##############################################################################

use strict;
use File::Copy;

# activate if parsing xml files
#
use XML::Simple;
use Data::Dumper;
use Getopt::Long;

############################################################################
#
# Reading arguments
#
############################################################################

#
# global SWB variables
#
my @swb_argv_callingarguments = @ARGV;

my @swb_all_dcl;
my @swb_all_osp;

my $swb_core_xml_filelist;
my $swb_ecu_type;
my $swb_non_configured_files;
my $swb_adl_file;
my $swb_osp_file;
my $swb_proj_param_file;
my $swb_proj_param_master_file;
my $swb_proj_param_slave_file;
my $swb_addr_map_file;
my $swb_log_file;

my $opt_debug = 0;

my %FeatureSupport = ('XETKS_Datafreeze'        => 0,
                      'XETKS_CalWakeUp'         => 0,
                      'DISTAB_SortEvents'       => 0,
                      'DISTAB_FirstEventInList' => '10ms',
                      #'BR_XETKS'                => 0,
                      );

        

#
#  handling of options
#
my %options = ('corexml=s'         => \$swb_core_xml_filelist,
               'noncfg=s'          => \$swb_non_configured_files,
               'ecutype=s'         => \$swb_ecu_type,
               'adl=s'             => \$swb_adl_file,
               'osp=s'             => \$swb_osp_file,
               'prjparam=s'        => \$swb_proj_param_file,
               'prjparammaster=s'  => \$swb_proj_param_master_file,
               'prjparamslave=s'   => \$swb_proj_param_slave_file,
               'addrmap=s'         => \$swb_addr_map_file,
               'log=s'             => \$swb_log_file,
               'optionsfile=s'     => \&optionsfile,
               'h!'                => \&help
              );

help()
  unless $ARGV[0];
if (! GetOptions( %options)) {
  die "\n" .
      "*** FAILURE: Error during reading the command options of '$0'\n" .
      "Please use option --h for a description of the options\n" .
      "error status: " . warn();
}

open( LOG_FILE, ">$swb_log_file" ) or mydie( "Can not open: $swb_log_file : $!" );

#
# Save calling arguments in Logfile
#
print LOG_FILE "$0: @swb_argv_callingarguments\n\n";


#
# Retrieve the location path of this running script
#
my $swb_agi_pathname = $0;
$swb_agi_pathname =~ s:/[^/]*$::;


###################################################################################################
########################## Start of AGI part ######################################################
###################################################################################################

#
# Global AGI variables
#


my $CALIB_PROT = "ETK";
my $EDC17_EPA = "edc17_EpA";

my $Etk_AmlVersion = "ETK_XETK_AML_VERSION_2_0_0";


my $distab_CODE_CHK_DATA    = '';
my $distab_DISTAB_VERSION   = '';
my $distab_CODE_CHK_RAM     = '';
my $distab_CODE_CHK_LEN     = '';
my $distab_AD_TRIGGER_SEG   = '';
my $distab_BYTEORDER        = '';
my $distab_INTERFACE_SPEED  = '';
my $distab_DATMOD           = '';

my %varDISTAB = ();
my %varETKS   = ();
my $MachineType = "";

my $etkagi_osp = "";
my $etkagi_osp_filename ="etk_agi.osp";

my $etkagi_osp_parameter = "";
my $etkagi_osp_asapgfm = "";
my $etkagi_osp_asapcalimfm = "";
my $etkagi_osp_asapmemfm = "";

############################################################################
#
#  AGI:  generate or copy etk_project_param.dcl
#
############################################################################

SWITCH: {
   if( $swb_ecu_type eq "SINGLE" ) {
      write_project_param_file ( $swb_proj_param_file );

      last SWITCH;
   }
   if( $swb_ecu_type eq "MASTER_SLAVE" ) {
      write_project_param_file ( $swb_proj_param_master_file );
      write_project_param_file ( $swb_proj_param_slave_file );

      last SWITCH;
   }
   mydie( "Could not find out ECU type: $swb_ecu_type\n" );
}


#######################################################################################
#
#  AGI:  read memory layout from Core Config Exporter
#
#######################################################################################

open(XML_FILELIST, "<$swb_core_xml_filelist" ) || mydie( "Can not open $swb_core_xml_filelist\n");

my $xmlfile;
my @sectionArr;
my $config;
my $found        = 0;
my $found_distab = 0;
my $found_etks   = 0;
my $byteorder    = "";

while( <XML_FILELIST>)
{
    chomp( );
    $xmlfile = $_;
    $config = XMLin( $xmlfile );
#    print Dumper($config);
    if (defined $config->{CFGEXP}->{CFGEXP_SEC})
    {
        $found = 1;

    }
    if (defined $config->{CFGEXP}->{CFGEXP_ENDIAN_TYPE})
    {
        if ($config->{CFGEXP}->{CFGEXP_ENDIAN_TYPE} eq "LittleEndian")
        {
            $byteorder = "BYTE_ORDER_MSB_LAST";
        }
        elsif ($config->{CFGEXP}->{CFGEXP_ENDIAN_TYPE} eq "BigEndian")
        {
            $byteorder = "BYTE_ORDER_MSB_FIRST";
        }
        else
        {
            mydie( "Can not identify ".$byteorder.", only LittleEndian and BigEndian allowed " );
        }
    }
    else
    {
        mydie( "CFGEXP_ENDIAN_TYPE not defined" );
    }

    
    if (ref($config->{CFGEXP}->{CFGEXP_INTERFACE}) ne 'ARRAY')
    {
        if (defined $config->{CFGEXP}->{CFGEXP_INTERFACE}->{CFGEXP_DISTAB})
        {
            %varDISTAB = %{$config->{CFGEXP}->{CFGEXP_INTERFACE}->{CFGEXP_DISTAB}};
            $found_distab = 1;
        }
        if (defined $config->{CFGEXP}->{CFGEXP_INTERFACE}->{CFGEXP_ETKS})
        {
            %varETKS = %{$config->{CFGEXP}->{CFGEXP_INTERFACE}->{ETKS}};
            $found_etks = 1;
        }

    }
    else
    {
        # access on arry when serveral elements are merged
        foreach my $arrelem (@{$config->{CFGEXP}->{CFGEXP_INTERFACE}})
        {
            if (defined $arrelem->{CFGEXP_DISTAB})
            {
                %varDISTAB = %{$arrelem->{CFGEXP_DISTAB}};
                $found_distab = 1;
            }

            if (defined $arrelem->{CFGEXP_ETKS})
            {
                %varETKS = %{$arrelem->{CFGEXP_ETKS}};
                $found_etks = 1;
            }
        }

    }

}


close(XML_FILELIST);
mydie( "Can not find memory layout description in files of list \"$swb_core_xml_filelist\"\n" ) if( ! $found );

@sectionArr = $config->{CFGEXP}->{CFGEXP_SEC};
#print $found_etks;
# extract exported calibration methods for ETKs

my @calibHandles = ();
my %calibOMD2 = ();
#debug (\$config->{CFGEXP}->{CFGEXP_CALIBRATION_METHOD_EMURAM}, '');
if(exists $config->{CFGEXP}->{CFGEXP_CALIBRATION_METHOD_EMURAM})
{
    my $ct = 0;
    foreach my $myCalibMethodEmuRam (@{$config->{CFGEXP}->{CFGEXP_CALIBRATION_METHOD_EMURAM}})
    {
        if (exists $myCalibMethodEmuRam->{CFGEXP_CALIBRATION_HANDLE_EMURAM})
        {
            @calibHandles = @{$myCalibMethodEmuRam->{CFGEXP_CALIBRATION_HANDLE_EMURAM}};
        }
        if (exists $myCalibMethodEmuRam->{CFGEXP_CALIBRATION_HANDLE_DYNEMURAM})
        {
            %calibOMD2 = %{$myCalibMethodEmuRam->{CFGEXP_CALIBRATION_HANDLE_DYNEMURAM}}
        }
        #print $ct."\n";
        $ct++;
    }
#    @calibHandles = @{$config->{CFGEXP}->{CFGEXP_CALIBRATION_METHOD_EMURAM}->{CFGEXP_CALIBRATION_HANDLE_EMURAM}};
}
#debug (\@calibHandles, '');
#debug (\%calibOMD2, '');

############################################################################
#
# AGI:  generate or copy etk_addr_map.dcl
#
############################################################################

open(ETK_ADDR_MAP, ">$swb_addr_map_file" ) or mydie( "Can not open ETK_addr_map_file: $swb_addr_map_file : $!" );

print ETK_ADDR_MAP << "EOT";
// ----------------------------------------------------------------------------
//
// purpose: definition of ETK specific address mapping
//
// ----------------------------------------------------------------------------

oeffneEpromAufbau($EDC17_EPA)
kdoOTypCheck(EpA, exit)
EOT



my $i = 0;
my $j = 0;
my $k = 0;
my $l = 0;
my $tempAdr="";

my $secelem="";
my $secvalue="";

foreach $secelem (@sectionArr) {
        my $secname=$secelem;
        foreach $secvalue (@$secname) {

                # if  Flash and Data -> Dst Datenstand
                if( $secvalue->{CFGEXP_MEMTYPE} =~ /Flash/ && $secvalue->{CFGEXP_PROGTYPE} =~ /Data/ )
                {
                    # print ETK_ADDR_MAP  "setzeMapAdresse(Dst, $i, $secvalue->{CFGEXP_MAP}, $CALIB_PROT )\n";
                    print ETK_ADDR_MAP  "setzeMapAdresse(Dst, $i, 0x3, $CALIB_PROT )\n";
                    $i++;
                }
                # if Flash and Data -> Pst Programmstand
                elsif( ($secvalue->{CFGEXP_MEMTYPE} =~ /Flash/) && ($secvalue->{CFGEXP_PROGTYPE} =~ /Code/))
                {
                    # print ETK_ADDR_MAP "setzeMapAdresse(Pst, $j, $secvalue->{CFGEXP_MAP}, $CALIB_PROT )\n";
                    print ETK_ADDR_MAP "setzeMapAdresse(Pst, $j, 0x4, $CALIB_PROT )\n";
                    $j++;
                }
                elsif( ($secvalue->{CFGEXP_MEMTYPE} =~ /Flash/) && ($secvalue->{CFGEXP_PROGTYPE} =~ /Reserved/))
                {
                    if ( $secvalue->{CFGEXP_IBNAME} =~ /DS(\d+)_SIG/i )
                    {
                        print ETK_ADDR_MAP "setzeMapAdresse(Pst, $j, 0x1, $CALIB_PROT )\n";
                    }
                    else
                    {
                        print ETK_ADDR_MAP "setzeMapAdresse(Pst, $j, 0, $CALIB_PROT )\n";
                    }
                    $j++;
                }
                elsif( $secvalue->{CFGEXP_MEMTYPE} =~ /Ram/ ) {
                    # print ETK_ADDR_MAP "setzeMapAdresse(Ram, $k, $secvalue->{CFGEXP_MAP}, $CALIB_PROT )\n";
                    print ETK_ADDR_MAP "setzeMapAdresse(Ram, $k, 0x0, $CALIB_PROT )\n";
                    $k++;
                }
                else
                {
                    mydie( "Can not identify $secvalue->{CFGEXP_MEMTYPE}" );
                }
        }
}


print ETK_ADDR_MAP << "EOT";


vater()
schliesseEpromAufbau(j)
EOT

close(ETK_ADDR_MAP);
file_generated( $swb_addr_map_file );

############################################################################
#
#  AGI:  open template etk_agi.osp
#
############################################################################


open(OSPTemp, "< $swb_agi_pathname/$etkagi_osp_filename")
     or conf_process::Exit("template file $swb_agi_pathname/$etkagi_osp_filename not existing");
{
    local $/;
    $etkagi_osp =<OSPTemp>;
}
close(OSPTemp);

#print $etkagi_osp;

############################################################################
#
#  AGI:  generate or copy etk.osp
#
############################################################################

print LOG_FILE "No CFGEXP_DISTAB found in core export. Empty etk_agi.osp generated\n" if $found_distab == 0;
print LOG_FILE "No CFGEXP_ETKS found in core export. Empty etk_agi.osp generated\n" if $found_etks == 0;
if (($found_distab == 0) || ($found_etks == 0))
{
    write_empty_osp_file( $swb_osp_file );
}

if (($found_distab != 0) && ($found_etks != 0))
{
    print LOG_FILE "CFGEXP_DISTAB found, generate etk_agi.osp\n";
    print LOG_FILE "CFGEXP_ETKS found, generate etk_agi.osp\n";
    write_osp_file( $swb_osp_file );
}
###################################################################################################
########################## End of AGI part of this script #########################################
###################################################################################################


write_nonconfigured_files( );
close( LOG_FILE );
exit(0);


##################################################################
#
# SWB utilities
#
##################################################################

# ------------------------------------------------------------------------------
# give message to SWB that one or more file's have not been generated but have been copied
# (needed for Code Sharing)
#

#
# write previous collected filelists in perl hash for SWB
#
sub write_nonconfigured_files {
   my $file;
   my $i;
   my $num;

   open( NONCFG_FILE, ">>$swb_non_configured_files" ) or mydie( "Can not open: $swb_non_configured_files : $!" );

   if( @swb_all_osp > 0 || @swb_all_dcl > 0 ) {
      print NONCFG_FILE "\'$0\' =>\n\n\t\{\n";
   }

   if( @swb_all_osp > 0 ) {
      print NONCFG_FILE "\t\'OSP_FILES\' =>\n\t\t\[\n";

      $num = @swb_all_osp;
      $i = 0;
      for $file ( @swb_all_osp ) {
         $i++;
         print NONCFG_FILE "\t\t\'$file\'";
         if( $i < $num) {
            print NONCFG_FILE ",\n";
         }
         else  {
            print NONCFG_FILE "\n\t\t\],\n";
         }
      }
   }
   if( @swb_all_dcl > 0 ) {
      print NONCFG_FILE "\t\'AGI_IMP_DCL_FILES\' =>\n\t\t\[\n";

      $num = @swb_all_dcl;
      $i = 0;
      for $file ( @swb_all_dcl ) {
         $i++;
         print NONCFG_FILE "\t\t\'$file\'";
         if( $i < $num) {
            print NONCFG_FILE ",\n";
         }
         else  {
            print NONCFG_FILE "\n\t\t\],\n";
         }
      }

   }
   if( @swb_all_osp > 0 || @swb_all_dcl > 0 ) {
      print NONCFG_FILE "\t\},\n";
   }
   close( NONCFG_FILE );
}

#
# ------- copy file from CC to SWB tmp if cannot generate it --------
#
sub file_generated {
   my ($tmp_file) = @_;

   print LOG_FILE "generated $tmp_file\n";

}

# ------- copy file from AGI environment to SWB tmp if cannot be generated --------
sub copy_file {
   my ($tmp_file) = @_;

   # get the filename
   my @arr = split( "/", $tmp_file );
   my $num = @arr;
   my $filename = $arr[$num-1];

   my $cc_file = $swb_agi_pathname . "/" . $filename;

   #remark !!!:
   #copy( $addr_map_not_generated, $addr_map_file ) || mydie( "Can not copy $addr_map_not_generated to $addr_map_file\n" );
   #$str = "attrib -r " .  $addr_map_file;
   #system( $str ) == 0 || mydie( "Can not change access rights of $addr_map_file.\n$str failed $?\n");

   # copy the file
   open (INFILE, "<$cc_file") || mydie( "Can not read $cc_file" );
   binmode INFILE;
   my $content = join('', <INFILE>);
   close(INFILE);

   open(OUTFILE, ">$tmp_file") || mydie( "Can not write to $tmp_file" );
   binmode OUTFILE;
   print OUTFILE $content;
   close(OUTFILE);

   #
   # Collect all copied files in lists
   #
   #
   SWITCH: {
      if( $filename =~ /\.osp$/ ) {
         push( @swb_all_osp, $tmp_file );
         last SWITCH;
      }
      if( $filename =~ /\.dcl$/ ) {
         push( @swb_all_dcl, $tmp_file );

         last SWITCH;
      }
      mydie( "Could not identify file type \"osp\" or \"damos dcl\" file of file: $filename\n" );
   }


   if( $filename =~ /\.osp$/ ) {

   }

   print LOG_FILE "copied $cc_file to $tmp_file\n";
}


sub myprint {
   my( $str ) = @_;
   print "$str";
   print LOG_FILE "$str";
}


sub mydie {
   my( $str ) = @_;
   print STDERR "$0: Error: $str\n";
   print LOG_FILE "$0: Error: $str\n";
   close( LOG_FILE );
   exit( 1 );
}


# ------- Read command line options from a file --------

sub optionsfile {
  my ($optionname, $filename) = @_;

  # Read in command file
  open( OF, "<$filename")
    || die "*** FAILURE: Unable to read command options from file $filename";
  my $content = join('', <OF>);
  close( OF);

  # flatten content into one single line
  $content =~ s/\\\015?\012/ /g;  # join multi-lines
  $content =~ s/\015?\012/ /g;    # replace newlines by blanks

  # Split content of command file into "--option argument" chunks,
  # and push 'em into @ARGV so GetOptions() can handle it
  foreach my $option (split(/--/, $content)) {
    next unless $option =~ /^(\S+)[\s\"\']*(.*?)[\s\"\']*$/;
    push( @ARGV, "--$1");
    push( @ARGV, $2) if $2;
  }
}


# ---------------- description of usage ----------------

sub help {
    print <<"EndOfHelp";

Usage : perl $0 {--corexml <file>}
                {--noncfg <file>}
                {--ecutype <SINGLE | MASTER_SLAVE>}
                {--adl <file>}
                {--osp <file>}
                {--prjparam <file>}
                {--prjparammaster <file>}
                {--prjparamslave <file>}
                {--addrmap <file>}
                {--log <file>}
                {--optionsfile <file>}

        perl $0 --h


OPTIONS
    --corecfg  <file>          list of all xml files generated by Core Config Exporter.

    --noncfg   <file>          add those files which have been copied from AGI directory instead
                               of beeing generated

    --ecutype  <SINGLE | MASTER_SLAVE>  switch to indicate the type of ECU

    --adl      <file>          list of all address of symbols

    --osp      <file>          the DAMOS Teil Objekt Speicher osp file which should be generated/copied

    --prjparam <file>          damos Commandline-file (projectparameter) for Single ECU

    --prjparammaster <file>    damos Commandline-file (projectparameter) for Master/Slave ECUs

    --prjparamslave <file>     damos Commandline-file (projectparameter) for Master/Slave ECUs

    --addrmap       <file>     damos Commandline-file (addressmap)

    --log      <file>          logfile

    --optionsfile <file>       Read additional command line options from a file.

    --h                        Display this help and exit.

EndOfHelp
  exit (0);
}

sub write_osp_file ()
{
    my ($tmp_file) = @_;

    my $osp_infile = '';

    # get the filename
    my @arr = split( "/", $tmp_file );
    my $num = @arr;
    my $filename = $arr[$num-1];

    my $cc_file = $swb_agi_pathname . "/" . $filename;

    open (OSP_FILE, ">$tmp_file") || mydie( "Can not write $cc_file" );

    # Write head of osp

#    print OSP_FILE << "EOT";
#:Kommentar
#############################################################################
#
#                      ROBERT BOSCH GMBH
#                          STUTTGART
#
#                     All rights reserved
#
#############################################################################
#
#  Purpose:     ... ETK ...
#
#  Changings:
#  09.06.2004, DS/ESQ2-Aberfeld:
#              - initial version
#  06.07.2005, GS-EC/ESA2 Wollny
#              - Generation of distab
#
#############################################################################
#
#  Contents:
#
#   0.          OSp Identification
#
#   1.          AgI objects
#   1.4.        usable with ASAP2 v1.3.1, v1.4    Name=ETK
#
#############################################################################
#;
#:Kommentar
#############################################################################
#
#   0.          OSp Identification
#
#############################################################################
#;
#:OId=0001:Typ=OSp:Name=AgI_ETK:!:!:!
#:OSpId=AGI_ETK
#:Gepackt=0
#;
#:Kommentar
#############################################################################
#
#   1.          AgI objects
#
#############################################################################
#;
#:Kommentar
#
#   1.4.        usable with ASAP2 v1.3.1, v1.4
#               matches to AML ETK_1.5.AML (ETAS)
#####################################################################
#;
#:Kommentar
#All of the following parameters may be set at DAMOS++ runtime:
#;
#:OId=1600:Typ=AgI:Name=ETK:!:!:!
#:Aml="\\
#AML is read in at DAMOS++ runtime\\n\\
#\\n\\
#
#"
#
#EOT
    # Write body to osp
    # Write Parameter declarations of Raster

    my $ctRaster = 0;
    my $ctMeasurementRaster = 1;
    my $ctBypassRaster = 100;
    my $DistabType;
    my $CpuVendor;
    debug (\%varDISTAB,'');
    #check distab version
    if (exists $varDISTAB{CFGEXP_DISTAB_VERSION})
    {
        # Possible values: 17 or 13
        $DistabType = $varDISTAB{CFGEXP_DISTAB_VERSION};    
    }
    else
    {        
        $DistabType = '13';    
    }
    
    my %DevParams = %{$varDISTAB{CFGEXP_DISTAB_DEVICE_PARAMS}};
    foreach my $DevParam (@{$DevParams{CFGEXP_DISTAB_DEVICE_PARAM}})
    {
        $etkagi_osp_parameter .= ":StrPar=(DEVPARAMNAME_".$DevParam->{CFGEXP_PARAM_NAME}.",  ".$DevParam->{CFGEXP_PARAM_NAME}.")\n";
        $etkagi_osp_parameter .= ":StrPar=(DEVPARAMVALUE_".$DevParam->{CFGEXP_PARAM_NAME}.",  ".$DevParam->{CFGEXP_PARAM_VALUE}.")\n";
        if($DevParam->{CFGEXP_PARAM_NAME} eq "CpuType")
        {
            
            if($DevParam->{CFGEXP_PARAM_VALUE} =~ /^TC/)
            {
                $CpuVendor = "IFX";
            }
            else
            {
                $CpuVendor = "JDP";
            }
            
        }
    }
    my %XetkDevParams = ();
    my $EtkXetkRef = "ETK_XETK_REF 1";
    
    if (exists $varDISTAB{CFGEXP_DISTAB_XETKDEVICE_PARAMS})
    {
        $EtkXetkRef = "ETK_XETK_REF 1 2 3 4";
    }

    
    if (exists $varDISTAB{CFGEXP_DISTAB_XETKDEVICE_PARAMS})
    {
        %XetkDevParams = %{$varDISTAB{CFGEXP_DISTAB_XETKDEVICE_PARAMS}};
        
   
        foreach my $DevParam (@{$XetkDevParams{CFGEXP_DISTAB_XETKDEVICE_PARAM}})
        {
            $etkagi_osp_parameter .= ":StrPar=(XETKDEVPARAMNAME_".$DevParam->{CFGEXP_PARAM_NAME}.",  ".$DevParam->{CFGEXP_PARAM_NAME}.")\n";
            
            if (($DevParam->{CFGEXP_PARAM_NAME} eq 'CpuType') && ($DevParam->{CFGEXP_PARAM_VALUE} eq 'TC29xED_A') )
            {
                # Patch Cpu Type
                $etkagi_osp_parameter .= ":StrPar=(XETKDEVPARAMVALUE_".$DevParam->{CFGEXP_PARAM_NAME}.",  TC29xED)\n";            
            }
            else
            {
                $etkagi_osp_parameter .= ":StrPar=(XETKDEVPARAMVALUE_".$DevParam->{CFGEXP_PARAM_NAME}.",  ".$DevParam->{CFGEXP_PARAM_VALUE}.")\n";    
            }
            
        }
    }
    if (exists $varETKS{CFGEXP_ETKS_LFAST}{CFGEXP_ETKS_LFAST_ENABLE})    
    {
        if ( $varETKS{CFGEXP_ETKS_LFAST}{CFGEXP_ETKS_LFAST_ENABLE} eq "TRUE")
        {
            foreach my $DevParam (@{$varETKS{CFGEXP_ETKS_LFAST}{CFGEXP_ETKS_LFAST_PARAMS}{CFGEXP_ETKS_LFAST_PARAM}})
            {
                $etkagi_osp_parameter .= ":StrPar=(DEVPARAMNAME_".$DevParam->{CFGEXP_PARAM_NAME}.",  ".$DevParam->{CFGEXP_PARAM_NAME}.")\n";
                $etkagi_osp_parameter .= ":StrPar=(DEVPARAMVALUE_".$DevParam->{CFGEXP_PARAM_NAME}.",  ".$DevParam->{CFGEXP_PARAM_VALUE}.")\n";
            }
        }
    }
    my @RasterSorted = ();
    my @RasterSortedRest = ();
    
    if ($FeatureSupport{DISTAB_SortEvents} != 0)
    { 
        foreach my $raster (@{$varDISTAB{CFGEXP_DISTAB_RASTER}})
        {
            if ($raster->{CFGEXP_NAME} =~ /$FeatureSupport{DISTAB_FirstEventInList}/)
            {
                push @RasterSorted, $raster;
            }
            else
            {
                push @RasterSortedRest, $raster; 
            }
        }
        push @RasterSorted, @RasterSortedRest;
    }
    else
    {
        push @RasterSorted, @{$varDISTAB{CFGEXP_DISTAB_RASTER}};
    }

    foreach my $raster (@RasterSorted)    
    {

        # :StrPar=(A_Name,                   "segment synchronous")
        # :IntPar=(A_ScaleUnit,              103)
        # :IntPar=(A_RepRate,                1)
        # :HexPar=(A_QP_BLOB_VERSION,        0101)
        # :IntPar=(A_HW_Trigger,             1)
        # :NamPar=(A_Trigger_Type,           DIRECT)
        # :IntPar=(A_RasterPriority,         32)
        # :NamPar=(A_Assignment,             MEASUREMENT)
        # :HexPar=(A_TriggerFlag,            0)
        # :IntPar=(A_MaxBytesDisTab,         200)
        # :AdrPar=(A_DisTabAdr,              Distab_A2LTabSeg1_cs)
        # :AdrPar=(A_DisTabValues,           Distab_ChnlSeg1_s)
        # :IntPar=(A_MaxBytesBypassTab,      0)
        # :HexPar=(A_BypassTabAdr,           0)
        # :HexPar=(A_BypassTabValues,        0)
        # :IntPar=(A_MinRasterTime,          500)
        # :IntPar=(A_MaxReadVariables,       100)
        # :IntPar=(A_MaxWriteVariables,      0)


        $etkagi_osp_parameter .= ":StrPar=(".$ctRaster."_Name,                   $raster->{CFGEXP_NAME})\n".
                                 ":IntPar=(".$ctRaster."_ScaleUnit,              $raster->{CFGEXP_CSE_TIMEUNIT})\n".
                                 ":IntPar=(".$ctRaster."_RepRate,                $raster->{CFGEXP_CSE_TIME})\n".
                                 ":IntPar=(".$ctRaster."_HW_Trigger,             $raster->{CFGEXP_TRIGGER_NUMBER})\n";


        
        $etkagi_osp_parameter .= ":IntPar=(".$ctRaster."_RasterPriority,         $raster->{CFGEXP_PRIORITY})\n".
                                 ":NamPar=(".$ctRaster."_Assignment,             $raster->{CFGEXP_RASTER_TYPE})\n";
        $etkagi_osp_parameter .= ":IntPar=(".$ctRaster."_MinRasterTime,          $raster->{CFGEXP_MIN_CYCLE_TIME})\n";
        
        if($raster->{CFGEXP_RASTER_TYPE} eq "MEASUREMENT")
        {
            #$raster->{CFGEXP_MEASUREMENT_RASTER} = $ctMeasurementRaster;
            #$ctMeasurementRaster++;
            $etkagi_osp_parameter .= ":IntPar=(".$ctRaster."_RasterId,      $raster->{CFGEXP_RASTERID})\n";
        }
        
        if ($DistabType eq '13')
        {
            $etkagi_osp_parameter .= ":NamPar=(".$ctRaster."_Trigger_Type,           $raster->{CFGEXP_TRIGGER_TYPE})\n";
            if($raster->{CFGEXP_RASTER_TYPE} eq "BYPASS")
            {
                #$raster->{CFGEXP_MEASUREMENT_RASTER} = $ctBypassRaster;
                #$ctBypassRaster++;
                $etkagi_osp_parameter .= ":IntPar=(".$ctRaster."_RasterId,      $raster->{CFGEXP_RASTERID})\n";
            }
    
            if (!( $raster->{CFGEXP_AD_TRIGGER_FLAG}  =~ /^(0x0|0)$/))
            {
                $etkagi_osp_parameter .= ":AdrPar=(".$ctRaster."_TriggerFlag,            $raster->{CFGEXP_AD_TRIGGER_FLAG})\n";
            }
            else
            {
                $etkagi_osp_parameter .= ":HexPar=(".$ctRaster."_TriggerFlag,            $raster->{CFGEXP_AD_TRIGGER_FLAG})\n";
            }
        
            $etkagi_osp_parameter .= ":IntPar=(".$ctRaster."_MaxBytesDisTab,         $raster->{CFGEXP_MAX_DAQ_BYTE})\n".
                                     ":AdrPar=(".$ctRaster."_DisTabAdr,              $raster->{CFGEXP_AD_DISTAB})\n".
                                     ":AdrPar=(".$ctRaster."_DisTabValues,           $raster->{CFGEXP_AD_CHANNEL})\n".
                                     ":IntPar=(".$ctRaster."_MaxBytesBypassTab,      $raster->{CFGEXP_MAX_BYP_BYTE})\n".
                                     ":HexPar=(".$ctRaster."_BypassTabAdr,           0)\n";

            if (!( $raster->{CFGEXP_AD_BYPDATA}  =~ /^(0x0|0)$/))
            {
                $etkagi_osp_parameter .= ":AdrPar=(".$ctRaster."_BypassTabValues,        $raster->{CFGEXP_AD_BYPDATA})\n";
            }
            else
            {
                $etkagi_osp_parameter .= ":HexPar=(".$ctRaster."_BypassTabValues,        $raster->{CFGEXP_AD_BYPDATA})\n";
            }
        
            
            $etkagi_osp_parameter .= ":IntPar=(".$ctRaster."_MaxReadVariables,       $raster->{CFGEXP_MAX_DAQ_VAR})\n";
            $etkagi_osp_parameter .= ":IntPar=(".$ctRaster."_MaxWriteVariables,      $raster->{CFGEXP_MAX_BYP_BYTE})\n";
        }
        
        if ($DistabType eq '17')
        {
            
            $etkagi_osp_parameter .= ":StrPar=(".$ctRaster."_DistabV17EcuProperty,     ". $raster->{CFGEXP_DISTAB_RASTERPROPERTY}{CFGEXP_DISTAB_RASTERPROPERTY_CORE}." ".
                                                                            $raster->{CFGEXP_DISTAB_RASTERPROPERTY}{CFGEXP_DISTAB_RASTERPROPERTY_VALUE}." ".
                                                                            $raster->{CFGEXP_DISTAB_RASTERPROPERTY}{CFGEXP_DISTAB_RASTERPROPERTY_BYTE}.")\n";        
        }                         
        $ctRaster++;
    }


    # Write Parameter declarations to osp

    # Write Parameter declarations of Interface Description
    # :NamPar=(IF_Speed,                 INTERFACE_SPEED_100MBIT)
    # :IntPar=(DistabType,               13)
    # :HexPar=(DistabDataType,           0122)
    # :HexPar=(ByteOrder,                2)
    # :AdrPar=(TrgSegAdr,                Distab_TriggerSegment_au32)
    # :HexPar=(TrgCfg,                   0)
    # :AdrPar=(CodeChk_PRG_DATA_Adr,     MemLay_CompRefDs0_u32)
    # :IntPar=(CodeChk_PRG_DATA_Len,     4)
    # :AdrPar=(CodeChk_PRG_ExRAM_Adr,    MemLay_CompRefEtk_u32)
    # :IntPar=(CodeChk_PRG_ExRAM_Len,    4)
    # :NamPar=(ErrBehaviour,             PERMANENT_RESET)
    # :AdrPar=(ResDistabMemStartAdr,     __DISTAB_RESERVED_START)
    # :AdrPar=(ResDistabMemLen,          __DISTAB_RESERVED_SIZE)
    # :NamPar=(ResDistabMemLoc,          EXTERN)
    # :NamPar=(ResDistabMemAppl,         MEASUREMENT)
    # :NamPar=(ResDistabMemUse,          CHECKSUM_EXCLUDE_ONLY)

# Wy: Identifier expected from inca ##########################################
    $etkagi_osp_parameter .= ":NamPar=(AML_Version,          $Etk_AmlVersion)\n";

##############################################################################

    $etkagi_osp_parameter .= ":NamPar=(IF_Speed,                 INTERFACE_SPEED_".$varDISTAB{CFGEXP_DISTAB_INTERFACE_SPEED}.")\n".
                             ":IntPar=(DistabType,               $varDISTAB{CFGEXP_DISTAB_VERSION})\n".
                             ":HexPar=(DistabDataType,           $varDISTAB{CFGEXP_DATMOD})\n";                             

# Wy: Identifier expected from inca ##########################################
    $etkagi_osp_parameter .= ":NamPar=(ByteOrder,                ".$byteorder.")\n";
##############################################################################
    if (!( $varDISTAB{CFGEXP_AD_TRIGGER_SEG}  =~ /^(0x0|0)$/))
    {
        $etkagi_osp_parameter .= ":AdrPar=(TrgSegAdr,                $varDISTAB{CFGEXP_AD_TRIGGER_SEG})\n";
    }
    else
    {
        $etkagi_osp_parameter .= ":HexPar=(TrgSegAdr,                $varDISTAB{CFGEXP_AD_TRIGGER_SEG})\n";
    }
    if (exists $varDISTAB{CFGEXP_DISTAB_ETK_CFG})
    {
        $etkagi_osp_parameter .= ":StrPar=(ETK_CFG,                   $varDISTAB{CFGEXP_DISTAB_ETK_CFG})\n";
    }
    else
    {
        $etkagi_osp_parameter .= ":StrPar=(ETK_CFG,                   \"0x10 0x07 0x43 0x00 0x00 0xFF 0xFF\")\n";
    }
    $etkagi_osp_parameter .= ":HexPar=(TrgCfg,                   0)\n".
                            ":AdrPar=(CodeChk_PRG_DATA_Adr,     $varDISTAB{CFGEXP_CODE_CHK_DATA})\n".
                            ":IntPar=(CodeChk_PRG_DATA_Len,     $varDISTAB{CFGEXP_CODE_CHK_LEN})\n".
                            ":AdrPar=(CodeChk_PRG_ExRAM_Adr,    $varDISTAB{CFGEXP_CODE_CHK_RAM})\n".
                            ":IntPar=(CodeChk_PRG_ExRAM_Len,    $varDISTAB{CFGEXP_CODE_CHK_LEN})\n".
                            ":HexPar=(CodeChk_Refresh,          $varDISTAB{CFGEXP_CODE_CHK_REFRESH})\n".
                            ":AdrPar=(CodeChk_Wp,               $varDISTAB{CFGEXP_CODE_CHK_WP})\n".
                            ":NamPar=(ErrBehaviour,             $varDISTAB{CFGEXP_CODE_CHK_ERROR_BEHAVIOR})\n".
                            ":AdrPar=(ResDistabMemStartAdr,     $varDISTAB{CFGEXP_DISTAB_RESERVED}->{CFGEXP_DISTAB_RESERVED_START})\n".
                            ":AdrPar=(ResDistabMemLen,          $varDISTAB{CFGEXP_DISTAB_RESERVED}->{CFGEXP_DISTAB_RESERVED_SIZE})\n".
                            ":NamPar=(ResDistabMemLoc,          EXTERN)\n".
                            ":NamPar=(ResDistabMemAppl,         MEASUREMENT)\n".
                            ":NamPar=(ResDistabMemUse,          CHECKSUM_EXCLUDE_ONLY)\n";

    $etkagi_osp_parameter .= "\n".
                            ":AdrPar=(EtksColdHandStartPatternAdr,   $varETKS{CFGEXP_ETKS_START}{CFGEXP_ETKS_START_AD_PATTERN})\n";
    if (exists  $varETKS{CFGEXP_ETKS_START}{CFGEXP_ETKS_START_WAIT})
    {
        $etkagi_osp_parameter .= ":StrPar=(EtksColdHandStartWait,         $varETKS{CFGEXP_ETKS_START}{CFGEXP_ETKS_START_WAIT})\n";
    }
    $etkagi_osp_parameter .= ":StrPar=(EtksColdHandStartReady,        $varETKS{CFGEXP_ETKS_START}{CFGEXP_ETKS_START_READY})\n".

                            ":IntPar=(EtksCalWakeupPin,              $varETKS{CFGEXP_ETKS_CALWUP}{CFGEXP_ETKS_CALWUP_PIN})\n".
                            ":AdrPar=(EtksCalWakeupPatternAdr,       $varETKS{CFGEXP_ETKS_CALWUP}{CFGEXP_ETKS_CALWUP_AD_PATTERN})\n".
                            ":HexPar=(EtksCalWakeupPattern,          $varETKS{CFGEXP_ETKS_CALWUP}{CFGEXP_ETKS_CALWUP_PATTERN})\n".
                            ":IntPar=(EtksCalWakeupTimeout,          $varETKS{CFGEXP_ETKS_CALWUP}{CFGEXP_ETKS_CALWUP_TIMEOUT})\n".

                            ":AdrPar=(EtksOMDStartAdr,               $varETKS{CFGEXP_ETKS_OMD}{CFGEXP_ETKS_OMD_AD})\n".
                            ":IntPar=(EtksOMDCID,                    $varETKS{CFGEXP_ETKS_OMD}{CFGEXP_ETKS_OMD_CID})\n".
                            ":IntPar=(EtksOMDVersion,                $varETKS{CFGEXP_ETKS_OMD}{CFGEXP_ETKS_OMD_VERSION})\n".
                            ":AdrPar=(EtksOMDMaxLen,                 $varETKS{CFGEXP_ETKS_OMD}{CFGEXP_ETKS_OMD_MAXLEN})\n".
                            ":IntPar=(EtksOMDNumEmuHdl,              $varETKS{CFGEXP_ETKS_OMD}{CFGEXP_ETKS_OMD_NUMBER_OF_EMU_HANDLES})\n".
                            
                            ":AdrPar=(EtksMBXStartAdr,               $varETKS{CFGEXP_ETKS_MBX}{CFGEXP_ETKS_MBX_AD})\n".
                            ":IntPar=(EtksMBXVersion,                $varETKS{CFGEXP_ETKS_MBX}{CFGEXP_ETKS_MBX_VERSION})\n".
                            ":IntPar=(EtksMBXPageSetupTime,          $varETKS{CFGEXP_ETKS_MBX}{CFGEXP_ETKS_MBX_PAGESETUPTIME})\n".
                            "\n";
    if ($DistabType eq '17')
    {                        
        $etkagi_osp_parameter .= ":AdrPar=(DistabV17EvtCfgAd,            $varDISTAB{CFGEXP_DISTAB_ECUEVENTCONFIG_AD})\n".
                                 ":IntPar=(DistabV17EvtCfgSz,            $varDISTAB{CFGEXP_DISTAB_ECUEVENTCONFIG_SIZE})\n".
                                 ":AdrPar=(DistabV17EvtOutAd,            $varDISTAB{CFGEXP_DISTAB_ECUEVENTOUTPUT_AD})\n".
                                 ":IntPar=(DistabV17EvtOutSz,            $varDISTAB{CFGEXP_DISTAB_ECUEVENTOUTPUT_SIZE})\n".
                                 ":AdrPar=(DistabV17EvtListAd,           $varDISTAB{CFGEXP_DISTAB_ECUEVENTLIST_AD})\n";
        
        $etkagi_osp_parameter .= ":StrPar=(DistabV17EcuPropertyOverall,  \"".$varDISTAB{CFGEXP_DISTAB_ECUPROPERTY}{CFGEXP_DISTAB_ECUPROPERTY_OVERALL}{CFGEXP_DISTAB_ECUPROPERTY_VALUE}." ".
                                                                           $varDISTAB{CFGEXP_DISTAB_ECUPROPERTY}{CFGEXP_DISTAB_ECUPROPERTY_OVERALL}{CFGEXP_DISTAB_ECUPROPERTY_BYTE}."\")\n";
        my $ctCore = 0;
        foreach my $core (@{$varDISTAB{CFGEXP_DISTAB_ECUPROPERTY}{CFGEXP_DISTAB_ECUPROPERTY_CORES}{CFGEXP_DISTAB_ECUPROPERTY_CORE}})
        {
            $etkagi_osp_parameter .= ":StrPar=(DistabV17EcuPropertyCore".$ctCore.",     \"".$core->{CFGEXP_DISTAB_ECUPROPERTY_CORENUMBER}." ".
                                                                                            $core->{CFGEXP_DISTAB_ECUPROPERTY_VALUE}." ".
                                                                                            $core->{CFGEXP_DISTAB_ECUPROPERTY_BYTE}."\")\n";
            $ctCore++;
        }
        # Only one CFGEXP_DISTAB_PRIORITY_RANGE supported no Array of CFGEXP_DISTAB_PRIORITY_RANGE
        $etkagi_osp_parameter .= ":StrPar=(DistabV17PrioRange, \"".$varDISTAB{CFGEXP_DISTAB_DATA_ACQUISITION}{CFGEXP_DISTAB_PRIORITY_RANGE}."\")\n";
        
        if (ref($varDISTAB{CFGEXP_DISTAB_TRIGGER_CFG}{CFGEXP_DISTAB_TRIGGER}) ne 'ARRAY')
        {
            $etkagi_osp_parameter .= ":IntPar=(DistabV17TriggerNum,  ".$varDISTAB{CFGEXP_DISTAB_TRIGGER_CFG}{CFGEXP_DISTAB_TRIGGER}{CFGEXP_DISTAB_TRIGGER_NUM}.")\n";
            $etkagi_osp_parameter .= ":NamPar=(DistabV17TriggerType, ".$varDISTAB{CFGEXP_DISTAB_TRIGGER_CFG}{CFGEXP_DISTAB_TRIGGER}{CFGEXP_DISTAB_TRIGGER_TYPE}.")\n";
        }
        else
        {
            my $ConfigId = 0;
            
            foreach my $TriggerCfg (@{$varDISTAB{CFGEXP_DISTAB_TRIGGER_CFG}{CFGEXP_DISTAB_TRIGGER}})
            {                
                $etkagi_osp_parameter .= ":IntPar=(".$ConfigId."_DistabV17TriggerNum,  ".$TriggerCfg->{CFGEXP_DISTAB_TRIGGER_NUM}.")\n";
                $etkagi_osp_parameter .= ":NamPar=(".$ConfigId."_DistabV17TriggerType, ".$TriggerCfg->{CFGEXP_DISTAB_TRIGGER_TYPE}.")\n";
                $ConfigId++;    
            }    
        }
                                         
    }
    if (exists $varETKS{CFGEXP_ETKS_DATAFREEZE}{CFGEXP_ETKS_DATAFREEZE_CONFIGS})
    {
        if (ref($varETKS{CFGEXP_ETKS_DATAFREEZE}{CFGEXP_ETKS_DATAFREEZE_CONFIGS}{CFGEXP_ETKS_DATAFREEZE_CONFIG}) ne 'ARRAY')
        {
            my $Config = $varETKS{CFGEXP_ETKS_DATAFREEZE}
                                 {CFGEXP_ETKS_DATAFREEZE_CONFIGS}
                                 {CFGEXP_ETKS_DATAFREEZE_CONFIG};                                 
            my $ConfigId = $Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_ID}; 
            $etkagi_osp_parameter .= ":StrPar=(DATAFREEZE_CONFIGID_".$ConfigId.",  ".$ConfigId.")\n";
            if ( ref($Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_AD}) ne 'HASH' )
            {
                $etkagi_osp_parameter .= ":AdrPar=(DATAFREEZE_CONFIGAD_".$ConfigId.",  ".$Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_AD}.")\n";
            }
            if ( ref($Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_VALUE1}) ne 'HASH')
            {
                $etkagi_osp_parameter .= ":StrPar=(DATAFREEZE_CONFIGVALUE1_".$ConfigId.",  ".$Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_VALUE1}.")\n";
            }
        }
        else
        {
            # access on array when serveral elements are merged
            my %Configs = %{$varETKS{CFGEXP_ETKS_DATAFREEZE}{CFGEXP_ETKS_DATAFREEZE_CONFIGS}};
            foreach my $Config (@{$Configs{CFGEXP_ETKS_DATAFREEZE_CONFIG}})
            {                                
                my $ConfigId = $Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_ID};
                $etkagi_osp_parameter .= ":StrPar=(DATAFREEZE_CONFIGID_".$ConfigId.",  ".$ConfigId.")\n";
                #print Dumper($Config);
                if ( ref($Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_AD}) ne 'HASH' )
                {
                    $etkagi_osp_parameter .= ":AdrPar=(DATAFREEZE_CONFIGAD_".$ConfigId.",  ".$Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_AD}.")\n";
                }
                
                if ( ref($Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_VALUE1}) ne 'HASH')
                {
                    $etkagi_osp_parameter .= ":StrPar=(DATAFREEZE_CONFIGVALUE1_".$ConfigId.",  ".$Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_VALUE1}.")\n";
                }
                
            }
        }
    }
    
    #Validation/Invalidation pattern
    foreach $secelem (@sectionArr) 
    {
        my $secname=$secelem;
        foreach $secvalue (@$secname) 
        {
            if( defined ($secvalue->{CFGEXP_ADDRVALIDPAT} ) && defined ($secvalue->{CFGEXP_SIZEVALIDPAT} ))
            {
                $etkagi_osp_parameter .= ":StrPar=(DATAFREEZE_".$secvalue->{CFGEXP_IBNAME}."_ADDRVALID,  ".$secvalue->{CFGEXP_ADDRVALIDPAT}.")\n";
                $etkagi_osp_parameter .= ":StrPar=(DATAFREEZE_".$secvalue->{CFGEXP_IBNAME}."_VALIDSIZE,  ".$secvalue->{CFGEXP_SIZEVALIDPAT}.")\n";
            }            
            if( defined ($secvalue->{CFGEXP_ADDRINVALIDPAT} ) && defined ($secvalue->{CFGEXP_INVALIDPAT} ))
            {
                $etkagi_osp_parameter .= ":StrPar=(DATAFREEZE_".$secvalue->{CFGEXP_IBNAME}."_ADDRINVALID,  ".$secvalue->{CFGEXP_ADDRINVALIDPAT}.")\n";
                $etkagi_osp_parameter .= ":StrPar=(DATAFREEZE_".$secvalue->{CFGEXP_IBNAME}."_INVALID,  ".$secvalue->{CFGEXP_INVALIDPAT}.")\n";
            }            
        }
    }
    
    if (exists $varETKS{CFGEXP_ETKS_ERRORCODES}{CFGEXP_ETKS_ERRORCODE})
    {
        if (ref($varETKS{CFGEXP_ETKS_ERRORCODES}{CFGEXP_ETKS_ERRORCODE}) ne 'ARRAY')
        {
            my $ErrorCode = $varETKS{CFGEXP_ETKS_ERRORCODES}{CFGEXP_ETKS_ERRORCODE};   
            $etkagi_osp_parameter .= ":StrPar=(ERRORCODEID_1,  ".$ErrorCode->{CFGEXP_ETKS_ERRORCODE_ID}.")\n";
            $etkagi_osp_parameter .= ":StrPar=(ERRORCODEVALUE_1,  ".$ErrorCode->{CFGEXP_ETKS_ERRORCODE_VALUE}.")\n";
        }
        else
        {
            # access on array when serveral elements are merged
            my %ErrorCodes = %{$varETKS{CFGEXP_ETKS_ERRORCODES}};
            foreach my $ErrorCode (@{$ErrorCodes{CFGEXP_ETKS_ERRORCODE}})
            {                
                my $ErrorCodeName = $ErrorCode->{CFGEXP_ETKS_ERRORCODE_ID};
                $etkagi_osp_parameter .= ":StrPar=(ERRORCODEID_".$ErrorCodeName.",  ".$ErrorCodeName.")\n";
                $etkagi_osp_parameter .= ":StrPar=(ERRORCODEVALUE_".$ErrorCodeName.",  ".$ErrorCode->{CFGEXP_ETKS_ERRORCODE_VALUE}.")\n";
            }
        }
    }
    my $ctHandle = 0;
    foreach my $calibHandle (@calibHandles)
    {
        $etkagi_osp_parameter .= ":IntPar=(".$ctHandle."_EtksClibHandlePageId,       $calibHandle->{CFGEXP_PAGE_ID})\n".
                                ":HexPar=(".$ctHandle."_EtksClibHandleStart,        $calibHandle->{CFGEXP_START})\n".
                                ":HexPar=(".$ctHandle."_EtksClibHandleSize,         $calibHandle->{CFGEXP_SIZE})\n";
        $ctHandle++;
    }   
    $etkagi_osp_parameter .= "\n";
    
    #$etkagi_osp_parameter .= ":AdrPar=(ENVRamStart,  ".$config->{CFGEXP}->{CFGEXP_CALIBRATION_HANDLE_ENVRAM}->{CFGEXP_START}.")\n";
    #$etkagi_osp_parameter .= ":AdrPar=(ENVRamSize,  ".$config->{CFGEXP}->{CFGEXP_CALIBRATION_HANDLE_ENVRAM}->{CFGEXP_SIZE}.")\n";
    
    # Write Syntax definition to osp
    # XETK
    $etkagi_osp_asapgfm .= "\n".
        "      /begin ETK_XETK_LIST\\n\\\n".
        "       /* version   */ <Nam(AML_Version)>\\n\\\n";
    $etkagi_osp_asapgfm .= "        /begin ETK\\n\\\n".
        "          1 /* ETK_XETK_ID   */\\n\\\n".
        "          <Nam(IF_Speed)> /* Interface   */\\n\\\n";
    foreach my $DevParam (@{$DevParams{CFGEXP_DISTAB_DEVICE_PARAM}})
    {
        $etkagi_osp_asapgfm .= "          CONFIG <Str(DEVPARAMNAME_".$DevParam->{CFGEXP_PARAM_NAME}.")\\quote> ";
        $etkagi_osp_asapgfm .= "<Str(DEVPARAMVALUE_".$DevParam->{CFGEXP_PARAM_NAME}.")\\quote>\\n\\\n";
    }
    if (exists $varETKS{CFGEXP_ETKS_LFAST}{CFGEXP_ETKS_LFAST_ENABLE})    
    {
        if ( $varETKS{CFGEXP_ETKS_LFAST}{CFGEXP_ETKS_LFAST_ENABLE} eq "TRUE")
        {
            foreach my $DevParam (@{$varETKS{CFGEXP_ETKS_LFAST}{CFGEXP_ETKS_LFAST_PARAMS}{CFGEXP_ETKS_LFAST_PARAM}})
            {
                $etkagi_osp_asapgfm .= "          CONFIG <Str(DEVPARAMNAME_".$DevParam->{CFGEXP_PARAM_NAME}.")\\quote> ";
                $etkagi_osp_asapgfm .= "<Str(DEVPARAMVALUE_".$DevParam->{CFGEXP_PARAM_NAME}.")\\quote>\\n\\\n";
            }
        }
    }
    $etkagi_osp_asapgfm .= "        /end ETK\\n\\\n";
    if (exists $varDISTAB{CFGEXP_DISTAB_XETKDEVICE_PARAMS})
    {
        $etkagi_osp_asapgfm .= "        /begin XETK\\n\\\n".
            "          2 /* ETK_XETK_ID  XETK-S2x */\\n\\\n";
        foreach my $DevParam (@{$XetkDevParams{CFGEXP_DISTAB_XETKDEVICE_PARAM}})
        {
            $etkagi_osp_asapgfm .= "          CONFIG <Str(XETKDEVPARAMNAME_".$DevParam->{CFGEXP_PARAM_NAME}.")\\quote> ";
            $etkagi_osp_asapgfm .= "<Str(XETKDEVPARAMVALUE_".$DevParam->{CFGEXP_PARAM_NAME}.")\\quote>\\n\\\n";
        }
        $etkagi_osp_asapgfm .= "        /end XETK\\n\\\n";
    }
    # Generation of XETK a2l entry for BR XETK
    if (exists $varDISTAB{CFGEXP_DISTAB_XETKDEVICE_PARAMS})
    {
        $etkagi_osp_asapgfm .= "        /begin XETK\\n\\\n".
            "          3 /* ETK_XETK_ID  BR-XETK-Sx */\\n\\\n";
        foreach my $DevParam (@{$XetkDevParams{CFGEXP_DISTAB_XETKDEVICE_PARAM}})
        {
            $etkagi_osp_asapgfm .= "          CONFIG <Str(XETKDEVPARAMNAME_".$DevParam->{CFGEXP_PARAM_NAME}.")\\quote> ";
            # Change BaseId for BoardR Reach XETK
            if ($DevParam->{CFGEXP_PARAM_NAME} eq 'BaseId')
            {
                if($CpuVendor eq "IFX")
                {
                    #BaseId for IFX, taken from XCT BR-XETK 1.0
                    $etkagi_osp_asapgfm .= "\\\"16\\\"\\n\\\n";    
                }
                else
                {
                    #BaseId for JDP, taken from XCT BR-XETK 2.0
                    $etkagi_osp_asapgfm .= "\\\"17\\\"\\n\\\n";    
                }
            }
            elsif ($DevParam->{CFGEXP_PARAM_NAME} eq 'EcuTrigRegPollRate')
            {
                # Patch EcuTrigRegPollRate
                $etkagi_osp_asapgfm .= "\\\"50\\\"\\n\\\n";                    
            }
            else
            {                
                $etkagi_osp_asapgfm .= "<Str(XETKDEVPARAMVALUE_".$DevParam->{CFGEXP_PARAM_NAME}.")\\quote>\\n\\\n";
            }
        }
        $etkagi_osp_asapgfm .= "        /end XETK\\n\\\n";
    }

    # Generation of XETK a2l entry for XETK-S31/30
    if (exists $varDISTAB{CFGEXP_DISTAB_XETKDEVICE_PARAMS})
    {
        $etkagi_osp_asapgfm .= "        /begin XETK\\n\\\n".
            "          4 /* ETK_XETK_ID XETK-S3x  */\\n\\\n";
        foreach my $DevParam (@{$XetkDevParams{CFGEXP_DISTAB_XETKDEVICE_PARAM}})
        {
            # Change BaseId for XETK-S3x
            $etkagi_osp_asapgfm .= "          CONFIG <Str(XETKDEVPARAMNAME_".$DevParam->{CFGEXP_PARAM_NAME}.")\\quote> ";
            if ($DevParam->{CFGEXP_PARAM_NAME} eq 'BaseId')
            {
                
                if($CpuVendor eq "IFX")
                {
                    #BaseId for IFX, taken from XCT XETK-S30
                    $etkagi_osp_asapgfm .= "\\\"14\\\"\\n\\\n";    
                }
                
                else
                {
                    #BaseId for JDP, taken from XCT XETK-S31
                    $etkagi_osp_asapgfm .= "\\\"15\\\"\\n\\\n";    
                }
            }
            else 
            {                
                $etkagi_osp_asapgfm .= "<Str(XETKDEVPARAMVALUE_".$DevParam->{CFGEXP_PARAM_NAME}.")\\quote>\\n\\\n";
            }
        }
        $etkagi_osp_asapgfm .= "        /end XETK\\n\\\n";
    }
    
    $etkagi_osp_asapgfm .= "\n".
        "    /begin RASTER_CHECK\\n\\\n".
        "        OFFLINE_DEVICE 1 /* device with id 1 is the default device for offline raster check */\\n\\\n".
        "        ONLINE_RESPECT_OFFLINE_LIMIT\\n\\\n".
        "    /end RASTER_CHECK\\n\\\n";
    $etkagi_osp_asapgfm .= "\n".
        "      /end ETK_XETK_LIST\\n\\\n";

    $etkagi_osp_asapgfm .= "\n".
        "    /begin TP_BLOB\\n\\\n".
        "       /* ByteOrder */ <Nam(ByteOrder)>\\n\\\n".
        "\n".
        "       /begin DISTAB_CFG\\n\\\n".
        "         /* Distab Type */ <Int(DistabType)\\dec>\\n\\\n".
        "       /end DISTAB_CFG\\n\\\n".
        "\n";
    if ($DistabType eq '17')
    {
        $etkagi_osp_asapgfm .= "    /begin ECU_EVENT_LIST\\n\\\n";
        $etkagi_osp_asapgfm .= "      <Adr(DistabV17EvtListAd)\\hex\\upp\\\\\\\"0x<>\\\"> /* start address of ECU event list        */\\n\\\n";
        $etkagi_osp_asapgfm .= "     $EtkXetkRef \\n\\\n";
        $etkagi_osp_asapgfm .= "    /end ECU_EVENT_LIST\\n\\\n";
        $etkagi_osp_asapgfm .= "    TABLE_ALIGNMENT ALIGNMENT_4_BYTE\\n\\\n";
        $etkagi_osp_asapgfm .= "    /begin EVENT_CONFIG_OUTPUT_AREA\\n\\\n";
        $etkagi_osp_asapgfm .= "      <Adr(DistabV17EvtCfgAd)\\hex\\upp\\\\\\\"0x<>\\\"> /* start of event config area */\\n\\\n";
        $etkagi_osp_asapgfm .= "      <Int(DistabV17EvtCfgSz)\\dec> /* size in bytes of event config area */\\n\\\n";
        $etkagi_osp_asapgfm .= "      <Adr(DistabV17EvtOutAd)\\hex\\upp\\\\\\\"0x<>\\\"> /* start of event output area */\\n\\\n";
        $etkagi_osp_asapgfm .= "      <Int(DistabV17EvtOutSz)\\dec> /* size in bytes of event output area */\\n\\\n";
        $etkagi_osp_asapgfm .= "      $EtkXetkRef \\n\\\n";
        $etkagi_osp_asapgfm .= "    /end EVENT_CONFIG_OUTPUT_AREA\\n\\\n";

        $etkagi_osp_asapgfm .= "    /begin DATA_ACQUISITION\\n\\\n";
        $etkagi_osp_asapgfm .= "      PRIORITY_RANGE <Str(DistabV17PrioRange)>\\n\\\n";       
        $etkagi_osp_asapgfm .= "      $EtkXetkRef \\n\\\n";
        $etkagi_osp_asapgfm .= "    /end DATA_ACQUISITION\\n\\\n";

        $etkagi_osp_asapgfm .= "    /begin ECU_PROPERTY\\n\\\n";
        $etkagi_osp_asapgfm .= "      OVERALL_PERFORMANCE <Str(DistabV17EcuPropertyOverall)>\\n\\\n";
        my $ctCore = 0;
        foreach my $core (@{$varDISTAB{CFGEXP_DISTAB_ECUPROPERTY}{CFGEXP_DISTAB_ECUPROPERTY_CORES}{CFGEXP_DISTAB_ECUPROPERTY_CORE}})
        {
            $etkagi_osp_asapgfm .= "      CORE_PERFORMANCE <Str(DistabV17EcuPropertyCore".$ctCore.")>\\n\\\n";
            $ctCore++;
        }
        $etkagi_osp_asapgfm .= "      $EtkXetkRef \\n\\\n";
        $etkagi_osp_asapgfm .= "    /end ECU_PROPERTY\\n\\\n";
        
        if (ref($varDISTAB{CFGEXP_DISTAB_TRIGGER_CFG}{CFGEXP_DISTAB_TRIGGER}) ne 'ARRAY')
        {
            $etkagi_osp_asapgfm .= "    /begin TRIGGER_CFG\\n\\\n";
            $etkagi_osp_asapgfm .= "      TRIGGER <Int(DistabV17TriggerNum)\\dec>  <Nam(DistabV17TriggerType)>\\n\\\n";
            $etkagi_osp_asapgfm .= "      $EtkXetkRef \\n\\\n";
            $etkagi_osp_asapgfm .= "    /begin TRIGGER_CFG\\n\\\n";
        }
        else
        {
            my $ConfigId = 0;
            $etkagi_osp_asapgfm .= "    /begin TRIGGER_CFG\\n\\\n";
            foreach my $TriggerCfg (@{$varDISTAB{CFGEXP_DISTAB_TRIGGER_CFG}{CFGEXP_DISTAB_TRIGGER}})
            {                
                $etkagi_osp_asapgfm .= "      TRIGGER <Int(".$ConfigId."_DistabV17TriggerNum)\\dec>  <Nam(".$ConfigId."_DistabV17TriggerType)>\\n\\\n";
                $ConfigId++;    
            }
            $etkagi_osp_asapgfm .= "      $EtkXetkRef \\n\\\n";
            $etkagi_osp_asapgfm .= "    /end TRIGGER_CFG\\n\\\n";    
        }
    }
    
    $etkagi_osp_asapgfm .=
        "    /begin CODE_CHK\\n\\\n".
        "      /* Address ECU DATA section   */ <Adr(CodeChk_PRG_DATA_Adr)\\hex\\upp\\\\\\\"0x<>\\\">\\n\\\n".
        "      /* Address ECU RAM section    */ <Adr(CodeChk_PRG_ExRAM_Adr)\\hex\\upp\\\\\\\"0x<>\\\">\\n\\\n".
        "      /* Length  ECU DATA sections  */ <Int(CodeChk_PRG_DATA_Len)\\dec>\\n\\\n".
        "      PATTERN_REFRESH_TIMEOUT <Hex(CodeChk_Refresh)\\hex\\upp\\\\\\\"0x<>\\\">\\n\\\n".
        "      ERROR_BEHAVIOR <Nam(ErrBehaviour)>\\n\\\n".
        "      $EtkXetkRef \\n\\\n".
        "    /end CODE_CHK\\n\\\n";
 
    $etkagi_osp_asapgfm .=  "    /begin COLDSTART_HANDSHAKE\\n\\\n".
        "      /* Address of ETKS coldstart pattern */    <Adr(EtksColdHandStartPatternAdr)\\hex\\upp\\\\\\\"0x<>\\\">\\n\\\n".
        "\\n\\\n";
    if (exists  $varETKS{CFGEXP_ETKS_START}{CFGEXP_ETKS_START_WAIT})
    {
        $etkagi_osp_asapgfm .=  "      WAIT\\n\\\n".
            "        /* Dyn. length for wait pattern    */    <Str(EtksColdHandStartWait)>\\n\\\n";
    }    
    
    $etkagi_osp_asapgfm .= "\\n\\\n".
        "      READY\\n\\\n".
        "        /* Dyn. length for ready pattern    */   <Str(EtksColdHandStartReady)>\\n\\\n".
        "\\n".
        "    $EtkXetkRef \\n\\\n".
        "    /end COLDSTART_HANDSHAKE\\n\\\n".
        "\\n\\\n";

    $etkagi_osp_asapgfm .=  "    /begin PAGE_SWITCH_METHOD\\n\\\n".
        "        2               /* version                              */\\n\\\n".
        "        MAILBOX\\n\\\n".
        "            <Int(EtksMBXVersion)\\dec>           /* MBX_Version                                 */\\n\\\n".
        "                        /* Version of mailbox                          */\\n\\\n".
        "            <Int(EtksMBXPageSetupTime)\\dec>          /* MBX_PageSetupTime                           */\\n\\\n".
        "                        /* max time the ECU needs to set up page in ms */\\n\\\n".
        "            <Adr(EtksMBXStartAdr)\\hex\\upp\\\\\\\"0x<>\\\">  /* MBX_StartAddress                            */\\n\\\n".
        "                        /* Start address of table                      */\\n\\\n".
        "\\n\\\n".
        "        AUTOSTART_BEHAVIOR    LAST_ACTIVE_PAGE  /* Table to be filled by INCA with info */\\n\\\n".
        "                                                /* for the current active page          */\\n\\\n".
        "\\n\\\n".

        "        OMD\\n\\\n".
        "            <Adr(EtksOMDStartAdr)\\hex\\upp\\\\\\\"0x<>\\\">     /* OMD_ADDRESS */\\n\\\n".
        "            <Int(EtksOMDCID)\\dec>  /* OMD_CID */\\n\\\n".
        "            <Int(EtksOMDVersion)\\dec>  /* OMD_VERSION */\\n\\\n".
        "            <Adr(EtksOMDMaxLen)\\hex\\upp\\\\\\\"0x<>\\\">   /* OMD_MAX_LEN */\\n\\\n".
        "            <Int(EtksOMDNumEmuHdl)\\dec>  /* OMD_NUMBER_OF_EMU_HANDLES */\\n\\\n".
       
        "        CODE_CHK_PATTERN_WP\\n\\\n".
        "            <Adr(CodeChk_Wp)\\hex\\upp\\\\\\\"0x<>\\\"> /* Start address of WP CodeCheck Pattern  */\\n\\\n".
        
        "        $EtkXetkRef \\n\\\n".
        "    /end PAGE_SWITCH_METHOD\\n\\\n".
        "\\n\\\n";
    if (exists $varETKS{CFGEXP_ETKS_ERRORCODES}{CFGEXP_ETKS_ERRORCODE})
    {    
        $etkagi_osp_asapgfm .=  "    /begin ECU_DEFINED_ERRORCODES\\n\\\n";
        if (ref($varETKS{CFGEXP_ETKS_ERRORCODES}{CFGEXP_ETKS_ERRORCODE}) ne 'ARRAY')
        {
            $etkagi_osp_asapgfm .= "          ERROR_ENTRY <Str(ERRORCODEID_1)> ";
            $etkagi_osp_asapgfm .= "<Str(ERRORCODEVALUE_1)\\quote>\\n\\\n";
        }
        else
        {
            # access on array when serveral elements are merged
    
            my %ErrorCodes = %{$varETKS{CFGEXP_ETKS_ERRORCODES}};
            foreach my $ErrorCode (@{$ErrorCodes{CFGEXP_ETKS_ERRORCODE}})
            {
                my $ErrorCodeName = $ErrorCode->{CFGEXP_ETKS_ERRORCODE_ID};
           
                $etkagi_osp_asapgfm .= "          ERROR_ENTRY <Str(ERRORCODEID_".$ErrorCodeName.")> ";
                $etkagi_osp_asapgfm .= "<Str(ERRORCODEVALUE_".$ErrorCodeName.")\\quote>\\n\\\n";
            }
        }                
        $etkagi_osp_asapgfm .= "    /end ECU_DEFINED_ERRORCODES\\n\\\n\\n\\\n";
    }
    $etkagi_osp_asapgfm .=  "    /begin CAL_WAKEUP\\n\\\n".
        "        /* 1 = wake up enabled, 0=disabled */ CAL_WAKEUP_PIN <Int(EtksCalWakeupPin)\\dec>\\n\\\n".
        "        CAL_TOOL_PRESENT\\n\\\n".
        "          /* address for the pattern       */ <Adr(EtksCalWakeupPatternAdr)\\hex\\upp\\\\\\\"0x<>\\\">\\n\\\n".
        "          /* CAL_TOOL_PRESENT_PATTERN      */ <Hex(EtksCalWakeupPattern)\\hex\\upp\\\\\\\"0x<>\\\">\\n\\\n".
        "          /* ECU timeout for shutdown in s */ <Int(EtksCalWakeupTimeout)\\dec>\\n\\\n";
    if ($FeatureSupport{XETKS_CalWakeUp} == 0)
    {
        $etkagi_osp_asapgfm .=  "       ETK_XETK_REF 1 \\n\\\n";
    }
    else
    {
        $etkagi_osp_asapgfm .=  "       $EtkXetkRef \\n\\\n";
    }
    $etkagi_osp_asapgfm .=   "    /end CAL_WAKEUP\\n\\\n".
        "\\n\\\n";
    if (exists $varETKS{CFGEXP_ETKS_DATAFREEZE}{CFGEXP_ETKS_DATAFREEZE_CONFIGS})
    {
        # begin of datafreeze block
        $etkagi_osp_asapgfm .=  "    /begin DATA_FREEZE\\n\\\n";
        
        if (ref($varETKS{CFGEXP_ETKS_DATAFREEZE}{CFGEXP_ETKS_DATAFREEZE_CONFIGS}{CFGEXP_ETKS_DATAFREEZE_CONFIG}) ne 'ARRAY')
        {
            my $Config = $varETKS{CFGEXP_ETKS_DATAFREEZE}
                                 {CFGEXP_ETKS_DATAFREEZE_CONFIGS}
                                 {CFGEXP_ETKS_DATAFREEZE_CONFIG};   
            my $ConfigId = $Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_ID};
            $etkagi_osp_asapgfm .=  "      CONFIG  ";
            $etkagi_osp_asapgfm .=  "<Str(DATAFREEZE_CONFIGID_".$ConfigId.")\\quote> ";
            if ( ref($Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_AD}) ne 'HASH' )
            {
                $etkagi_osp_asapgfm .=  "\\\"<Adr(DATAFREEZE_CONFIGAD_".$ConfigId.")\\hex\\upp\\\\\\\"0x<>\\\">\\\" ";
            }                       
            if ( ref($Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_VALUE1}) ne 'HASH')
            {
                $etkagi_osp_asapgfm .=  "<Str(DATAFREEZE_CONFIGVALUE1_".$ConfigId.")\\quote> ";
            }
            $etkagi_osp_asapgfm .=  "\\n\\\n";
        }
        else
        {
            # access on array when several elements are merged
            my %Configs = %{$varETKS{CFGEXP_ETKS_DATAFREEZE}{CFGEXP_ETKS_DATAFREEZE_CONFIGS}};
            foreach my $Config (@{$Configs{CFGEXP_ETKS_DATAFREEZE_CONFIG}})
            {                                
                my $ConfigId = $Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_ID};
                $etkagi_osp_asapgfm .=  "      CONFIG  ";
                $etkagi_osp_asapgfm .=  "<Str(DATAFREEZE_CONFIGID_".$ConfigId.")\\quote> ";
                if ( ref($Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_AD}) ne 'HASH' )
                {
                    $etkagi_osp_asapgfm .=  "\\\"<Adr(DATAFREEZE_CONFIGAD_".$ConfigId.")\\hex\\upp\\\\\\\"0x<>\\\">\\\" ";
                }                       
                if ( ref($Config->{CFGEXP_ETKS_DATAFREEZE_CONFIG_VALUE1}) ne 'HASH')
                {
                    $etkagi_osp_asapgfm .=  "<Str(DATAFREEZE_CONFIGVALUE1_".$ConfigId.")\\quote> ";
                }
                $etkagi_osp_asapgfm .=  "\\n\\\n";
            }
        }
        #Validation/Invalidation pattern
        foreach $secelem (@sectionArr) 
        {
            my $secname=$secelem;
            foreach $secvalue (@$secname) 
            {
                # Inca does flash every Invalidate pattern which is listed in A2l File
                # Fix in Inca is planed, flash the invalidate pattern of section which have to flash
                if ( $secvalue->{CFGEXP_MEMTYPE} =~ /Flash/ && $secvalue->{CFGEXP_PROGTYPE} =~ /Data/ )
                {   
                    if( defined ($secvalue->{CFGEXP_ADDRVALIDPAT} ) && defined ($secvalue->{CFGEXP_SIZEVALIDPAT} ))
                    {
                        #CONFIG "VALIDATE_PATTERN" "0x80080000 0x100"
                        $etkagi_osp_asapgfm .=  "      CONFIG  \\\"VALIDATE_PATTERN\\\" \\\"";
                        $etkagi_osp_asapgfm .=  "<Str(DATAFREEZE_".$secvalue->{CFGEXP_IBNAME}."_ADDRVALID)> ";
                        $etkagi_osp_asapgfm .=  "<Str(DATAFREEZE_".$secvalue->{CFGEXP_IBNAME}."_VALIDSIZE)>\\\" \\n\\\n";
                    }
                
                    if( defined ($secvalue->{CFGEXP_ADDRINVALIDPAT} ) && defined ($secvalue->{CFGEXP_INVALIDPAT} ))
                    {
                        # CONFIG "INVALIDATE_PATTERN" "0x80080120 0xAAAAAAAAAAA"
                        $etkagi_osp_asapgfm .=  "      CONFIG  \\\"INVALIDATE_PATTERN\\\" \\\"";
                        $etkagi_osp_asapgfm .=  "<Str(DATAFREEZE_".$secvalue->{CFGEXP_IBNAME}."_ADDRINVALID)> ";
                        $etkagi_osp_asapgfm .=  "<Str(DATAFREEZE_".$secvalue->{CFGEXP_IBNAME}."_INVALID)>\\\" \\n\\\n";
                    }
                }
            }
        }
        if ($FeatureSupport{XETKS_Datafreeze} == 0)
        {
            $etkagi_osp_asapgfm .=  "       ETK_XETK_REF 1 \\n\\\n";
        }
        else
        {
            $etkagi_osp_asapgfm .=  "       $EtkXetkRef \\n\\\n";
        }
        $etkagi_osp_asapgfm .=  "    /end DATA_FREEZE\\n\\\n";
    }
    $etkagi_osp_asapgfm .= "\n".
        "    /end TP_BLOB\\n\\\n";

    $ctRaster = 0;
    foreach my $raster (@RasterSorted)
    {
        $etkagi_osp_asapgfm .= "    \n".
                               "    /begin SOURCE\\n\\\n";

        $etkagi_osp_asapgfm .= "      /* daq name        */ <Str(".$ctRaster."_Name)\\quote>\\n\\\n".
                               "      /* period unit CSE */ <Int(".$ctRaster."_ScaleUnit)\\dec>\\n\\\n".
                               "      /* repetition rate */ <Int(".$ctRaster."_RepRate)\\dec>\\n\\\n".
                               "      /begin QP_BLOB\\n\\\n";

        # /* hardware trigger                      */ <Int(A_HW_Trigger)\dec>\n\
        # /* trigger type                          */ <Nam(A_Trigger_Type)>\n\
        # /* raster priority [1..32]               */ <Int(A_RasterPriority)\dec>\n\
        # /* assignment measurement/bypass         */ <Nam(A_Assignment)>\n\
        # /* trigger flag only indirect triggering */ <Hex(A_TriggerFlag)\hex\upp\\\"0x<>\">\n\
        # /* display table max bytes               */ <Int(A_MaxBytesDisTab)\dec>\n\
        # /* address of display table              */ <Adr(A_DisTabAdr)\hex\upp\\\"0x<>\">\n\
        # /* address of display table values       */ <Adr(A_DisTabValues)\hex\upp\\\"0x<>\">\n\
        # /* max. size of bypass receive table     */ <Int(A_MaxBytesBypassTab)\dec>\n\
        # /* address of bypass table               */ <Hex(A_BypassTabAdr)\hex\upp\\\"0x<>\">\n\
        # /* address of bypass table values        */ <Hex(A_BypassTabValues)\hex\upp\\\"0x<>\">\n\
        # /* worst case raster time [us]           */ <Int(A_MinRasterTime)\dec>\n\
        # /* maximum read variables                */ <Int(A_MaxReadVariables)\dec>\n\
        # /* maximum write variables               */ <Int(A_MaxWriteVariables)\dec>\n\
        # /* RASTER_ID                             */ <Int(A_RasterId)\dec\n\

        $etkagi_osp_asapgfm .=
                               "        /* RASTER_ID                             */ <Int(".$ctRaster."_RasterId)\\dec>\\n\\\n".
                               "        /* raster priority [1..32]               */ <Int(".$ctRaster."_RasterPriority)\\dec>\\n\\\n".
                               "        /* worst case raster time [us]           */ <Int(".$ctRaster."_MinRasterTime)\\dec>\\n\\\n";
        $etkagi_osp_asapgfm .= "        /begin ETK_XETK_SPECIFIC\\n\\\n".
                               "          /* hardware trigger                      */ TRG_NBR <Int(".$ctRaster."_HW_Trigger)\\dec>\\n\\\n";
        if ($DistabType eq '13')
        {                        
            $etkagi_osp_asapgfm .= "          /* trigger type                          */ <Nam(".$ctRaster."_Trigger_Type)>";
        
            if ( $raster->{CFGEXP_TRIGGER_TYPE} eq "INDIRECT")
            {
                $etkagi_osp_asapgfm .= "   <Adr(".$ctRaster."_TriggerFlag)\\hex\\upp\\\\\\\"0x<>\\\">";
            }

            $etkagi_osp_asapgfm .= "\\n\\\n";
            $etkagi_osp_asapgfm .= "          /begin DISTAB_LAYOUT\\n\\\n";
            $etkagi_osp_asapgfm .= "            /* address of display table              */ <Adr(".$ctRaster."_DisTabAdr)\\hex\\upp\\\\\\\"0x<>\\\">\\n\\\n".
                                   "            /* maximum read variables                */ <Int(".$ctRaster."_MaxReadVariables)\\dec>\\n\\\n".
                                   "            /* address of display table values       */ <Adr(".$ctRaster."_DisTabValues)\\hex\\upp\\\\\\\"0x<>\\\">\\n\\\n".
                                   "            /* display table max bytes               */ <Int(".$ctRaster."_MaxBytesDisTab)\\dec>\\n\\\n";
            $etkagi_osp_asapgfm .= "          /end DISTAB_LAYOUT\\n\\\n";
            if($raster->{CFGEXP_RASTER_TYPE} eq "BYPASS")
            {
                $etkagi_osp_asapgfm .= "         /begin BYPASS_LAYOUT\\n\\\n";
                $etkagi_osp_asapgfm .= "           /* address of bypass table               */ <Adr(".$ctRaster."_BypassTabValues)\\hex\\upp\\\\\\\"0x<>\\\">\\n\\\n".
                                       "           /* max. size of bypass receive table     */ <Int(".$ctRaster."_MaxBytesBypassTab)\\dec>\\n\\\n";
                $etkagi_osp_asapgfm .= "         /end BYPASS_LAYOUT\\n\\\n";
            }
        }
        if ($DistabType eq '17')
        {
             #$etkagi_osp_asapgfm .= "        /* trigger type                          */ DIRECT \\n\\\n"; 
             $etkagi_osp_asapgfm .= "        /begin ECU_PROPERTY\\n\\\n";
             $etkagi_osp_asapgfm .= "            PERFORMANCE  <Str(".$ctRaster."_DistabV17EcuProperty)>\\n\\\n";
             $etkagi_osp_asapgfm .= "        /end ECU_PROPERTY\\n\\\n";
        }
        $etkagi_osp_asapgfm .= "            $EtkXetkRef\\n\\\n";
        $etkagi_osp_asapgfm .= "        /end ETK_XETK_SPECIFIC\\n\\\n".
                               "      /end QP_BLOB\\n\\\n".
                               "    /end SOURCE\\n\\\n".
                               "\\\n";

        $ctRaster++;
    }

    $etkagi_osp_asapmemfm .=
        ":AsapMLCFm=\"<(Data\\?>\\\n".
        "       /begin IF_DATA ETK_XETK\n";

        $etkagi_osp_asapmemfm .= "           /begin ETK_XETK_ACCESS\n";
    $etkagi_osp_asapmemfm .= "              SERIAL_INTERFACE\n";
    $etkagi_osp_asapmemfm .=
        "           /end ETK_XETK_ACCESS\n".
        "       /end IF_DATA\n".
        "<)>\n";
    $etkagi_osp_asapmemfm .=
        "<(Code\\?>\\\n".
        "       /begin IF_DATA ETK_XETK\n".
        "           /begin ETK_XETK_ACCESS\n".
        "              SERIAL_INTERFACE\n".
        "           /end ETK_XETK_ACCESS\n".
        "       /end IF_DATA\n".
        "<)>\n";
     $etkagi_osp_asapmemfm .=
        "<(Reserved\\?>\\\n".
        #" <MapAdrAgI\\hex>\n".
        "  <(MapAdrAgI\\eq(1)\\?>\\\n".
        "    /begin IF_DATA ETK_XETK\n".
        "           WRITE_AT_DATA_UPDATE USE_FILE\n";
    if ($FeatureSupport{XETKS_Datafreeze} == 0)
    {
        $etkagi_osp_asapmemfm .=  "       ETK_XETK_REF 1 \\n\\\n";
    }
    else
    {
        $etkagi_osp_asapmemfm .=  "       $EtkXetkRef \\n\\\n";
    }
    $etkagi_osp_asapmemfm .=  "       /end IF_DATA\n".
        "  <)>\\\n".
        "<)>\n";
    
    $etkagi_osp_asapmemfm .= "\"\n";
    $etkagi_osp_asapmemfm .=
        ":AsapMLXFm=\"\\".
        "       /begin IF_DATA ETK_XETK\n".
        "           /begin ETK_XETK_ACCESS\n";
    $etkagi_osp_asapmemfm .= "              SERIAL_INTERFACE\\n\\\n";
    
    $etkagi_osp_asapmemfm .=
        "           /end ETK_XETK_ACCESS\n".
        "       /end IF_DATA\n".
        "\"\n".
        ":AsapMLRFm=\"\\\n".
        "       /begin IF_DATA ETK_XETK\n".
        "           /begin ETK_XETK_ACCESS\n";
    $etkagi_osp_asapmemfm .= "              SERIAL_INTERFACE\\n\\\n";
    
    $etkagi_osp_asapmemfm .=
        "           /end ETK_XETK_ACCESS\n".
        "       /end IF_DATA\n".
        "\"\n";
        
    $etkagi_osp_asapcalimfm .= ":AsapCaliMFm=\"\\\n".
                "\\n\\\n";
                
    if ($varETKS{CFGEXP_ETKS_OMD}{CFGEXP_ETKS_OMD_CID} eq '2')
    {
        my $NumEnumRanges = 0; 
        if (ref($calibOMD2{CFGEXP_CALIBRATION_HANDLE_DYNEMURAM}{CFGEXP_EMU_RANGE}) ne 'ARRAY')
        {
            $NumEnumRanges = 1;
            
        }
        else
        {
            
        }
        $etkagi_osp_asapcalimfm .= "    /begin CALIBRATION_METHOD\\n\\\n".
                "      /* Method name              */    \\\"ReconfigurableSizeMoveableEmuRAM\\\"\\n\\\n".
                "      /* Method version           */    1\\n\\\n";
        
            $etkagi_osp_asapcalimfm  .= "      /begin CALIBRATION_HANDLE\n";
            $etkagi_osp_asapcalimfm  .= "        /* Handle Range Lower */    $calibOMD2{CFGEXP_LOWER_ID}\n";
            $etkagi_osp_asapcalimfm  .= "        /* Handle Range Upper */    $calibOMD2{CFGEXP_HIGHER_ID}\n";
            $etkagi_osp_asapcalimfm  .= "        /* Page Size (min) */       $calibOMD2{CFGEXP_PAGE_MINSIZE}\n";
            $etkagi_osp_asapcalimfm  .= "        /* Page Size (max) */       $calibOMD2{CFGEXP_PAGE_MAXSIZE}\n";
            if (ref($calibOMD2{CFGEXP_EMU_RANGE}) ne 'ARRAY')
            {
                $etkagi_osp_asapcalimfm  .= "        /* Number of EnumRanges */  1\n";
                $etkagi_osp_asapcalimfm  .= "        /* Emu RAM start address */          $calibOMD2{CFGEXP_EMU_RANGE}{CFGEXP_EMURANGE_ADR}\n";
                $etkagi_osp_asapcalimfm  .= "        /* Emu RAM size */                   $calibOMD2{CFGEXP_EMU_RANGE}{CFGEXP_EMURANGE_SIZE}\n";
            }
            else
            {
                $etkagi_osp_asapcalimfm  .= "        /* Number of EnumRanges */  ".scalar(@{$calibOMD2{CFGEXP_CALIBRATION_HANDLE_DYNEMURAM}{CFGEXP_EMU_RANGE}})."\n";
                foreach my $EmuRange (@{$calibOMD2{CFGEXP_CALIBRATION_HANDLE_DYNEMURAM}{CFGEXP_EMU_RANGE}})
                {                    
                    $etkagi_osp_asapcalimfm  .= "        /* Emu RAM start address */          $EmuRange->{CFGEXP_EMURANGE_ADR}\n";
                    $etkagi_osp_asapcalimfm  .= "        /* Emu RAM size */                   $EmuRange->{CFGEXP_EMURANGE_SIZE}\n";
                }
            }
            $etkagi_osp_asapcalimfm  .= "      /end CALIBRATION_HANDLE\n";
            $etkagi_osp_asapcalimfm  .= "\n";
                
        $etkagi_osp_asapcalimfm .= "    /end CALIBRATION_METHOD\\n\\\n";
    }
    else
    {
        $etkagi_osp_asapcalimfm .= "    /begin CALIBRATION_METHOD\\n\\\n".
                "      /* Method name              */    \\\"FixedSizeMoveableEmuRAM\\\"\\n\\\n".
                "      /* Method version           */    1\\n\\\n";

        $ctHandle = 0;
        foreach my $calibHandle (@calibHandles)
        {
            #\\n\\
            #/begin CALIBRATION_HANDLE\\n\\
            #  /* EmuRAM page identifier */    1\\n\\
            #  /* Original RAM Address   */    0x8FF24000\\n\\
            #  /* Page size              */    0x4000\\n\\
            #/end CALIBRATION_HANDLE\\n\\
            $etkagi_osp_asapcalimfm .= "\\n\\\n".
                "      /begin CALIBRATION_HANDLE\\n\\\n".
                "        /* EmuRAM page identifier */    <Int(".$ctHandle."_EtksClibHandlePageId)\\dec>\\n\\\n".
                "        /* Original RAM Address   */    <Hex(".$ctHandle."_EtksClibHandleStart)\\hex\\upp\\\\\\\"0x<>\\\">\\n\\\n".
                "        /* Page size              */    <Hex(".$ctHandle."_EtksClibHandleSize)\\hex\\upp\\\\\\\"0x<>\\\">\\n\\\n".
                "      /end CALIBRATION_HANDLE\\n\\\n";
            $ctHandle++;
        }
        $etkagi_osp_asapcalimfm .= "    /end CALIBRATION_METHOD\\n\\\n\n";
    }
    #$etkagi_osp_asapcalimfm .= "    /begin CALIBRATION_METHOD\\n\\\n".
    #            "      /* Method name              */    \\\"EmuNonVolatileRam\\\"\\n\\\n".
    #            "      /* Method version           */    1\\n\\\n".
    #            "      /begin CALIBRATION_HANDLE\\n\\\n".
    #            "        /* ENV RAM start address */          <Adr(ENVRamStart)\\hex\\upp\\\\\\\"0x<>\\\">\\n\\\n".
    #            "        /* ENV RAM size */                   <Adr(ENVRamSize)\\hex\\upp\\\\\\\"0x<>\\\">\\n\\\n".
    #            "      /end CALIBRATION_HANDLE\\n\\\n";
    #$etkagi_osp_asapcalimfm .= "    /end CALIBRATION_METHOD\\n\\\n\n";
    $etkagi_osp_asapcalimfm .= "\"\n";
    # Write foot of osp
#    print OSP_FILE << "EOT";
#;
#:Kommentar
#############################################################################
#
#   END OF FILE
#
#############################################################################
#;
#EOT

    $etkagi_osp =~ s/<\/AGI_ETK_PARAMETER\/>/$etkagi_osp_parameter/g;
    $etkagi_osp =~ s/<\/AGI_ETK_ASAPGFM\/>/$etkagi_osp_asapgfm/g;
    $etkagi_osp =~ s/<\/AGI_ETK_ASAPCALIMFM\/>/$etkagi_osp_asapcalimfm/g;
    $etkagi_osp =~ s/<\/AGI_ETK_ASAPMEMFM\/>/$etkagi_osp_asapmemfm/g;

    print OSP_FILE $etkagi_osp;
    close (OSP_FILE);
}

sub write_project_param_file
{
   my @params = @_;
   my $param_file = $params[0];
   chomp($param_file);


   open(PROJ_PARAM_FILE, ">$param_file") || mydie ("Cannot write to \"$param_file\"\n");

   print PROJ_PARAM_FILE << "EOT";
// ----------------------------------------------------------------------------
//
// purpose -> definition of project specific ETK parameters, overruling
//            default values ot OSP
//
// history ->
// 20.09.2004, DS/ESQ-Aberfeld
//             initial Version
//
// ----------------------------------------------------------------------------

// nothing to do!!!

// back to the calling procedure
// return
EOT
   close(PROJ_PARAM_FILE);

   file_generated( $param_file );
}

sub write_empty_osp_file ()
{
    my ($tmp_file) = @_;

    my $osp_infile = '';

    # get the filename
    my @arr = split( "/", $tmp_file );
    my $num = @arr;
    my $filename = $arr[$num-1];

    my $cc_file = $swb_agi_pathname . "/" . $filename;

    open (OSP_FILE, ">$tmp_file") || mydie( "Can not write $cc_file" );

    # Write head of osp

    print OSP_FILE << "EOT";
:Kommentar
#############################################################################
#
#                      ROBERT BOSCH GMBH
#                          STUTTGART
#
#                     All rights reserved
#
#############################################################################
#
#  Purpose:     ... ETK ...
#
#  Changings:
#  09.06.2004, DS/ESQ2-Aberfeld:
#              - initial version
#  06.07.2005, GS-EC/ESA2 Wollny
#              - Generation of distab
#
#############################################################################
#
#  Contents:
#
#   0.          OSp Identification
#
#   1.          AgI objects
#   1.4.        usable with ASAP2 v1.3.1, v1.4    Name=ETK
#
#############################################################################
;
:Kommentar
#############################################################################
#
#   0.          OSp Identification
#
#############################################################################
;
:OId=0001:Typ=OSp:Name=AgI_ETK:!:!:!
:OSpId=AGI_ETK
:Gepackt=0
;
:Kommentar
#############################################################################
#
#   1.          AgI objects
#
#############################################################################
;
:Kommentar
#
#   1.4.        usable with ASAP2 v1.3.1, v1.4
#               matches to AML ETK_1.5.AML (ETAS)
#####################################################################
;
:Kommentar
All of the following parameters may be set at DAMOS++ runtime:
;
:OId=1600:Typ=AgI:Name=ETK:!:!:!
:Aml="\\
AML is read in at DAMOS++ runtime\\n\\
\\n\\
This line appears inside an ASAP2 file?! THERE'S SOMETHING GOING WRONG !!!\\n\\
"

EOT

    # Write foot of osp
    print OSP_FILE << "EOT";
;
:Kommentar
#############################################################################
#
#   END OF FILE
#
#############################################################################
;
EOT
    close (OSP_FILE);
}

sub debug
{
    my ( $Value, $Position ) = @_;
    my $LogFile            = 'C:\temp\Debug_rba_distab_process.pm.log';
    my $Position_MaxLength = 50;

    if ( $opt_debug == 1 )
    {

        $Data::Dumper::Indent = 2;

        ####### Calculate date and time: #############
        my ( $sec, $min, $hour, $mday, $mon, $year, $wday, $ydat, $isdst ) = localtime();
        $mon  = $mon + 1;
        $year = $year + 1900;
        if ( length($mon) == 1 )  { $mon  = "0$mon"; }
        if ( length($mday) == 1 ) { $mday = "0$mday"; }
        if ( length($hour) == 1 ) { $hour = "0$hour"; }
        if ( length($min) == 1 )  { $min  = "0$min"; }
        if ( length($sec) == 1 )  { $sec  = "0$sec"; }
        my $Xdate = $mday . "." . $mon . "." . $year;
        my $Xtime = $hour . ":" . $min . ":" . $sec;

        ####### Write debug-information to logfile: #############
        open( my $LOGFILE, '>>', $LogFile ) or warn "Can't open LogFile: $!\n";

        print $LOGFILE sprintf( "%-*s %s", $Position_MaxLength, $Position, $Xdate . " " . $Xtime );
        print $LOGFILE "\n" . Dumper($Value);

        close $LOGFILE or warn "Error closing $LogFile: $!";
    }
    return;
}