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
#                updates
#  30-09-2004    DS/ESQ3 - Aberfeld
#                complete rework, interface changed
#  05.03.2004,   DS/ESQ2 - Aberfeld
#                add generation of mapfile as work around for generation .....
#  08.07.2004,   DS/ESQ2 - Aberfeld
#                initial version
#  05.06.2007    GS-EC/ESA - Wollny
#                Generation of XCP interface description
#  09.07.2012    CDG-SMT/ESA - Wollny
#                Changes for MDG1
#  31.10.2013    CDG-SMT/ESA - Wollny
#                Switch to XCP 1.2
#  20.01.2014  	 CDG-SMT/ESA - Wollny
#                Add support of EVENT_CAN_ID_LIST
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

my $XCP_PROT = "XCP";
my $EDC17_EPA = "edc17_EpA";
my $XCP_Version = "";
my $XCPVersionType = ""; # XCPPlus or XCP

############################################################################
#
#  AGI:  generate or copy xcp.osp
#
############################################################################

copy_file( $swb_osp_file );

############################################################################
#
#  AGI:  read memory layout from Core Config Exporter
#
############################################################################

open(XML_FILELIST, "<$swb_core_xml_filelist" ) || mydie( "Can not open $swb_core_xml_filelist\n");

my $xmlfile;
my @sectionArr;
my %AccprSection;
my $config;
my $found = 0;
my $arrelem;
my $varXCP;



while( <XML_FILELIST>) {
        chomp( );
        $xmlfile = $_;
        $config = XMLin( $xmlfile );


        if (defined $config->{CFGEXP}->{CFGEXP_SEC}){
                $found = 1;
                last;
        }
}
close(XML_FILELIST);
mydie( "Can not find memory layout description in files of list \"$swb_core_xml_filelist\"\n" ) if( ! $found );

my @sectionArr = $config->{CFGEXP}->{CFGEXP_SEC};


############################################################################
#
# Get ACCPR export with Readprotection 
#
############################################################################

if (exists $config->{CFGEXP}->{CFGEXP_ACCPR}->{CFGEXP_ACCPR_XCPAGIS}->{CFGEXP_ACCPR_XCPAGI})
{

	foreach my $ACCPRConfigs (@{$config->{CFGEXP}->{CFGEXP_ACCPR}->{CFGEXP_ACCPR_XCPAGIS}->{CFGEXP_ACCPR_XCPAGI}})
	{
		my %ACCPRConfig = ();
		$ACCPRConfig{IBName}         = $$ACCPRConfigs{CFGEXP_IBNAME};
		$ACCPRConfig{ProgType}       = $$ACCPRConfigs{CFGEXP_PROGTYPE};
		$ACCPRConfig{ReadableDevEcu} = $$ACCPRConfigs{CFGEXP_READABLE_DEVECU};
		$AccprSection{Sections}{$ACCPRConfig{IBName}} = \%ACCPRConfig;
	}    
}

############################################################################
#
# AGI: generate or copy xcp_addr_map.dcl
#
############################################################################

open(XCP_ADDR_MAP, ">$swb_addr_map_file" ) or mydie( "Can not open xcp_addr_map_file: $swb_addr_map_file : $!" );

print XCP_ADDR_MAP << "EOT";
// ----------------------------------------------------------------------------
//
// purpose: definition of XCP specific address mapping
// work around till damos++ provides running counter e.g. for memory segments
// at IF_DATA XCPplus
//
// ----------------------------------------------------------------------------

oeffneEpromAufbau($EDC17_EPA)
kdoOTypCheck(EpA, exit)
EOT

my $i = 0;
my $j = 0;
my $k = 0;
my $l = 0;
my $SegCount = 0;

my $secelem="";
my $secvalue="";
my $byteorder = '';

