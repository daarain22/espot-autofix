#!/tools/perl/5004/bin/perl  -w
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
#
# Service to write XDI Log-Messages into a log file in MSR ULF format
#
# !!! THIS SERVICE MAY ONLY BE USED BY DSM AND DIAGINF MODULES !!!
#
# To create a log entry, the function 'Log' has to be called. The function call is described below
# in the comment for the function
#
####################################################################################################





package dsmbas_xdi_ulf_process;
require Exporter;

@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);

use strict;
use File::Spec::Functions;

#constant values
my $ulfFileName_s = 'xdi.ulf';

#global variables
my $logfiles_target;   # directory for log files
my $gen_dumps_target;  # directory for dumps
my $rootDir_s = '';    # root directory of the PST
my $ulfFileOpen_s = 0; # indicates if the ULF log file status
                       #    0: file closed, before opening
                       #    1: file open
                       #    2: file closed, after opening
my $logCnt_s = 0;      # counter of log messages                       

####################################################################################################
# WhoAmI
####################################################################################################
sub WhoAmI
{
    return 'DSM_XDI_ULF';
}

####################################################################################################
# Register (called by conf_process)
####################################################################################################
sub Register
{
    my $target_path_arr = $_[1];

    &conf_process::Log("\n# start " . &WhoAmI() . " configuration script!\n");

    $logfiles_target  = canonpath($$target_path_arr[5]);
    $gen_dumps_target = $$target_path_arr[7];

    &conf_process::MakePathPortable(\$logfiles_target);

    #try to get root directory
    #search for /_log/ in the $logfiles_target and extract the root directory
    my $pos_s = rindex $logfiles_target, '/_log/';
    #if /_log/ was found, else the $rootDir_s will not be set (initialized with empty string)
    if ($pos_s >= 0)
    {
    	#increment $pos_s to add the last / for root directory
    	$pos_s++;
    	$rootDir_s = substr($logfiles_target, 0, $pos_s);
    }

    &OpenULFFile;
}

####################################################################################################
# SetGlobals method (called by conf_process)
####################################################################################################
sub SetGlobals
{
	# nothing to do
}

####################################################################################################
# Forward method (called by conf_process)
####################################################################################################
sub Forward
{
    &conf_process::Log("\n# begin forward phase for " . &WhoAmI() . "\n");

	# ensure that at least one entry for DSM_XDI_ULF exists in the hash
	# this is needed by DGS-SharedBuild/SAME
    if (!defined &conf_process::Pop(&WhoAmI()))
    {
        my %dummy_h = ('DGS-SharedBuild/SAME' => 'dummy');
        &conf_process::Push( &WhoAmI(), [&WhoAmI()], \%dummy_h);
    }

    # nothing to do

    # create the dump file of the DSM_XDI_ULF-Hash
    &conf_process::CreateDumpFile("$gen_dumps_target/parse.txt_DSM_XDI_ULF", &WhoAmI());
}

####################################################################################################
# generate method (called by conf_process)
####################################################################################################
sub Generate
{
    &conf_process::Log("\n# begin generate phase for " . &WhoAmI() . "\n");

    &CloseULFFile;
}

####################################################################################################
# service functions
####################################################################################################

