###############################################################################
#
#                      ROBERT BOSCH GMBH
#                          STUTTGART
#
#                     All rights reserved
#
###############################################################################
#
#               MEDC17 Diesel Gasoline Software Build
#
#  Purpose: 1) Memory description:
#                           Parses a XML file using the XML::Simple parser and finds out
#                           the linking blocks and their start addresses and writes these
#                           to a file.
#
#           2) ECU type:    Additionally writes a makefile describing the ECU type:  Single or
#                                                                                    Master/Slave .
#             
#           3) AGI Interface names:
#                           Future use: Write all names of all AGI Interface protocols into a filelist
#
#  Author:      DGS-EC/ESM Team SW Build Environment
#
#  History:
#  2009-02-05   Vineeth  Set up the File Header for the DG Software Build Environment
#  2012-02-16   Wollny   Update for MDG1
###############################################################################

use XML::Simple;
use Data::Dumper;
use strict;
use Getopt::Long;
my $log_enabled = 0;

#
# Constants
#
my $EDC17_EPA = "edc17_EpA";


#
# Reading arguments ---------------------------------------------------------
#
#
#  all Variables for holding ARGV parameters -------------------------------
#
my $xml_filelist;
my $com_mem_map_file;
my $log_file;

my @argv_backup = @ARGV;

my %options = ('corecfg=s'       => \$xml_filelist,
               'memfile=s'       => \$com_mem_map_file,
               'log=s'           => \$log_file,
               'h!'              => \&help
                                                );

help()
  unless $ARGV[0];
if (! GetOptions( %options)) {
  die "\n" .
      "*** FAILURE: Error during reading the command options of '$0'\n" .
      "Please use option --h for a description of the options\n" .
      "error status: " . warn();
}


open( LOG_FILE, ">$log_file" ) or mydie( "can not open: $log_file : $!" );

####################################################################################################
# Save calling arguments in Logfile
####################################################################################################

print LOG_FILE "$0: @argv_backup\n\n";


####################################################################################################
# search in the list of the exported xml files: 
#                                              1)the one file describing memory layout
#.                                             2) ECU Type: Single or Master/Slave
#                                              3) Future:   all AGI Interface names
####################################################################################################

open( XML_FILELIST, "<$xml_filelist" ) || mydie( "Can not open $xml_filelist\n");

my $file;
my @sectionArr;
my $config;
my $memfound = 0;


while( <XML_FILELIST>) {
   chomp( );
   $file = $_;
   $config = XMLin( $file );
#   print Dumper($config);
   if (defined $config->{CFGEXP}->{CFGEXP_SEC}){
      $memfound = 1;
      @sectionArr = $config->{CFGEXP}->{CFGEXP_SEC};
      last;
   }
}

close( XML_FILELIST );
mydie( "Can not find memory layout description in files of list \"$xml_filelist\"\n" ) if( ! $memfound );



####################################################################################################
# Generate one common_memory_map.dcl for all AGI 
####################################################################################################

open( COM_MEM_MAP_FILE, ">$com_mem_map_file" ) or mydie( "$0: can not open com_mem_map_file: $com_mem_map_file : $!" );
print COM_MEM_MAP_FILE << "EOT";
// ----------------------------------------------------------------------------
//
// purpose: definition of EPROM organisation
//
// ----------------------------------------------------------------------------

oeffneEpromAufbau($EDC17_EPA)
kdoOTypCheck(EpA, exit)
EOT


my $secelem="";
my $secvalue="";