foreach $secelem (@sectionArr) 
{
	my $secname=$secelem;
	foreach $secvalue (@$secname) 
	{

		# if  Flash and Data -> Dst Datenstand
		if( $secvalue->{CFGEXP_MEMTYPE} =~ /Flash/ && $secvalue->{CFGEXP_PROGTYPE} =~ /Data/ )
		{                    
			if (exists $AccprSection{Sections}{$secvalue->{CFGEXP_IBNAME}})
			{
				if ($AccprSection{Sections}{$secvalue->{CFGEXP_IBNAME}}{ReadableDevEcu} eq 'NO' )
				{				
					$AccprSection{Sections}{$secvalue->{CFGEXP_IBNAME}}{excludedSegNumber} = IntToHex($SegCount);
					$AccprSection{Sections}{$secvalue->{CFGEXP_IBNAME}}{ListNumber} = $i;
				}
			}
			print XCP_ADDR_MAP  "setzeMapAdresse(Dst, $i, 0x".IntToHex($SegCount).", $XCP_PROT )\n";
			$i++;
		}
		# if Flash and Code -> Pst Programmstand
		elsif( $secvalue->{CFGEXP_MEMTYPE} =~ /Flash/ && ! ($secvalue->{CFGEXP_PROGTYPE} =~ /Data/) )
		{
			if (exists $AccprSection{Sections}{$secvalue->{CFGEXP_IBNAME}})
			{
				if ($AccprSection{Sections}{$secvalue->{CFGEXP_IBNAME}}{ReadableDevEcu} eq 'NO' )
				{				
					$AccprSection{Sections}{$secvalue->{CFGEXP_IBNAME}}{excludedSegNumber} = IntToHex($SegCount);
					$AccprSection{Sections}{$secvalue->{CFGEXP_IBNAME}}{ListNumber} = $j;
				}
			}
			print XCP_ADDR_MAP "setzeMapAdresse(Pst, $j, 0x".IntToHex($SegCount).", $XCP_PROT )\n";
			$j++;
		}
		elsif( $secvalue->{CFGEXP_MEMTYPE} =~ /Ram/ )
		{
			if( $secvalue->{CFGEXP_MEMTYPEATTIB} =~ /Intern/ )
			{
				print XCP_ADDR_MAP "setzeMapAdresse(Ram, $k, 0x".IntToHex($SegCount).", $XCP_PROT )\n";
				$k++;
			}
			elsif( $secvalue->{CFGEXP_MEMTYPEATTIB} =~ /Extern/ )
			{
				# --- there is no different handling of internal and external RAM so "RAM" is applied her intead of "ExtRam"
				# print XCP_ADDR_MAP "setzeMapAdresse(ExtRam, $k, $SegCount, $XCP_PROT )\n";
				print XCP_ADDR_MAP "setzeMapAdresse(Ram, $k, 0x".IntToHex($SegCount).", $XCP_PROT )\n";
				$k++;
			}
			else
			{
				mydie( "Can not identify: $secvalue->{CFGEXP_MEMTYPEATTIB}\n" );
			}
		}
		else
		{
			die "$0: Error: cannot identify $secvalue->{CFGEXP_MEMTYPE}\n";
		}
		if( $secvalue->{CFGEXP_PROGTYPE} =~ /Reserved/ )
		{
		}
		else
		{
			$SegCount++;
		}
	}
}
debug (\%AccprSection,'AccprSection');
print XCP_ADDR_MAP << "EOT";
vater()
schliesseEpromAufbau(j)
EOT

close(XCP_ADDR_MAP);
file_generated( $swb_addr_map_file );

############################################################################
#
#  AGI:  generate or copy xcp_proj_param.dcl
#
############################################################################

SWITCH: {
   if( $swb_ecu_type eq "SINGLE" ) {
#      copy_file( $swb_proj_param_file );
      write_project_param_file ( $swb_proj_param_file, "SINGLE" );
      write_osp_file ($swb_osp_file, "SINGLE");
      last SWITCH;
   }
   if( $swb_ecu_type eq "MASTER_SLAVE" ) {
#      copy_file( $swb_proj_param_master_file );
      write_project_param_file ( $swb_proj_param_master_file, "MASTER" );
      write_osp_file ($swb_osp_file, "MASTER");
#      copy_file( $swb_proj_param_slave_file );
      write_project_param_file ( $swb_proj_param_slave_file, "SLAVE" );

      last SWITCH;
   }
   mydie( "Could not find out ECU type: $swb_ecu_type\n" );
}


###################################################################################################
########################## End of AGI part of this script #########################################
###################################################################################################