####################################################################################################
# Log
#     creates a log entry
#     - the log-message will be written to the conf_process-log file and to xdi_ulf.xml
#     - scripts which are using this function have to set a PushIntention to this script (DSM_XDI_ULF)
#     - function can be called in the phases SetGlobals, Forward and Generate
#
# Parameters
# category_s : category of the log entry
#              supported values (in ULF): INFO, WARN, ERROR, FATAL, SYSTEM, DEBUG
#              (remark: the SWB will not be aborted by this function)
# logId_s    : Id of the log entry (e.g. DSM-Inh-Unres)
# logText_s  : message text of the log entry
# script_s   : script which produces the log entry (e.g. DSM_XDI)
# file_s     : file containing the input which causes the log entry (with absolute path)
#              If file name is not available: empty string.
# module_s   : module (architectural component) containing the input which causes the log entry
#              If module name is not available: empty string.
# logGIDs_ph : optional: hash of further GIDs which are supported by ULF
#              If the log entry in the ULF file should contain more information which is supported by ULF
#              it can be defined in a hash. The hash has the following format:
#              key  : ULF GID Name
#              value: value for the GID
#              e.g. 'ULF-LINE-NUMBER-START' => '42'
#
# Return     : string, which is written to the conf_process-log file,
#              i.e. with the complete log message
#              can be used e.g. for the call of conf_process::Exit
#
# Examples:
# &dsmbas_xdi_ulf_process::Log('WARN','DSM_Inh_Unres',
#                              'Inhibit source DFC_HUGO for FID_ALPHA does not exist',
#                              &WhoAmI(),'c:/alpha_conf.xml','ALPHA');
#
# &dsmbas_xdi_ulf_process::Log('WARN','DSM_Gen_Name','Anton...',&WhoAmI(),'c:/anton_conf.xml','ANTON',
#                              {'ULF-LINE-NUMBER-START' => '42', 'ULF-LINE-NUMBER-END' => '43'});
sub Log
{
    my $category_s = $_[0];
    my $logId_s    = $_[1];
    my $logText_s  = $_[2];
    my $script_s   = $_[3];
    my $file_s     = $_[4];
    my $module_s   = $_[5];
    my $logGIDs_ph = $_[6];
    
    #remove leading line feeds in logText_s;
    $logText_s =~ s/^\n//g;
    #remove trailing line feeds in logText_s;
    $logText_s =~ s/\n$//g;

    #normalize file path
    $file_s = canonpath($file_s);
    &conf_process::MakePathPortable(\$file_s);
    
    #increase log counter
    $logCnt_s++;
    
    ##############################################
    # enter log entry in log file of conf_process
    # format:
    # $category_s: $logId_s
    #     $logText_s
    #     File:   $file_S
    #     Module: $module_s
    my $log_s = "";
    $log_s .= "$category_s: $logId_s\n";
    $log_s .= "$logText_s";
    if ($file_s ne '')
    {
        $log_s .= "\nFile:   $file_s";
    }
    if ($module_s ne '')
    {
        $log_s .= "\nModule: $module_s";
    }
    # ensure alignment (indent all lines except first line)
    $log_s =~ s/\n/\n    /g;
    # add return
    $log_s .= "\n";
    &conf_process::Log($log_s);
    
    ##############################################
    # enter log entry into XDI ULF file
    
    # collect all GIDs for Log entry
    my %gid_h;
    $gid_h{'ULF-TOOL-NAME'} = $script_s;
    
    #according to ULR responisble, ULF-INCIDENT-BASE-URL should not be set,
    #if it does not differ from root directory of the project
    
    if ($file_s ne '')
    {
    	#remove root directory
    	$file_s =~ s/^($rootDir_s)//i;
    	
    	if (file_name_is_absolute($file_s))
    	{
    		#if path with drive letter, add ///
    		if ($file_s =~ m/^\w:/)
    		{
    			$file_s = '///' . $file_s;
    		}
    		$file_s = 'file:' . $file_s;
    	}
        $gid_h{'ULF-INCIDENT-URL'} = $file_s;
    }
    else
    {
        # . means project path; ULF-INCIDENT-URL is required
        # and project path is the best available information
        $gid_h{'ULF-INCIDENT-URL'} = '.';
    }
    if ($module_s ne '')
    {
        $gid_h{'ULF-ARCH-COMP'} = $module_s;
    }

    # add additional GIDs
    # if a given GID was already entered before, it will be overwritten, i.e. that additional given
    # GIDs have a higher priority than the information given by parameter
    if (defined $logGIDs_ph)
    {
        foreach my $gid_s (keys %$logGIDs_ph)
        {
            $gid_h{$gid_s} = $logGIDs_ph->{$gid_s};
        }
    }
    
    # short name
    # every ULF entry must have a short name which is unique in the file to reference the log entry
    # short name will have the format XDI-LogNumber
    my $shortName_s = 'XDI-' . sprintf("%05d", $logCnt_s);
    
    # create ulf entry
    my $ulf_s = "";
    $ulf_s .= "    <LOG-ENTRY TI=\"" . &XMLString($logId_s) . "\">\n";
    $ulf_s .= "        <SHORT-NAME>" . &XMLString($shortName_s) . "</SHORT-NAME>\n";
    $ulf_s .= "        <DESC>\n";
    $ulf_s .= "            <L-2 L=\"EN\">" . &XMLString($logText_s) . "</L-2>\n";
    $ulf_s .= "        </DESC>\n";
    $ulf_s .= "        <CATEGORY>" . &XMLString($category_s) . "</CATEGORY>\n";
    $ulf_s .= "        <SDG GID=\"ULF\">\n";
    foreach my $gid_s (sort keys %gid_h)
    {
        $ulf_s .= "            <SD GID=\"" . &XMLString($gid_s) . "\">" . &XMLString($gid_h{$gid_s}) . "</SD>\n";
    }
    $ulf_s .= "         </SDG>\n";
    $ulf_s .= "    </LOG-ENTRY>\n";
    
    &WriteULFFile($ulf_s);
    
    # return the log-message
    return $log_s;
}