foreach $secelem (@sectionArr) {
		my $secname=$secelem;
#        print "secelem $secelem\n";
		foreach $secvalue (@$secname) {
#			print "$secvalue->{CFGEXP_IBNAME}\n";
#			print "$secvalue->{CFGEXP_MEMTYPEATTIB}\n";
           # if  Flash and Data -> Dst Datenstand
            if( $secvalue->{CFGEXP_MEMTYPE} =~ /Flash/ && $secvalue->{CFGEXP_PROGTYPE} =~ /Data/ ) 
			{
#				print "DST $secvalue->{CFGEXP_IBNAME}\n";
				if (exists($secvalue->{CFGEXP_STARTLINKLABEL}) && exists($secvalue->{CFGEXP_ENDLINKLABEL}))
				{					
					print COM_MEM_MAP_FILE "anfuegeDstBereich(,, $secvalue->{CFGEXP_MEMTYPEATTIB}, , $secvalue->{CFGEXP_PROGTYPE}, $secvalue->{CFGEXP_MEMTYPE},\"$secvalue->{CFGEXP_STARTLINKLABEL}\", \"$secvalue->{CFGEXP_ENDLINKLABEL}\")\n";
				}
				else
				{
					print COM_MEM_MAP_FILE "anfuegeDstBereich($secvalue->{CFGEXP_START}, $secvalue->{CFGEXP_END}, $secvalue->{CFGEXP_MEMTYPEATTIB}, , $secvalue->{CFGEXP_PROGTYPE}, $secvalue->{CFGEXP_MEMTYPE})\n";
				}
            } 
			# if Flash and Data -> Pst Programmstand
			elsif( ($secvalue->{CFGEXP_MEMTYPE} =~ /Flash/) && ($secvalue->{CFGEXP_PROGTYPE} =~ /Code/) ) 
			{
				#print "PST $secvalue->{CFGEXP_IBNAME}\n";
                if (exists($secvalue->{CFGEXP_STARTLINKLABEL}) && exists($secvalue->{CFGEXP_ENDLINKLABEL}))
				{
                    print COM_MEM_MAP_FILE "anfuegePstBereich(,, $secvalue->{CFGEXP_MEMTYPEATTIB}, $secvalue->{CFGEXP_PROGTYPE}, $secvalue->{CFGEXP_MEMTYPE},\"$secvalue->{CFGEXP_STARTLINKLABEL}\", \"$secvalue->{CFGEXP_ENDLINKLABEL}\")\n";
				}
				else
				{
					print COM_MEM_MAP_FILE "anfuegePstBereich($secvalue->{CFGEXP_START}, $secvalue->{CFGEXP_END}, $secvalue->{CFGEXP_MEMTYPEATTIB}, $secvalue->{CFGEXP_PROGTYPE}, $secvalue->{CFGEXP_MEMTYPE})\n";
				}
			}
			# if Flash and Data -> Pst Programmstand
			elsif( ($secvalue->{CFGEXP_MEMTYPE} =~ /Flash/) && ($secvalue->{CFGEXP_PROGTYPE} =~ /Reserved/) ) 
			{
                if (exists($secvalue->{CFGEXP_STARTLINKLABEL}) && exists($secvalue->{CFGEXP_ENDLINKLABEL}))
				{
                    print COM_MEM_MAP_FILE "anfuegePstBereich(,, $secvalue->{CFGEXP_MEMTYPEATTIB}, $secvalue->{CFGEXP_PROGTYPE}, $secvalue->{CFGEXP_MEMTYPE},\"$secvalue->{CFGEXP_STARTLINKLABEL}\", \"$secvalue->{CFGEXP_ENDLINKLABEL}\")\n";
				}
				else
				{
					print COM_MEM_MAP_FILE "anfuegePstBereich($secvalue->{CFGEXP_START}, $secvalue->{CFGEXP_END}, $secvalue->{CFGEXP_MEMTYPEATTIB}, $secvalue->{CFGEXP_PROGTYPE}, $secvalue->{CFGEXP_MEMTYPE})\n";
				}
            }			
			elsif( $secvalue->{CFGEXP_MEMTYPE} =~ /Ram/ ) 
			{
#			#	print "RAM $secvalue->{CFGEXP_IBNAME}\n";
                if (exists($secvalue->{CFGEXP_STARTLINKLABEL}) && exists($secvalue->{CFGEXP_ENDLINKLABEL}))
				{
                    print COM_MEM_MAP_FILE "anfuegeRamBereich(,, $secvalue->{CFGEXP_MEMTYPEATTIB}, $secvalue->{CFGEXP_PROGTYPE}, $secvalue->{CFGEXP_MEMTYPE},\"$secvalue->{CFGEXP_STARTLINKLABEL}\", \"$secvalue->{CFGEXP_ENDLINKLABEL}\")\n";
				}
				else
				{
					print COM_MEM_MAP_FILE "anfuegeRamBereich($secvalue->{CFGEXP_START}, $secvalue->{CFGEXP_END}, $secvalue->{CFGEXP_MEMTYPEATTIB}, $secvalue->{CFGEXP_PROGTYPE}, $secvalue->{CFGEXP_MEMTYPE})\n";
				}				
			}
            elsif( $secvalue->{CFGEXP_MEMTYPE} =~ /Ram/  && !($secvalue->{CFGEXP_PROGTYPE} =~ /CalibrVar/ ) )
            {
#                print "RAM $secvalue->{CFGEXP_IBNAME}\n";
				if (exists($secvalue->{CFGEXP_STARTLINKLABEL}) && exists($secvalue->{CFGEXP_ENDLINKLABEL}))
				{
                    print COM_MEM_MAP_FILE "anfuegeRamBereich(,, $secvalue->{CFGEXP_MEMTYPEATTIB}, $secvalue->{CFGEXP_PROGTYPE}, $secvalue->{CFGEXP_MEMTYPE},\"$secvalue->{CFGEXP_STARTLINKLABEL}\", \"$secvalue->{CFGEXP_ENDLINKLABEL}\")\n";
				}
				else
				{
					print COM_MEM_MAP_FILE "anfuegeRamBereich($secvalue->{CFGEXP_START}, $secvalue->{CFGEXP_END}, $secvalue->{CFGEXP_MEMTYPEATTIB}, $secvalue->{CFGEXP_PROGTYPE}, $secvalue->{CFGEXP_MEMTYPE})\n";
				}	
            }
            else
            {
				mydie ("$0: Error: cannot identify $secvalue->{CFGEXP_MEMTYPE} in file:\n$file"); 
			}
		}		
}

print COM_MEM_MAP_FILE << "EOT";

vater()
schliesseEpromAufbau(j)
EOT

close( COM_MEM_MAP_FILE );
close( LOGFILE );

exit(0);


####################################################################################################
# utilities
####################################################################################################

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


# ---------------- description of usage ----------------

sub help {
    print <<"EndOfHelp";

Usage : perl $0 {--corecfg <file>}
                {--memfile <file>}
                {--makefile <file>}
                {--amllist <file>}
                {--log <file>}

        perl $0 --h


OPTIONS
    --corecfg <file>      input: list of all xml files generated by Core Config Exporter.
                                 reading the AGI protocol information (etc)

    --memfile <file>      output:  Damos command line dcl describing the memory layout

    --makefile <file>     output:  makefile telling ECU type (Single or Master/Slave)


    --log <file>          log file

    --h                   Display this help and exit.

EndOfHelp
  exit (0);
}