write_nonconfigured_files( );
close( LOG_FILE );
exit(0);
##################################################################
#
# AGI part utilities
#
##################################################################
sub write_project_param_file {
   my @params = @_;
   my $param_file = $params[0];
   chomp($param_file);
   my $ecu_type = $params[1];
   chomp($ecu_type);

   open(PROJ_PARAM_FILE, ">$param_file") || mydie ("Cannot write to \"$param_file\"\n");

   #output_header();
   #output_body($ecu_type);
  # output_footer();

   close(PROJ_PARAM_FILE);

   file_generated( $param_file );

}

sub write_osp_file
{
    my $osp_file = $_[0];
    my $ecu_type = $_[1];
    my $output_osp = "";

    chomp($osp_file);

    open(OSP_FILE, ">$osp_file") || mydie ("Cannot write to \"$osp_file\"\n");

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
#  Purpose:     ... XCP
#
#  Changings:
#  09.06.2004, DS/ESQ2-Aberfeld:
#              - initial version
#  13.10.2006, GS-EC/ESA2 Wollny
#              - Generation of xcp
#
#############################################################################
#
#  Contents:
#
#   0.          OSp Identification
#
#   1.          AgI objects
#   1.4.        usable with ASAP2 v1.3.1, v1.4    Name=XCP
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
:OId=0001:Typ=OSp:Name=AgI_XCP:!:!:!
:OSpId=AGI_XCP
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
#               matches to AML XCP V1.0 (ASAM)
#####################################################################
;
:Kommentar
All of the following parameters may be set at DAMOS++ runtime:
;
:OId=1500:Typ=AgI:Name=XCP:!:!:!
:Aml="\\
AML is read in at DAMOS++ runtime\\n\\
\\n\\
This line appears inside an ASAP2 file?! THERE'S SOMETHING GOING WRONG !!!\\n\\
"
EOT
    write_osp (\$output_osp,$ecu_type);

    print OSP_FILE $output_osp;

    close(OSP_FILE);

    #file_generated( $param_file );
}