####################################################################################################
# local functions
####################################################################################################

sub OpenULFFile
{
    my $fileName_s = catfile($logfiles_target, $ulfFileName_s);

    open (ULFFILE, ">". $fileName_s) or conf_process::Exit("Can´t create file $fileName_s");
    $ulfFileOpen_s = 1;

    # write ULF header
    my $ulfHeader_s = "";
    $ulfHeader_s .= "<?xml version=\"1.0\" encoding=\"iso-8859-1\"?>\n";
    $ulfHeader_s .= "<!DOCTYPE ULF-PROCESSING-LOG PUBLIC \"-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:ML:MSRSW.DTD//EN\" \"msrsw.ml.dtd\">\n";
    $ulfHeader_s .= "<ULF-PROCESSING-LOG>\n";
    $ulfHeader_s .= "    <ADMIN-DATA>\n";
    $ulfHeader_s .= "        <LANGUAGE>en</LANGUAGE>\n";
    $ulfHeader_s .= "        <USED-LANGUAGES>\n";
    $ulfHeader_s .= "            <L-10 L=\"EN\">English</L-10>\n";
    $ulfHeader_s .= "        </USED-LANGUAGES>\n";
    $ulfHeader_s .= "    </ADMIN-DATA>\n";

    &WriteULFFile($ulfHeader_s);
}

sub WriteULFFile
{
    my $string_s = $_[0];
    
    if ($ulfFileOpen_s == 1)
    {
        print ULFFILE $string_s;    
    }
    else
    {
        conf_process::Exit(&WhoAmI() . ": Internal Error, $ulfFileName_s is not open.")
    }    
}

sub CloseULFFile
{
    # write ULF footer
    my $ulfFooter_s = "";
    $ulfFooter_s .= "</ULF-PROCESSING-LOG>\n";
    &WriteULFFile($ulfFooter_s);

    close ULFFILE;
    $ulfFileOpen_s = 2;
}

# replace xml meta symbols (& < > ' ")
sub XMLString
{
    my $string_s = $_[0];
    
    $string_s =~ s/&/&amp;/g;
    $string_s =~ s/</&lt;/g;
    $string_s =~ s/>/&gt;/g;
    $string_s =~ s/\'/&apos;/g;
    $string_s =~ s/\"/&quot;/g;
    
    return $string_s;
}

# anonymous function
{
  1;
}

