#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:$
# $Namespace_:$
# $Class_____:$
# $Name______:$
# $Variant___:$
# $Revision__:$
#**********************************************************************************************************************
#</BASDKey>

####################################################################################################
# Script used to generate configuration files for Autosar RTA-OS:
#
# Author: CDG-SMT/ESB2 - Meyer, Klaus-Gerd
####################################################################################################

package rba_OsShell_PostProcess;

use strict;
use warnings;

use XML::Simple;        #read MCOP-Xml and RTA-OS arxml files
use Storable qw(nstore retrieve);#store and read data file (read file from core build phase)
use Getopt::Long;       #need to parse input parameter
use File::Find;         #find files
use Cwd;                #get pathname of current working directory
use File::Basename;     #get basename, basedir...


#use Data::Dumper;
#open (my $fh, '>', './Dumper_rbaOsShell_confparam.txt');
#print $fh Dumper( \@osError );
#close $fh;


##########################
# Miscellaneous variables
##########################
my @fnarray;        # temp data
my @rtearray;       # temp data
my $fh;             # file handle


######
# Ini
######



####################################################################################################
# Subroutines
####################################################################################################



#   #==============================#
#   # Subroutine mainPostprocess   #
#   #==============================#

=head3 Subroutine: mainPostprocess()

    Main function of step "Postprocess"

    Input paramters:  globale vars
    Returns: nothing  (writes directly to file)

=cut

mainPostprocess();