sub output_header {
   print PROJ_PARAM_FILE << "EOT";
// ----------------------------------------------------------------------------
// purpose -> definition of project specific XCP parameters, overruling
//          default values ot OSP (generated file)
// ----------------------------------------------------------------------------

// check type of current command object --------------------------------
kdoOTypCheck(AgI, exit)
EOT
}
sub write_osp {

    my $PtOsp    = $_[0];
    my $ecu_type = $_[1];
# -------------------------------------------------------------------------------------------------
# --- search and add for XCP on USB Information ---------------------------------------------------
# -------------------------------------------------------------------------------------------------

    my $xmlfile;
    my @sectionArr;
    my $found_eec = 0;
    my $found_xcp = 0;
    my $found_can = 0;

    my $xcpcan = 0;
    my $xcpusb = 0;
    

    # --- search for XCP on USB information at core config export XMLs --------------------------------
    open(XML_FILELIST, "<$swb_core_xml_filelist" ) || mydie( "Can not open $swb_core_xml_filelist\n");
    while( <XML_FILELIST>) {
        chomp( );
        $xmlfile = $_;
        $config =  XMLin( $xmlfile );
#      open(test, ">C:\\priv\\aba2fe\\u_master_slave_amldef_aba2fe.prv\\tmp\\test.log" ) ;
#      print test Dumper($config);
#      close(test);
        
        if (defined $config->{CFGEXP}->{CFGEXP_MACHINE_BYTEORDER})
        {
            if ($config->{CFGEXP}->{CFGEXP_MACHINE_BYTEORDER} eq "LITTLE_ENDIAN")
            {
                $byteorder = "BYTE_ORDER_MSB_LAST";
            }
            elsif ($config->{CFGEXP}->{CFGEXP_MACHINE_BYTEORDER} eq "BIG_ENDIAN")
            {
                $byteorder = "BYTE_ORDER_MSB_FIRST";
            }
            else
            {
                mydie( "Can not identify ".$byteorder.", only LITTLE_ENDIAN and BIG_ENDIAN allowed " );
            }
        }
        
        
        if (ref($config->{CFGEXP}->{CFGEXP_INTERFACE}) ne 'ARRAY')
        {
            if (defined $config->{CFGEXP}->{CFGEXP_INTERFACE}->{XCP_A2L})
            {
                $varXCP = $config->{CFGEXP}->{CFGEXP_INTERFACE}->{XCP_A2L};
                $found_xcp = 1;
            }
        }
        else
        {           # access on arry when serveral elements are merged
            foreach $arrelem (@{$config->{CFGEXP}->{CFGEXP_INTERFACE}})
            {
                if (defined $arrelem->{XCP_A2L})
                {
                    $varXCP = $arrelem->{XCP_A2L};
                    $found_xcp = 1;
                }
            }
        }
    }
    close(XML_FILELIST);

    
    #debug (\$varXCP,'');
        my $param = "";
        my $impl = "";
        my $AsapMfm = "";

        proccess_xcp_export(\$param,\$impl);
        proccess_xcpcan_export(\$param,\$impl);
        process_DefaultRaster(\$AsapMfm);
        #$$PtOsp .= ":AsapMFm=\"\"\n";
        $$PtOsp .= $param;
        $$PtOsp .= ":AsapGFm=\"\\\n".
                   "/begin IF_DATA $XCPVersionType $XCP_Version\\n\\\n".
                   "   /begin PAG\\n\\\n".
                   "     /* MAX_SEGMENTS       */ $SegCount\n".
                   "   /end PAG\\n\\\n";
        $$PtOsp .= $impl;
        $$PtOsp .= "/end IF_DATA\\n\\\n\\n\\\n\ \"\n:AsapCFm=\"\"\n";

        $$PtOsp .= $AsapMfm;
        $$PtOsp .= ":AsapMLCFm=\"<(Reserved\\?> <:>\\
        /begin IF_DATA $XCPVersionType $XCP_Version
          /begin SEGMENT
            <MapAdrAgI\\dec>       /* segment logical number */
            <(Data\\?>0x02<:><(Reserved\\?>0x00<:>0x01<)><)>       /* number of pages */
            0x00       /* address extension */
            0x00       /* compression method */
            0x00       /* encryption method */\n";
		foreach my $Section (keys %{$AccprSection{Sections}})
		{
			if (exists $AccprSection{Sections}{$Section}{excludedSegNumber})
			{
				$$PtOsp .= "<(MapAdrAgI\\eq(".$AccprSection{Sections}{$Section}{excludedSegNumber}.")\\?> <:>\n";
			}
		}
        $$PtOsp .= "    /begin CHECKSUM
                XCP_CRC_32 /* checksum: add bytes to 16bit result */
                MAX_BLOCK_SIZE 0xFFFFFFFF
            /end CHECKSUM\n";
		foreach my $Section (keys %{$AccprSection{Sections}})
		{
			if (exists $AccprSection{Sections}{$Section}{excludedSegNumber})
			{
				$$PtOsp .= "<)>\n";
			}
		}
		$$PtOsp .="
            /begin PAGE
              0x00       /* page number */
              <(Data\\?>ECU_ACCESS_DONT_CARE<:>ECU_ACCESS_WITH_XCP_ONLY<)>
              <(Data\\?>XCP_READ_ACCESS_DONT_CARE<:>XCP_READ_ACCESS_WITH_ECU_ONLY<)>
              XCP_WRITE_ACCESS_NOT_ALLOWED
            /end PAGE
<(Data\\?>            /begin PAGE
              0x01       /* page number */
              ECU_ACCESS_DONT_CARE
              XCP_READ_ACCESS_DONT_CARE
              XCP_WRITE_ACCESS_WITH_ECU_ONLY
            /end PAGE
<)>          /end SEGMENT
        /end IF_DATA
<)>\"
:AsapMLXFm=\"<(Reserved\\?> <:>\\
      /begin IF_DATA $XCPVersionType $XCP_Version
        /begin SEGMENT
            <MapAdrAgI\\dec>       /* segment logical number */
          0x00       /* number of pages        */
          0x00       /* address extension      */
          0x00       /* compression method     */
          0x00       /* encryption method      */
        /end SEGMENT
      /end IF_DATA
<)>\"
:AsapMLRFm=\"<(Reserved\\?> <:>\\
      /begin IF_DATA $XCPVersionType $XCP_Version
        /begin SEGMENT
            <MapAdrAgI\\dec>       /* segment logical number */
          0x00       /* number of pages        */
          0x00       /* address extension      */
          0x00       /* compression method     */
          0x00       /* encryption method      */
        /end SEGMENT
      /end IF_DATA
<)>\"
;
:Kommentar
#############################################################################
#
#   END OF FILE
#
#############################################################################
;
";

    

}

