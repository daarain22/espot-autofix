use Win32;
use strict;


package delib;
####################################################################################################
# Global variables
####################################################################################################
my $debug_output = 0;    # Yes, output wanted = 1 ; No, output not wanted = 0;
my $replace      = ();
my $report;
my $sel_env;
my $name = "GlbTst";
####################################################################################################
# Global variables for file and directory paths
####################################################################################################
# List of input files
my %input_files = (
 "base_doku"         => ["delib_glbtst_base"],
 "config_txt"        => ["delib_elecactr_config.rt"],
);
my %paths = (
 "doku"         => ["../_doc/ml/"],
);

# List of files to be generated
my %gen_files = (
 "doku"       => ["delib_glbtst_ml_fs.xml"],
);

# Global variables used by this package
my @hashGenerateFiles;       # Array of files to be generated
my @hashGenerateLogFiles;    # Array of files to be generated
####################################################################################################
# WhoAmI - Routine returns name of this module.
#
# \return  String  "DELib_GlbTst"
####################################################################################################
sub WhoAmI {
 return "DELib_GlbTst";
}
####################################################################################################
# "Forward" Routine.
#
# \return  none
####################################################################################################
sub Forward {
 local $/;
 ################################################################################################
 # Require the used sub-modules
 ################################################################################################
 my $script_store_dir = "";
 my $configFile_dir   = "";
 my $docu_target      = "";
 if ( $sel_env == 1 ) 
 {
	$docu_target     = $paths{"doku"}[0];
	$configFile_dir  = "../../ElecActr/_src/";
 }
 if ($sel_env == 3)
 {
   $script_store_dir = "../DELib_GlbScripts/";
   $configFile_dir   = "../DELib_ElecActr/";
 }
 require $script_store_dir . "delib_glbscripts_functions.pm";
 require $script_store_dir . "delib_glbscripts_multiply.pm";
 require $script_store_dir . "delib_glbscripts_gendocu.pm";
 

 my $base_docu;
 my $docu;
 my $header;
 my $priv_header;
 my $meta_pavast_file;
 my $configFile;

 $configFile = $configFile_dir . $input_files{"config_txt"}[0];
  
 # get the replacementvalues
 print "Get replacement values \n";
 $replace = &delib::replaceValues($configFile);
 &Log( "process_rep :" . $replace . "\n" );


 #### generate docu
 if ( $sel_env == 1 )
 {
    print "Generate GlbTst docu for CC\n";
    $base_docu = $docu_target . $input_files{"base_doku"}[0]."_ml_fs.xml";
 }
 if ( $sel_env == 3 )
 {
    print "Generate GlbTst docu for SDOM\n";
    $base_docu 	= $input_files{"base_doku"}[0].".xml";
 }
 if ($sel_env == 3 || $sel_env == 1)
 {
    ##### multiply docu
    print "Multiply docu\n";
    $docu = &delib::multiplyDocu( $base_docu, $header, $meta_pavast_file, $priv_header, $replace );
 }
#### enf of generate docu
 ### CREATE FILES HASH
 print "create hash for generated files\n";
 @hashGenerateFiles = (
  {
   FILE    => $docu_target . $gen_files{"doku"}[0],
   CONTENT => $docu
  }
 );

}
####################################################################################################
# Routine sets data for global use.
#
# \return  none
####################################################################################################
sub SetGlobals {
 &Log("LOGFILE for DELib\n");
 &Log("------------------------------------\n\n");
}
####################################################################################################
# Handle generation process of specified array of files.
#
# Function is used to handle gneration process of files which have to be generated for this module.
#
# \param   none
# \return  none
####################################################################################################
sub Generate {
 my $name;
 local $/;
 &Log("in Generate\n");
 ################################################################################################
 # Loop through all files which have to be generated
 ################################################################################################
 print "generate files start =";
 foreach $name (@hashGenerateFiles) {
  &GenerateFile( $name->{FILE}, $name->{CONTENT} );
 }
 print "\n";
 if ( $debug_output == 1 ) {
  ################################################################################################
  # Loop through all log files which have to be generated
  ################################################################################################
  foreach $name (@hashGenerateLogFiles) {
   &GenerateFile( $name->{FILE}, $name->{CONTENT} );
  }
 }
 print " done\n";
}
####################################################################################################
# LOG
####################################################################################################
sub Log {
 $report .= shift;
}
####################################################################################################
# WIRTE LOG
####################################################################################################
sub WriteLog {
 print &GenerateFile( "log_$name.txt", $report );
}
########### copied from conf_process !!!!!!!!!! ####################################################
#---------------------------------------------------------------------------------------------------
#
# GenerateFile
#
# Writes string $fileContent to file $fileToGen. If file $fileToGen even exists
# and even contains the desired contents, this routine avoids a rewriting of the
# file. This behaviour is necessary to get more efficient make behaviour.
# If $bPavalaGen is set, the generation of PaVaLa files is avoided.
#
#---------------------------------------------------------------------------------------------------
sub GenerateFile {

 # formal parameters
 my $fileToGen   = $_[0];
 my $fileContent = $_[1];

 open( FILEOUT, "> $fileToGen" )
   or print "cannot open $fileToGen for writing, check if locked!\n";


#my @temp_arry = split ("\n", $fileContent);
#my @temp_arry = split ("\J", $fileContent);
print "=";
my @temp_arry = split ("\cJ", $fileContent);
foreach my $temp_line (@temp_arry)
{
    if ($temp_line =~ /^\s*$/)
    {
    #do nothing
    }else{
    $temp_line =~ s/\n\n/\n/g;
        chomp $temp_line;
        print FILEOUT $temp_line . "\n";
    }
}

# print FILEOUT $fileContent;
 close FILEOUT;
}
####################################################################################################
# MAIN
####################################################################################################
print "GlbTst\n";
print "select environment:\n";
print "1 for ClearCase\n";
print "2 for Nestor (GS)\n";
print "3 for eASEE (DGS) \n";
$sel_env = <STDIN>;
print "you have selected: " . $sel_env . "\n";
if ( $sel_env == 1 ) {
 print "run scripts for ClearCase !\n If you are sure please Press Y for Yes\n";
}
elsif ( $sel_env == 2 ) {
 print
   "run scripts for Nestor (GS) !\n If you are sure please Press Y for Yes\n";
}
elsif ( $sel_env == 3 ) {
 print
   "run scripts for eASEE (DGS)!\n If you are sure please Press Y for Yes\n";
}
else {
 print "no valid environment selected ! script aborted !\n";
 exit();
}
my $sure = <STDIN>;
chomp $sure;
if ( $sure eq 'Y' || $sure eq 'y' ) {
 my @timeData   = localtime(time);
 my $start_hour = $timeData[2];
 my $start_min  = $timeData[1];
 my $start_sec  = $timeData[0];
 print "Time : " . $start_hour . ":" . $start_min . ":" . $start_sec . "\n";
 &SetGlobals();
 &Forward();
 &Generate();
 
 if ($sel_env == 3)
 {
 	rename ("delib_glbtst_ml_fs.xml", "delib_glbtst_fs.xml");
 	unlink ("delib_glbtst_ml_fs.xml");
 }

 my @endtimeData = localtime(time);
 my $end_hour    = $endtimeData[2];
 my $end_min     = $endtimeData[1];
 my $end_sec     = $endtimeData[0];
 my $duration_min;
 my $duration_sec;
 $duration_min = eval( $end_min - $start_min );
 $duration_sec = eval( $end_sec - $start_sec );

 if ( $duration_sec < 0 ) {
  $duration_sec += 60;
  $duration_min -= 1;
 }
 print "End Time : " . $end_hour . ":" . $end_min . ":" . $end_sec . "\n";
 print "Time needed for generation: ";
 print $duration_min . ":";
 print $duration_sec . "\n";
 if ( $debug_output == 1 ) {
  &WriteLog();
 }
 Win32::MsgBox(
  'Please check Console for any errors. If no errors
        occured press OK to finish execution of script.',
  'DELib_$name perl scripte sind fertig'
 );
}
else {
 print "script aborted!\n";
 exit();
}