# Main of Os postprocess
sub mainPostprocess
{
    my $logfilename = "rba_OsShell_PostProcess.log";    #name of postprocess logfile

    # first get all commandline parameters
    ######################################
    my $binlist = '';      # a filename, the file contains the path/filename of the *_postprocess.bin file
    my $mcoplist = '';     #[opt] a filename, the file contains the path/filename of the mcop_coprocinfo_conf.xml file
    my $incldirs = '';     # list of include paths:  <RTAOS header include-path1> :: … :: <RTAOS header include-pathN>
    my $srcdir = '';       # path to the folder where the C files must be stored
    my $hdir = '';         # path to the folder where the H files must be stored
    my $libdir = '';       # path to the folder where the library file(s) must be stored
    my $logdir = '';       # path to the folder where log files must be stored
    my $defdir = '';       # path to the folder where other files must be stored
    my $hlist = '';        # a filename, the file needs to be generated and filled with the paths/names of the generated C files
    my $clist = '';        # a filename, the file needs to be generated and filled with the paths/names of the generated H files
    my $slist = '';        # a filename, the file needs to be generated and filled with the paths/names of the generated S files
    my $liblist = '';      # a filename, the file needs to be generated and filled with the paths/names of the generated library file(s)
    my $onames = '';       #[opt] a filename, the file needs to be generated and filled with the names of the object files, which must be deleted from os-lib
    my $msgschedlist = ''; #[opt] a filename, the file needs to be generated and filled with the paths/names of the generated msg sched file
    my $rtelist = '';      #[opt] a filename, the file needs to be generated and filled with the paths/names of the generated arxml file(s) by RTE
    my $os_gen = '';       #[opt] rtaosgen-tool home directory (only used in case of missing CUBASOS_TARGET or CUBASOS_TOOLS_GENERATOR)
    my $os_target = '';    #[opt] rtaos tricore target home directory
    my $os_genlib = '';    #[opt] switch lib generating on or off, parameter-value is a string:  on or off
    my $ioc_mcsd = '';     #[opt] path to RTE-generated MC_SupportData.arxml file (needed in case IOCNeeds.arxml is passed with parameter --rtelist)
    my $os_debugsrc ='';   #[opt] switch generation of debug source files. Debug source files are not generated if parameter is set to SWSH.
    my $arlist = '';       #[opt] a filename, the list  of autosar compatible configuration files
    my $timedcom ='';      #[opt] parameter reflect whether timed communication function is enabled

    # Option table
    my %options = ('optionsfile:s' => \&optionsfile,
                   'osgen:s'       => \$os_gen,
                   'ostarget:s'    => \$os_target,
                   'binlist=s'     => \$binlist,
                   'mcoplist:s'    => \$mcoplist,
                   'incldirs=s'    => \$incldirs,
                   'hdir=s'        => \$hdir,
                   'srcdir=s'      => \$srcdir,
                   'libdir=s'      => \$libdir,
                   'logdir=s'      => \$logdir,
                   'defdir=s'      => \$defdir,
                   'hlist=s'       => \$hlist,
                   'clist=s'       => \$clist,
                   'slist=s'       => \$slist,
                   'liblist=s'     => \$liblist,
                   'onames:s'      => \$onames,
                   'msgschedlist:s'=> \$msgschedlist,
                   'rtelist:s'     => \$rtelist,
                   'osgenlib:s'    => \$os_genlib,
                   'ioc_mcsd:s'    => \$ioc_mcsd,
		   'swsh:s'        => \$os_debugsrc,
		   'arlist:s'      => \$arlist,
		   'timedcom:s'    => \$timedcom);

    if (! GetOptions(%options))
      {
      die "\n" .
          "ERROR: Reading the tool options of '$0' has failed.\n" .
          "       Error status : " . warn();
      }

    if(!($binlist and $clist and $slist and $hlist and $liblist and $srcdir and $hdir and $logdir and $libdir and $defdir and $incldirs) )
    {
        die "Error: Missing commandline paramter, stopped";
    }

    #$os_genlib = 'off';    #for testing purpose only one could disable os-lib-gen and use sources
    if( $os_genlib eq '')
    {
        $os_genlib = 'on';  #default behaviour if no parameter is given is: on -> generate os-lib
    }
    else
    {
        if( !($os_genlib =~ /on|off/) )
        {
            die "Error: osgenlib parameter must be 'on' or 'off' but not '$os_genlib', stopped";
        }
    }

    # open logfile for output of postprocess log information
    #######################################################
    open (my $out_logfh, '>', "$logdir/$logfilename") or die $!;
    print $out_logfh "Logfile output of script rba_OsShell_PostProcess.pl\n";
    print $out_logfh "===================================================\n\n";
    print $out_logfh "rba_OsShell_PostProcess.pl started (second part of RTA-OS-Config)\n";
    print $out_logfh "RTA-OS lib generating is $os_genlib.\n";

    # read filelist_gen.postproc
    ############################
    open( $fh, '<', $binlist )       #File with Data-dump-Filename from first os script-part
         or die "Error: could not open file $binlist, stopped";
    @fnarray=<$fh>;
    close($fh);

    if($#fnarray != 0)   #only array element 0 must exist
    {
        die "Error: File $binlist must contain exactly one Filename, stopped";
    }

    #########################################################################
    # read and store data from core part of rab_OsShell into single variables
    #########################################################################
    print $out_logfh "reading input data from file $fnarray[0]\n";

    my $store_ref = retrieve("$fnarray[0]");  #storable from first script-part

    my $fileversion         = shift @$store_ref;
    if ( $fileversion ne 'Fileversion 10' )
    {
        die "Error: unknown file version number ($fileversion) of file $fnarray[0], stopped"
    }

    #save data from rba_osshell_process core phase into single variables
    my $callRtaosGen        = shift @$store_ref;
    my $selfStoreDir        = shift @$store_ref;
    my $osArxmlStoreDir     = shift @$store_ref;
    my $RTAOS_CFG_FILE      = shift @$store_ref;
    my $RTAOS_AUTO_CFG_FILE = shift @$store_ref;
    my $osTemplSched_c      = shift @$store_ref;
    my $osTemplIsr_c        = shift @$store_ref;
    my $genHFileOsShell     = shift @$store_ref;
    my $genCFileSched       = shift @$store_ref;
    my $genHFileSched       = shift @$store_ref;
    my $genCFileTimeStamp   = shift @$store_ref;
    my $genHFileTimeStamp   = shift @$store_ref;
    my $genCFileIsr         = shift @$store_ref;
    my $genSchedXmlEhooks   = shift @$store_ref;
    my $genOsReport         = shift @$store_ref;
    my $osConfig_hr         = shift @$store_ref;    #Ref to whole os config data hash
    my $SwTracingCfg_hr     = shift @$store_ref;    #
    my $ResourceSwitch      = shift @$store_ref;
    my $TaskRespTimeMon_hr  = shift @$store_ref;




    $selfStoreDir    = getcwd() . '/' . $selfStoreDir;      #make path abs
    $osArxmlStoreDir = getcwd() . '/' . $osArxmlStoreDir;

    # Load rba_OsShell_Utils module
    ###############################
    require $selfStoreDir . "rba_OsShell_Utils.pm";    #Load OS Utils

    # Load Output from MCOP tool (if given)
    #######################################

    if ($mcoplist)  #if build passes the filename of MCOPs output XML-file
    {
        #read and insert MCOP message copy processes to process list of concerned task
        readMcopProc( $mcoplist, $osConfig_hr );
    }
    else
    {
        my $t = "WARNING: No message copy information from ICE/MCOP tool provided!\n"
              . "         If this project is using MCOP, then the build must provide this file!\n";
        print $t;
        print $out_logfh $t;
    }

    # creat Schedule XML file (including MCOP-processes)
    # this file is input for EHOOKS tool
    ####################################################
    print $out_logfh "writing XML file $defdir/$genSchedXmlEhooks\n";
    rba_OsShell_Utils::writeXFileOs( $defdir.'/'.$genSchedXmlEhooks, $osConfig_hr );


    #read os template file and generate c schedule file
    print $out_logfh "reading template file $selfStoreDir$osTemplSched_c\n";
    print $out_logfh "writing schedule list $hdir/$genHFileSched\n";
    print $out_logfh "writing schedule list $srcdir/$genCFileSched\n";
    rba_OsShell_Utils::writeCHFileSchedule( $selfStoreDir.$osTemplSched_c, $hdir.'/'.$genHFileSched, $srcdir.'/'.$genCFileSched , $osConfig_hr, $TaskRespTimeMon_hr );


    #read os template file and generate c isr handler file
    print $out_logfh "reading template file $selfStoreDir$osTemplIsr_c\n";
    print $out_logfh "writing isr handler $srcdir/$genCFileIsr\n";
    rba_OsShell_Utils::writeCFileIsrhandler( $selfStoreDir.$osTemplIsr_c, $srcdir.'/'.$genCFileIsr, $osConfig_hr );

    #write TimeStamp c+h file
    print $out_logfh "writing TimeStamp h-file $hdir/$genHFileTimeStamp\n";
    print $out_logfh "writing TimeStamp c-file $srcdir/$genCFileTimeStamp\n";
    rba_OsShell_Utils::writeCHFileTimeStamp( $hdir.'/'.$genHFileTimeStamp, $srcdir.'/'.$genCFileTimeStamp , $osConfig_hr, $TaskRespTimeMon_hr, $ResourceSwitch );

    #write RasterCounter-Files (c+h)
    print $out_logfh "writing header file $hdir/rba_OsShell_RasterCnt_Prv.h\n";
    print $out_logfh "writing source file $srcdir/rba_OsShell_RasterCnt.c\n";
    writeCHRasterCounter( $hdir.'/rba_OsShell_RasterCnt_Prv.h', $srcdir.'/rba_OsShell_RasterCnt.c', $osConfig_hr );

    print $out_logfh "writing header file $hdir/rba_OsShell_LimitErrCnt_Prv.h\n";
    print $out_logfh "writing source file $srcdir/rba_OsShell_LimitErrCnt.c\n";
    writeCHLimitErrorCounter( $hdir.'/rba_OsShell_LimitErrCnt_Prv.h', $srcdir.'/rba_OsShell_LimitErrCnt.c', $osConfig_hr );

    #write $genHFileOsShell
    print $out_logfh "writing header file $hdir/$genHFileOsShell\n";
    writeHFileOsShell( $hdir.'/'.$genHFileOsShell, $osConfig_hr, $SwTracingCfg_hr, $ResourceSwitch);


    #write RTAOS arxml file
    print $out_logfh "reading RTAOS arxml file $osArxmlStoreDir$RTAOS_CFG_FILE\n";
    print $out_logfh "writing RTAOS arxml file $defdir/$RTAOS_AUTO_CFG_FILE\n";
    rba_OsShell_Utils::writeXFileRta( $osArxmlStoreDir.$RTAOS_CFG_FILE, $defdir.'/'.$RTAOS_AUTO_CFG_FILE, $osConfig_hr );


    #write OS-Report file
    print $out_logfh "writing OS report file $logdir/$genOsReport\n";
    rba_OsShell_Utils::writeFileOsReport( $logdir.'/'.$genOsReport, $osConfig_hr );


    #dump updated data for debug purpose
    nstore( $osConfig_hr, $defdir. '/' . "rba_OsShell_Postproc_Dump.bin")
         or conf_process::Exit( "Error: could not write " . $defdir . "/rba_OsShell_Postproc_Dump.bin\n");

    my $rtefilelist = '';

    #check if the rtelist parameter was passed and not empty
    if($rtelist ne '')
    {
        open( $fh, '<', $rtelist ) #file from rtelist command line parameter
             or die "Error: could not open file $rtelist, stopped";
        @rtearray=<$fh>;
        close($fh);

        foreach my $rtearray (@rtearray)
        {
            $rtefilelist .= $rtearray;
        }
    }


    # call rtaosgen.exe
    # -----------------
    # get the path to the paths to RTA-OS from the environment variables,
    # which are set bei Toolbase environment.
    #
    # If no environment variables found, try calling RTAOSGEn directly
    # In this case search this header files, needed for RTA-OS Generator:
    # memmap.h, compiler.h, compiler_cfg.h, platform_types.h, sd_types.h
    ####################################################################################
    if ($callRtaosGen)
    {
        my $result='';
        my %osheader;
        my $incpath='';

        print $out_logfh "\ncalling RTAOS generator\n";
        print $out_logfh "Input file for RTAOS generator: $defdir/$RTAOS_AUTO_CFG_FILE\n";

        #generate options for RTA-OS to run
        ###################################
        my $rtaos_opts = "$defdir/rba_OsShell_RTAOS.opt";
        my $content = '';
        if ($os_genlib eq 'off')
        {
            $content .= "--nobuild\n";          #only create source files, don't build a lib
        }
        $content .= "--debug:source\n";
        $content .= "--verbose\n";
        $content .= "--build:clean\n";
        $content .= "--include:$_\n" foreach ( split(/\s*::\s*/, $incldirs) );
        $content .= "--output:[*.h]$hdir\n";
        $content .= "--output:[*.c,*.s,*.su]$srcdir\n";
        $content .= "--output:[*.a]$libdir\n";
        $content .= "--output:[*.log,*.html,*.css]$logdir\n";
        $content .= "--output:$defdir\n";
        $content .= "--report:Configuration Summary.html\n";
        $content .= "$defdir/$RTAOS_AUTO_CFG_FILE\n";
        $content .= "$rtefilelist\n";


        # calling RTA-OS generator tool
        ###############################
        #check: if env-var CUBASOS... exist then the Build Environment is already set up (by build env.)....
        if ( exists $ENV{'CUBASOS_TOOLS_GENERATOR'} and
             exists $ENV{'CUBASOS_TARGET'}          and
             exists $ENV{'DGSB-COMPILER_1-HOME'} )       # environment vars musst exists
        {
            #calling RTA-OS via Build environment settings

            $content .= "--target_include:$ENV{'CUBASOS_TARGET'}\n";
            $content .= "--env:$ENV{'DGSB-COMPILER_1-HOME'}/htc/toolchains/tricore/v4.6.6.1-bosch-1.4/bin\n";
            print $out_logfh "creating RTA-OS options file '$rtaos_opts'\n";
            open (OPTS, '>', $rtaos_opts) or die $!;
            print OPTS $content;
            close(OPTS);

            print $out_logfh "RTA-OS generator call '$ENV{'CUBASOS_TOOLS_GENERATOR'} \@$rtaos_opts'\n";
            $result = `$ENV{'CUBASOS_TOOLS_GENERATOR'} \@$rtaos_opts`;
        }
        elsif ( -d $os_gen and
                -d $os_target )
        {
            #calling RTA-OS in a Core Mini PST environment

            $content .= "--target_include:$os_target\n";
            print $out_logfh "creating RTA-OS options file '$rtaos_opts'\n";
            open (OPTS, '>', $rtaos_opts) or die $!;
            print OPTS $content;
            close(OPTS);

            print $out_logfh "RTA-OS generator call '$os_gen/bin/rtaosgen.exe \@$rtaos_opts'\n";
            $result = `$os_gen/bin/rtaosgen.exe \@$rtaos_opts`;
        }
        else
        {
            my $t = "ERROR: RTA-OS Tools not found in Toolbase! rba_OsShell_Postprocess script searched for:\n" .
                    "$os_gen\n" .
                    "$os_target\n";
            die $t . "stopped";
        }


        print $out_logfh "\n$result\n";                     # print rtaosgen output
        if ( $result =~ m/Errors: +(\d+), +Warnings: +(\d+)/ )  # $1/$2: extract errors/warnings counts
        {
            if( $1 > 0 )    # error!
            {
                print "\nERROR: RTAOS Code Generator reports $1 errors.\n";
                print "\n$result\n";    #print message of rta-os gen directly on commandline
                print "       Check this logfile too: $logdir/$logfilename\n";
                die "stopped";
            }
            elsif( $2 > 0)  #warnings!
            {
                if( $result =~ m/Warning: Target version.*does not exist/ )
                {
                    print "\nERROR: RTAOS Code Generator 'CPU Target version does not exist'.\n";
                    print "==================== start of output message of rtaosgen.exe ====================\n";
                    print "\n$result\n";    #print message of rta-os gen directly on commandline
                    print "===================== end of output message of rtaosgen.exe =====================\n";
                    print "Fixit: Set the correct CPU target within rba_OsShell_EcucValues.arxml\n";
                    print "Check this logfile too: $logdir/$logfilename\n";
                    die "stopped";
                }
                else
                {
                    print "\nWARNING: RTAOS Code Generator reports $2 warnings.\n";
                print "         Check this logfile too: $logdir/$logfilename\n";
                }
            }
        }
        else
        {
            print "Check this logfile too: $logdir/$logfilename\n";
            die "ERROR: RTAOS Code Generator (rtaosgen.exe) not found or not executable, stopped";
        }

    } #end of if ($callRtaosGen)


    # Prepare output header and c filelists
    #################################################################################

    # The specific header and c files output directories are scanned to get a list of all
    # generated files and write a sorted list of the filenames
    opendir(H_GENDIR, $hdir) or die "Directory '$hdir' for generated header files not found, stopped";
    print $out_logfh "scanning directory '$hdir' to generate a list of all generated header file names\n";
    my @hfilenames = grep { m/\.[hH]$/ } readdir(H_GENDIR);
    print $out_logfh "writing header file list '$hlist'\n";
    open (H_GENLIST, '>', $hlist) or die $!;
    print H_GENLIST lc("$hdir/$_\n") foreach ( sort @hfilenames );
    close(H_GENLIST);
    closedir(H_GENDIR);

    # Delete unneded files (some files are part of the example startup code that ETAS provides).
    # Delete OS own disable/enable Interrupt Sources to prevent the user from wrongly using them.
    # The user must use Bosch own rba_BswSrv_...lock... functions!
    # RQONE00651854: RTA-OS Tool 5.4.3 requires DisableAllInterrupts.c internally, don't remove this file.
    my @ofilenames;
    foreach my $filename ( ("MultiCoreInit_5744.s", "MultiCoreInit_5746.s", "MultiCoreInit_5777.s", "Os_StartCores.c",
                            "EnableAllInterrupts.c", "SuspendAllInterrupts.c", "ResumeAllInterrupts.c",
                            "SuspendOSInterrupts.c", "ResumeOSInterrupts.c", "Idle.c" ) )
    {
        if( -e "$srcdir/$filename" )
        {
            unlink ( "$srcdir/$filename" );     #delete source file
            my $t_filename = lc($filename);
            $t_filename =~ s/\.(c|s)$/\.o/;
            push @ofilenames, $t_filename;      #save filename with .o extension
        }
    }

    # write a file that contains a list of object file names which must be removed from the OS-Lib.
    # MDGB will remove these files from the OS-Lib. If OS-Lib generation is off, write an empty file.
    if( $onames ne '')
    {
        open (O_GENLIST, '>', $onames) or die $!;
        if ($os_genlib eq 'on')
        {
            print O_GENLIST "$_\n" foreach ( sort @ofilenames );
        }
        close(O_GENLIST);
    }


    if ($os_genlib eq 'off')    # fill c and s filelist with all generated files if no os-lib is generated
    {
        #include s files also, because JDP-Generator generates few ASM files
        opendir(SRC_GENDIR, $srcdir) or die "Directory '$srcdir' for generated c and s files not found, stopped";

        print $out_logfh "scanning directory '$srcdir' to generate a list of all generated c file names\n";
        my @cfilenames = grep { /\.[cC]$/ } readdir(SRC_GENDIR);
        print $out_logfh "writing c file list '$clist'\n";
        open (C_GENLIST, '>', $clist) or die $!;
        print C_GENLIST lc("$srcdir/$_\n") foreach ( sort @cfilenames );
        close(C_GENLIST);

        rewinddir(SRC_GENDIR);
        print $out_logfh "scanning directory '$srcdir' to generate a list of all generated s file names\n";
        my @sfilenames = grep { /\.[sS]$/ } readdir(SRC_GENDIR);
        print $out_logfh "writing s file list '$slist'\n";
        open (S_GENLIST, '>', $slist) or die $!;
        print S_GENLIST lc("$srcdir/$_\n") foreach ( sort @sfilenames );
        close(S_GENLIST);
        closedir(SRC_GENDIR);
    }
    else    # fill c filelist with rba_OsShell own files if the os-lib is generated
    {
        #The c-filelist is also needed in case a lib is generated but then only must
        #list all c-files from the rba_OsShell-script generator.
        print $out_logfh "generate a list of all generated c-file from the rba_OsShell-script generator\n";
        print $out_logfh "writing c file list '$clist'\n";
        open (C_GENLIST, '>', $clist) or die $!;
        print C_GENLIST lc("$srcdir/$_\n") foreach ( sort ( $genCFileSched, $genCFileIsr, $genCFileTimeStamp, 'rba_OsShell_RasterCnt.c', 'rba_OsShell_LimitErrCnt.c' ) );
        close(C_GENLIST);

        open (S_GENLIST, '>', $slist) or die $!;    #create empty list (the build requires this filelist)
        close(S_GENLIST);
    }

    opendir(LIB_GENDIR, $libdir) or die "Directory '$libdir' for generated RTA-OS library not found, stopped";
    print $out_logfh "scanning directory '$libdir' to generate a list of all generated library file names\n";
    my @libfilenames = grep { /\.[aA]$/ } readdir(LIB_GENDIR);
    print $out_logfh "writing library file list '$liblist'\n";
    open (LIB_GENLIST, '>', $liblist) or die $!;
    print LIB_GENLIST lc("$libdir/$_\n") foreach ( sort @libfilenames );
    close(LIB_GENLIST);
    closedir(LIB_GENDIR);

    if ($msgschedlist ne '')
    {
        opendir(MSG_SCHED_GENDIR, $defdir) or die "Directory '$defdir' for generated RTA-OS msg sched not found, stopped";
        print $out_logfh "scanning directory '$defdir' to generate a list of the generated msg sched file name\n";
        my @msgschedfilenames = grep { /$genSchedXmlEhooks$/ } readdir(MSG_SCHED_GENDIR);
        print $out_logfh "writing msg sched file list '$msgschedlist'\n";
        open (MSG_SHED_GENLIST, '>', $msgschedlist) or die $!;
        print MSG_SHED_GENLIST lc("$defdir/$_\n") foreach ( sort @msgschedfilenames );
        close(MSG_SHED_GENLIST);
        closedir(MSG_SCHED_GENDIR);
    }

    print $out_logfh "rba_OsShell_PostProcess.pl finished\n\n";

}   #end of main function



=head1 FUNCTIONS

=head2 Common Functions

=cut

#   #=========================#
#   # Subroutine readMcopProc #
#   #=========================#

=head3 Subroutine: readMcopProc()

    Read XML file from MCOP-Tool by XMLSimple
    MCOP provides a list of tasknames and processnames, whicht must inserted into existing process list.

    Input paramters:  Mcop-XML-Filename, \%osConfig
    Returns: nothing  (writes directly to file)

=cut

# Read XML-Result file from MCOP-Tool to get a list of MCOP copy processes which then
# must be inserted into existing tasks. If the tasklist has a MCOP template
# (__Template_mcop_start__ or __Template_mcop_end__) overwrite this template with
# the given MCOP processname. Otherwise add the MCOP copy process at the beginning or
# end of the processlist.
# The Template processes are not removed from the processlist, if no MCOP copy process is
# needed for a specific task. Because the templates are not within the list of required
# processes the templates will be ignored by other functions.
sub readMcopProc
{
    my $fname           = $_[0];    #Name of MCOP XML file
    my $osConfig_hr     = $_[1];    #Hash ref to OS config

    my $mcop_hr;            # XML-Data from MCOP-Tool
    my %mcop_proc_send;     # MCOP send proc
    my %mcop_proc_recv;     # MCOP recv proc

    # read filelist
    my @fnarray=();
    open (my $fh, '<', $fname )    #File, containing MCOP-XML-Filename
         or die "ERROR: could not open file $fname, stopped";
    @fnarray=<$fh>;
    close($fh);

    die "ERROR: File $fname must contain exactly one Filename, stopped" if($#fnarray != 0);

    # read MCOP-XML-File
    ####################
    print "reading mcop process config $fnarray[0]\n";
    $mcop_hr = eval { XMLin($fnarray[0]) };
    die "ERROR: File $fnarray[0] does not exist or file content is not valid xml!\n$@" if ( $@ );   #if XMLin - Error

    if( exists $mcop_hr->{OS}->{OS_MSGCOPYINFO}->{OS_MSGRCVPROC_REQUIRE} )
    {
        if( ref( $mcop_hr->{OS}->{OS_MSGCOPYINFO}->{OS_MSGRCVPROC_REQUIRE}) eq "ARRAY" ) #true if more than one message!
        {
            foreach ( @{$mcop_hr->{OS}->{OS_MSGCOPYINFO}->{OS_MSGRCVPROC_REQUIRE}} )
            {
                $mcop_proc_recv{$_->{OS_TASKNAME}} = $_->{OS_PROCESS};  #'Taskname' => 'Mcop-Processname'
            }
        }
        else
        {
            $mcop_proc_recv{$mcop_hr->{OS}->{OS_MSGCOPYINFO}->{OS_MSGRCVPROC_REQUIRE}->{OS_TASKNAME}} = $mcop_hr->{OS}->{OS_MSGCOPYINFO}->{OS_MSGRCVPROC_REQUIRE}->{OS_PROCESS};
        }
    }

    if( exists $mcop_hr->{OS}->{OS_MSGCOPYINFO}->{OS_MSGSNDPROC_REQUIRE} )
    {
        if( ref( $mcop_hr->{OS}->{OS_MSGCOPYINFO}->{OS_MSGSNDPROC_REQUIRE}) eq "ARRAY" ) #true if more than one message!
        {
            foreach ( @{$mcop_hr->{OS}->{OS_MSGCOPYINFO}->{OS_MSGSNDPROC_REQUIRE}} )
            {
                $mcop_proc_send{$_->{OS_TASKNAME}} = $_->{OS_PROCESS};   #'Taskname' => 'Mcop-Processname'
            }
        }
        else
        {
            $mcop_proc_send{$mcop_hr->{OS}->{OS_MSGCOPYINFO}->{OS_MSGSNDPROC_REQUIRE}->{OS_TASKNAME}} = $mcop_hr->{OS}->{OS_MSGCOPYINFO}->{OS_MSGSNDPROC_REQUIRE}->{OS_PROCESS};
        }
    }

    # add MCOP message receive process to process list of concerned task
    ####################################################################
    foreach my $taskname ( keys %mcop_proc_recv )        #$taskname: Taskname of task, which needs a mcop_MsgRcv-process
    {
        my $tmcop=0;    #count number of templates found
        my $procArray_ar = $osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'};

        for( my $i = 0; $i < @$procArray_ar ; $i++ )
        {
            if( $procArray_ar->[$i] eq '__Template_mcop_start__' )
            {
                $procArray_ar->[$i] = $mcop_proc_recv{$taskname};   #overwrite template with MCOP process name
                $tmcop++;
            }
        }

        # add MCOP receive process to REQUIRED process list
        $osConfig_hr->{'REQUIRED'}{$mcop_proc_recv{$taskname}} = [ $taskname ];

        #chek $tmcop:
        # 0 = User has not set optional position of MCOP process, therefore add default position (at top of process list)
        # 1 = noting to do, MCOP process already inserted above
        # > 1 Error, to many MCOP templates!

        if( $tmcop == 0 )
        {
            unshift @$procArray_ar, $mcop_proc_recv{$taskname} ; #Standard-MCOP-Position at top of process list
        }
        elsif( $tmcop > 1 )
        {
            die "ERROR: Task $taskname contained more than one __Template_mcop_start__ MCOP process definition, stopped";
        }
    }


    # add MCOP message send process to process list of concerned task
    #################################################################
    foreach my $taskname ( keys %mcop_proc_send )        #$taskname: Taskname of task, which needs a mcop_MsgSnd-process
    {
        my $tmcop=0;    #count number of templates found
        my $procArray_ar = $osConfig_hr->{'TASKS'}{$taskname}{'PROCLIST'};

        for( my $i = 0; $i < @$procArray_ar ; $i++ )
        {
            if( $procArray_ar->[$i] eq '__Template_mcop_end__' )
            {
                $procArray_ar->[$i] = $mcop_proc_send{$taskname};   #overwrite template with MCOP process name
                $tmcop++;
            }
        }

        # add MCOP send process to REQUIRED process list
        $osConfig_hr->{'REQUIRED'}{$mcop_proc_send{$taskname}} = [ $taskname ];

        #chek $tmcop:
        # 0 = User has not set optional position of MCOP process, therefore add default position (at bottom of process list)
        # 1 = noting to do, MCOP process already inserted above
        # > 1 Error, to many MCOP templates!

        if( $tmcop == 0 )
        {
            push @$procArray_ar, $mcop_proc_send{$taskname} ; #Standard-MCOP-Position, last position of process list
        }
        elsif( $tmcop > 1 )
        {
            die "ERROR: Task $taskname contained more than one __Template_mcop_end__ MCOP process definition, stopped";
        }
    }

    return;
} #end of readMcopProc()



#   #=================================#
#   # Subroutine writeCHRasterCounter #
#   #=================================#

=head3 Subroutine: writeCHRasterCounter()

    Write RasterCounter Process and Rastercounter Variables into C+H file

    Input paramters:  C+H-Filename, \%osConfig
    Returns: nothing  (writes directly to file)

=cut

# Write RasterCounter Process and Rastercounter Variables into C+H file
sub writeCHRasterCounter
{
    my $fname_h         = $_[0];    #Name of H-file
    my $fname_c         = $_[1];    #Name of C-File
    my $osConfig_hr     = $_[2];    #Hash ref to OS config

    my $tout_h;                     #temp output h data

    open( my $fh_h, '>', $fname_h ) or die "ERROR: could not open file $fname_h, stopped";
    open( my $fh_c, '>', $fname_c ) or die "ERROR: could not open file $fname_c, stopped";

    my $Cout = rba_OsShell_Utils::getFileTemplate($fname_c);
    my $Hout = rba_OsShell_Utils::getFileTemplate($fname_h);

    $Hout =~ s!</TEMPLATE_INCLUDES/>!#include \"Std_Types.h\"!;

    my $tBaseName = basename($fname_h);
    $Cout =~ s!</TEMPLATE_INCLUDES/>!#include \"$tBaseName\"!;

    $tout_h = "/* Raster-Counter only exists for measurement purpose, not for any use in any function! */\n";

    my $tc=''; my $tv=''; my $th=''; my $th2='';
    foreach my $taskname ( @{$osConfig_hr->{'TASKLIST'}} )    #foreach Taskname
    {
        my $t = $taskname;
        $t =~ s/^OS_//;
        $t =~ s/_//g;

        $tv .= 'uint16 ' . "rba_OsShell_Cntr$t;\n";
        $th2 .= 'extern uint16 ' . "rba_OsShell_Cntr$t;\n";
        $tc .='/*!' . "\n" .
             '********************************************************************' . "\n" .
             '* \brief       Increment raster counter of ' . "rba_OsShell_Cntr${t}_Proc\n" .
             '* \param       void' . "\n" .
             '* \return      void' . "\n" .
             '********************************************************************' . "\n" .
             '*/' . "\n" .
             'void ' . "rba_OsShell_Cntr${t}_Proc(void)" . "\n" .
             '{' . "\n" .
             "    rba_OsShell_Cntr$t++;" . "\n" .
             '}' . "\n\n\n";

         $th .= 'void ' . "rba_OsShell_Cntr${t}_Proc(void);\n";

    }

    # insert raster counter variables
    $tv =   "#define RBA_OSSHELL_START_SEC_VAR_CLEARED_16\n" .
            "#include \"rba_OsShell_MemMap.h\"\n" .
            $tv .
            "#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_16\n" .
            "#include \"rba_OsShell_MemMap.h\"\n\n";

    $Cout =~ s!</TEMPLATE_VARIABLES/>!$tv!;

    # insert raster counter code
    $tc =   "#define RBA_OSSHELL_START_SEC_CODE\n" .
            "#include \"rba_OsShell_MemMap.h\"\n" .
            $tc .
            "#define RBA_OSSHELL_STOP_SEC_CODE\n" .
            "#include \"rba_OsShell_MemMap.h\"\n\n";

    $Cout =~ s!</TEMPLATE_CODE/>!$tc!;

    #insert externs and prototypes in header file for raster counter
    $th2=   "#define RBA_OSSHELL_START_SEC_VAR_CLEARED_16\n" .
            "#include \"rba_OsShell_MemMap.h\"\n" .
            $th2 .
            "#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_16\n" .
            "#include \"rba_OsShell_MemMap.h\"\n\n";

    $th =   "#define RBA_OSSHELL_START_SEC_CODE\n" .
            "#include \"rba_OsShell_MemMap.h\"\n" .
            $th .
            "#define RBA_OSSHELL_STOP_SEC_CODE\n" .
            "#include \"rba_OsShell_MemMap.h\"\n\n";

    $tout_h .= $th2 . "\n\n" . $th;
    $Hout =~ s!</TEMPLATE_EXTERNS/>!$tout_h!;

    # remove unused Templates, dump data to file, close all files and exit
    #---------------------------------------------------------------------
    $Hout =~ s!</TEMPLATE_.*/>!!g;
    $Cout =~ s!</TEMPLATE_.*/>!!g;
    print $fh_h $Hout;
    print $fh_c $Cout;
    close($fh_h);
    close($fh_c);

    return;
} #end of writeCHRasterCounter()




# Write LimitErrorCounter Process and LimitErrorCounter Variables into C+H file
sub writeCHLimitErrorCounter
{
    my $fname_h         = $_[0];    #Name of H-file
    my $fname_c         = $_[1];    #Name of C-File
    my $osConfig_hr     = $_[2];    #Hash ref to OS config

    my $tout_h;                     #temp output h data

    open( my $fh_h, '>', $fname_h ) or die "ERROR: could not open file $fname_h, stopped";
    open( my $fh_c, '>', $fname_c ) or die "ERROR: could not open file $fname_c, stopped";

    my $Cout = rba_OsShell_Utils::getFileTemplate($fname_c);
    my $Hout = rba_OsShell_Utils::getFileTemplate($fname_h);

    $Hout =~ s!</TEMPLATE_INCLUDES/>!#include \"Std_Types.h\"\n#include \"Os.h\"!;

    my $tBaseName = basename($fname_h);
    $Cout =~ s!</TEMPLATE_INCLUDES/>!#include \"$tBaseName\"\n#include \"Os.h\"!;
    $Cout =~ s!</TEMPLATE_DEFINES/>!#define RBA_OSSHELL_INCR_CNTR_ERR_LIMIT(x)  if ((x) < 255) \\\n{ \\\n\t(x)++; \\\n}\\\nelse\\\n{\\\n}\n!;


    $tout_h .= "/* LimitError-Counter only exists for measurement purpose, not for any use in any function! */\n";




    my $tc=''; my $tv=''; my $th=''; my $th2=''; my $tLimitErr=''; my $ifelsecase='if     ';
    foreach my $taskname ( @{$osConfig_hr->{'TASKLIST'}} )    #foreach Taskname
    {
        my $t = $taskname;
        $t =~ s/^OS_//;
        $t =~ s/_//g;

        $tv .= 'uint8 ' . "rba_OsShell_CntrErrLimit$t;\n";
        $th2 .= 'extern uint8 ' . "rba_OsShell_CntrErrLimit$t;\n";
		$tLimitErr .= "\t" . "$ifelsecase (TaskID == $taskname)" . (" " x (35 - length($taskname))) . "{RBA_OSSHELL_INCR_CNTR_ERR_LIMIT(rba_OsShell_CntrErrLimit$t)}\n";
		$ifelsecase='else if';
    }

    $tc .='/*!' . "\n" .
   '********************************************************************' . "\n" .
	'* \brief       Increment Limit Error Counter depending on the Task' . "\n" .
	'* \param       void' . "\n" .
	'* \return      void' . "\n" .
	'********************************************************************' . "\n" .
	'*/' . "\n" .
	'void ' . "rba_OsShell_IncCntrErrLimit(TaskType TaskID)" . "\n" .
	'{' . "\n" .
             $tLimitErr .
			 "\telse " . (" " x 50) . "{RBA_OSSHELL_INCR_CNTR_ERR_LIMIT(rba_OsShell_CntrErrLimitUnknownTask)}\n" .
             '}' . "\n\n\n";
         $th .= 'void ' . "rba_OsShell_IncCntrErrLimit(TaskType TaskID);\n";

    $tv =   "#define RBA_OSSHELL_START_SEC_VAR_ERRCNTR_8\n" .
            "#include \"rba_OsShell_MemMap.h\"\n" .
            $tv .
            "uint8 rba_OsShell_CntrErrLimitUnknownTask;\n" .
            "#define RBA_OSSHELL_STOP_SEC_VAR_ERRCNTR_8\n" .
            "#include \"rba_OsShell_MemMap.h\"\n\n";

    $Cout =~ s!</TEMPLATE_VARIABLES/>!$tv!;

    # insert Limit Error counter code
    $tc =   "#define RBA_OSSHELL_START_SEC_CODE\n" .
            "#include \"rba_OsShell_MemMap.h\"\n" .
            $tc .
            "#define RBA_OSSHELL_STOP_SEC_CODE\n" .
            "#include \"rba_OsShell_MemMap.h\"\n\n";

    $Cout =~ s!</TEMPLATE_CODE/>!$tc!;

    #insert externs and prototypes in header file for Limit Error counter
    $th2=   "#define RBA_OSSHELL_START_SEC_VAR_ERRCNTR_8\n" .
            "#include \"rba_OsShell_MemMap.h\"\n" .
            $th2 .
            "extern uint8 rba_OsShell_CntrErrLimitUnknownTask;\n" .
            "#define RBA_OSSHELL_STOP_SEC_VAR_ERRCNTR_8\n" .
            "#include \"rba_OsShell_MemMap.h\"\n\n";

    $th =   "#define RBA_OSSHELL_START_SEC_CODE\n" .
            "#include \"rba_OsShell_MemMap.h\"\n" .
            $th .
            "#define RBA_OSSHELL_STOP_SEC_CODE\n" .
            "#include \"rba_OsShell_MemMap.h\"\n\n";

    $tout_h .= $th2 . "\n\n" . $th;
    $Hout =~ s!</TEMPLATE_EXTERNS/>!$tout_h!;

    # remove unused Templates, dump data to file, close all files and exit
    #---------------------------------------------------------------------
    $Hout =~ s!</TEMPLATE_.*/>!!g;
    $Cout =~ s!</TEMPLATE_.*/>!!g;

    print $fh_h $Hout;
    print $fh_c $Cout;
    close($fh_h);
    close($fh_c);
    return;
} #end of writeCHLimitErrorCounter()
#   #==============================#
#   # Subroutine writeHFileOsShell #
#   #==============================#

=head3 Subroutine: writeHFileOsShell()

    Write OS Header file

    Input paramters:  Header-Filename, \%osConfig
    Returns: nothing  (writes directly to file)

=cut

# Write OS header file
sub writeHFileOsShell
{
    my $fname           = $_[0];    #Name of Header file
    my $osConfig_hr     = $_[1];    #Hash ref to OS config
    my $swTracing_hr    = $_[2];    #Hash ref to swTracing config
    my $ResourceConfig_hr = $_[3];

    my $tout;                       #temp output data

    open( $fh, '>', $fname ) or die "ERROR: could not open file $fname, stopped";

    my $Hout = rba_OsShell_Utils::getFileTemplate($fname);

    $Hout =~ s!</TEMPLATE_INCLUDES/>!/* #include \"Std_Types.h\"*/\n#include \"Mcu_Cfg_Machine.h\"!;

    foreach my $taskname ( @{$osConfig_hr->{'TASKLIST'}} )    #foreach Taskname create a "CoreID" define
    {
        $tout .= "#define ${taskname}_CoreID $osConfig_hr->{'RTA_GENERALCFG'}{'APPLICATIONIDS'}{$osConfig_hr->{'TASKS'}{$taskname}{'CONFIG'}{'OWNINGAPP'}}\n";
    }


    my $SwTracing = $swTracing_hr->{'rba_SwTrace_ResConfig'};
    my $SwTracingConf;
    if(defined $SwTracing)
    {
        $SwTracingConf = "RBA_OSSHELL_SWTRACE_CONFIGURED";
    }
    else
    {
        $SwTracingConf = "RBA_OSSHELL_SWTRACE_NOTCONFIGURED";
    }

    $tout .= "\n";
    $tout .= "#define RBA_OSSHELL_SWTRACE_CONFIGURED    1U\n";
    $tout .= "#define RBA_OSSHELL_SWTRACE_NOTCONFIGURED 2U\n";
    $tout .= "#define RBA_OSSHELL_SWTRACE               $SwTracingConf\n";
    $tout .= "\n";

    my $ResourceConfig = $ResourceConfig_hr->{'rba_OsShell_ResourceConfiguration_Switch'}{'content'};
    if(defined $ResourceConfig)
    {
        if($ResourceConfig eq 'ResourceON')
        {
            $ResourceConfig = "RBA_OSSHELL_RESOURCESWITCH_ON";
        }
        elsif($ResourceConfig eq 'ResourceOFF')
        {
            $ResourceConfig = "RBA_OSSHELL_RESOURCESWITCH_OFF";
        }
        else
        {
            die "Error: Parameter rba_OsShell_ResourceConfiguration_Switch has a wrong value\n";
        }
    }
    else
    {
        die "Error: Container rba_OsShell_ResourceConfiguration was not configured\n";
    }

    $tout .= "\n";
    $tout .= "#define RBA_OSSHELL_RESOURCESWITCH_ON    1U\n";
    $tout .= "#define RBA_OSSHELL_RESOURCESWITCH_OFF   2U\n";
    $tout .= "#define RBA_OSSHELL_RESOURCESWITCH       $ResourceConfig\n";
    $tout .= "\n";

    my $LimitConfig = $ResourceConfig_hr->{'rba_OsShell_StackLimitConfiguration_Switch'}{'content'};
    if(($LimitConfig eq 'Disabled') && (defined $ResourceConfig_hr->{'rba_OsShell_StackLimitConfiguration'}{'rba_OsShell_StackLimitConfiguration__KEY'}{'content'} ))
    {
        die "Error: Container rba_OsShell_StackLimitConfiguration configured but rba_OsShell_StackLimitConfiguration_Switch was not configured\n";
    }


    if(($LimitConfig eq 'Enabled') && ($ResourceConfig eq 'RBA_OSSHELL_RESOURCESWITCH_ON'))
    {
        $tout .= "\n";
        $tout .= "#define RBA_OSSHELL_STACKLIMITCONFIGURATION   STD_ON\n";

        my $temp_StackLimit = 0;
        for (my $i = 1; $i < 7; $i++)
        {
             $temp_StackLimit = $ResourceConfig_hr->{'rba_OsShell_StackLimitConfiguration'}{'rba_OsShell_StackLimit'.$i}{'content'};
             if(defined $temp_StackLimit)
             {
                 if (( $temp_StackLimit < 1 ) or ( $temp_StackLimit > 99 ))
                 {
                       die "\n Error: Configured 'rba_OsShell_StackLimit$i' is out of range, it should be in Percentage(1..99)\n";
                 }
                $tout .= "\n";
                $tout .= "#define RBA_MULTISTACKTRACE_LIMIT".($i+1)."_CONFIGURATION       $temp_StackLimit\n";
             }
        }
        $tout .= "\n";
    }
    elsif($LimitConfig eq 'Disabled')
    {
        $tout .= "\n";
        $tout .= "#define RBA_OSSHELL_STACKLIMITCONFIGURATION   STD_OFF\n";
        $tout .= "\n";
    }
    else
    {
        die "Error: Container rba_OsShell_ResourceConfiguration_Switch was not configured but rba_OsShell_StackLimitConfiguration is Enabled \n";
    }


$tout .= <<C_CODE_SECTION;
#if(RBA_OSSHELL_SWTRACE == RBA_OSSHELL_SWTRACE_CONFIGURED)
#  if(MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#    define RBA_SWTRACE_BSS_RAM_0 .T1_bssCore2
#    define RBA_SWTRACE_TRACEBUFFER_RAM_0 .T1_traceBufferCore2
#    define RBA_SWTRACE_BSS_RAM_1 .T1_bssCore0
#    define RBA_SWTRACE_TRACEBUFFER_RAM_1 .T1_traceBufferCore0
#    define RBA_SWTRACE_BSS_RAM_2 .T1_bssCore1
#    define RBA_SWTRACE_TRACEBUFFER_RAM_2 .T1_traceBufferCore1
#  endif
#  if(MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#    define RBA_SWTRACE_BSS_RAM_0 .T1_bssCore0
#    define RBA_SWTRACE_TRACEBUFFER_RAM_0 .T1_traceBufferCore0
#    define RBA_SWTRACE_BSS_RAM_1 .T1_bssCore1
#    define RBA_SWTRACE_TRACEBUFFER_RAM_1 .T1_traceBufferCore1
#    define RBA_SWTRACE_BSS_RAM_2 .T1_bssCore2
#    define RBA_SWTRACE_TRACEBUFFER_RAM_2 .T1_traceBufferCore2
#  endif
#endif
C_CODE_SECTION


    $Hout =~ s!</TEMPLATE_DEFINES/>!$tout!;

    # remove unused Templates, dump data to file, close all files and exit
    #---------------------------------------------------------------------
    $Hout =~ s!</TEMPLATE_.*/>!!g;
    print $fh $Hout;
    close($fh);

    return;
} #end of writeHFileOsShell()



#   #=========================#
#   # Subroutine optionsfile #
#   #=========================#

=head3 Subroutine: optionsfile()

    Read command line options from a file.

    Input paramters:  Option, Filename
    Returns: nothing

=cut

# Read command line options from a file
sub optionsfile
{
  my ($optionname, $filename) = @_;

  # Read in command file
  open(OF, "<$filename") || die "\n" . "ERROR: Unable to read command options from optionsfile '$filename'.\n";
  my $content = join('', <OF>);
  close(OF);

  # Flatten content into one single line
  $content =~ s/\\\015?\012/ /g;  # Join multi-lines
  $content =~ s/\015?\012/ /g;    # Replace newlines by blanks

  # Split content of command file into "--option argument" chunks,
  # and push 'em into @ARGV so GetOptions() can handle it
  foreach my $option (split(/--/, $content))
    {
    next unless $option =~ /^(\S+)[\s\"\']*(.*?)[\s\"\']*$/;
    push(@ARGV, "--$1");
    push(@ARGV, $2) if $2;
    }

  return;
}


####################################################################################################
# Module has to return true as the last statement to indicate successful loading and
# execution of any initialization code.
####################################################################################################
{
  1;
}

# end of file rba_OsShell_PostProcess.pl