sub proccess_xcp_export
{
    my $PtParam  = $_[0];
    my $PtImpl   = $_[1];
    my $cnt=0;
	my @arTransportLayers = ();
	$XCP_Version = $varXCP->{XCP_Version};
	if ($XCP_Version eq "0x0100")
	{
		$XCPVersionType = "XCP";
		$XCP_Version = "";
	}
	else
	{
		$XCPVersionType = "XCPplus";
	}
	if (ref($varXCP->{XCP_Transportlayer}) ne 'ARRAY')
    {
        if (defined $varXCP->{XCP_Transportlayer})
        {
            push @arTransportLayers, $varXCP->{XCP_Transportlayer};            
        }
    }
    else
    {           
		# access on array when serveral elements are merged
        foreach my $arrelem (@{$varXCP->{XCP_Transportlayer}})
        {
            push @arTransportLayers, $arrelem;
        }
    }
	
	$$PtImpl .=  $arTransportLayers[0]->{XCP_Protocol_Layer};
	$$PtImpl .=  $arTransportLayers[0]->{XCP_Daq};
	foreach my $transportlayer (@arTransportLayers)
	{
		my $Transportlayer_Type = $transportlayer->{XCP_Transportlayer_Type};
		my $Transportlayer_Name = $transportlayer->{XCP_Transportlayer_Name};
		my $Transportlayer_Parameter = $transportlayer->{XCP_Transportlayer_Parameters};
		my $Protokollayer = $transportlayer->{XCP_Protocol_Layer};
		my $Daq = $transportlayer->{XCP_Daq};
		
		$$PtImpl .= "/begin ".$Transportlayer_Type."\n";
		$$PtImpl .= $Transportlayer_Parameter;
		$$PtImpl .= $Protokollayer;
		$$PtImpl .= $Daq;
		$$PtImpl .= $Transportlayer_Name;
		$$PtImpl .= "/end ".$Transportlayer_Type."\n";
		#debug (\$transportlayer, $Transportlayer_Type);
		
	}
    
}

sub proccess_xcpcan_export
{
    my $PtParam  = $_[0];
    my $PtImpl   = $_[1];
      
}

sub process_DefaultRaster
{
    my $PtOsp = $_[0];

    my $xcp_export      = $varXCP;
    my $SyncRaster      = 0;
    my @availableRaster = ();

    $$PtOsp .= ":AsapMFm=\"\\\n";

   

    $$PtOsp .= "\"\n";
}

sub output_footer {
    print PROJ_PARAM_FILE << "EOT";

// back to the calling procedure ---------------------------------------
return
EOT
}

sub IntToHex
{
    my ($dezimalzahl) = @_;
    my $hex = sprintf "%x", $dezimalzahl;
    return uc($hex);
}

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
    --corexml  <file>          list of all xml files generated by Core Config Exporter.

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
#  Purpose:     ... XCP ...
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
#   1.4.        usable with ASAP2 v1.4    Name=XCP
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
:OId=0001:Typ=OSp:Name=AgI_XCP:!:!:!
:OSpId=AGI_XCP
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
#   1.4.        usable with ASAP2 v1.4
#               matches to AML XCP_1.0.AML
#####################################################################
;
:Kommentar
All of the following parameters may be set at DAMOS++ runtime:
;
:OId=1600:Typ=AgI:Name=XCP:!:!:!
:Aml="\\
AML is read in at DAMOS++ runtime\\n\\
\\n\\
This line appears inside an ASAP2 file?! XCP not configured !!!\\n\\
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

#---------------------------------------------------------------------------------------------------
# debug
#
# Parameter: reference to Value, string
#
# This function writes the content of a Value, the date and a position information to $LogFile.
# It is called this way: svbb_debug(\%hash,  "DebugPosition_1");
#                        svbb_debug(\@array, "DebugPosition_2");
#                        svbb_debug(\$scalar,"DebugPosition_3");
#
# the Output is like this:
#  "DebugPosition_3                                    Date Time   "
#  "Content of value                                               "
#  " ....                                                          "
#---------------------------------------------------------------------------------------------------
sub debug
{
    my ( $Value, $Position ) = @_;
    my $LogFile            = 'C:\temp\Debug_xcp_data_gen.pl.log';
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
