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
#  08.07.2004,   DS/ESQ2 - Aberfeld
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

my $EDC17_EPA = "edc17_EpA";

############################################################################
#
#  AGI:  generate or copy DATASETEXT.osp
#
############################################################################

copy_file( $swb_osp_file );

############################################################################
#
#  AGI:  read memory layout from Core Config Exporter
#
############################################################################

# !!!--- nothing to do ---!!!

############################################################################
#
# AGI: generate or copy datasetext_addr_map.dcl
#
############################################################################

open(DATASETEXT_ADDR_MAP, ">$swb_addr_map_file" ) or mydie( "Can not open datasetext_addr_map_file: $swb_addr_map_file : $!" );

print DATASETEXT_ADDR_MAP << "EOT";
// ----------------------------------------------------------------------------
//
// purpose: definition of DATASETEXT specific address mapping
//          in general only settings for EPK are inserted here
//
// ----------------------------------------------------------------------------

oeffneEpromAufbau($EDC17_EPA)
kdoOTypCheck(EpA, exit)

setzeEpK(MemLay_EpkData, "/", "100", "<Lae(\\"/1/<SGTyp>/<KndNr>/<ProjNr>//<EpKPst>///\\")>", "j/j/j/j/j/j/j/j/j/")
setzeWeitereEpKAdr(MemLay_EpkCode)

vater()
schliesseEpromAufbau(j)

EOT

close(DATASETEXT_ADDR_MAP);
file_generated( $swb_addr_map_file );

############################################################################
#
#  AGI:  generate or copy datasetext_proj_param.dcl
#
############################################################################

SWITCH: {
   if( $swb_ecu_type eq "SINGLE" ) {
      write_project_param_file ( $swb_proj_param_file, "SINGLE" );
      last SWITCH;
   }
   if( $swb_ecu_type eq "MASTER_SLAVE" ) {
      write_project_param_file ( $swb_proj_param_master_file, "MASTER" );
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

   print PROJ_PARAM_FILE << "EOT";
// ----------------------------------------------------------------------------
// purpose -> definition of project specific DATASETEXT parameters, overruling
//          default values ot OSP (generated file)
//          in general nothing to do, only to handle with same process as for
//          other AgI-Objekts
// ----------------------------------------------------------------------------
EOT

   close(PROJ_PARAM_FILE);

   file_generated( $param_file );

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