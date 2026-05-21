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
#

package diabas_process;
require Exporter;
use conf_process;
use strict;
use conf_msr_gen;  #for msr generator
use Data::Dumper;

# Global variables
my $gen_report_target;
my $gen_csources_target;
my $gen_headers_target;
my $self_store_dir;                                 #storage location of the perl module itself.
my @hashGenerateFiles;

  # Modules to be loaded. Those module names must correspond to the package name of each module
  # and the script name must be the same, also (in lowercase of course)
  #
  # If in future more modules shall be included into DIABAS, you simply have to add them in this
  # place. No further changes have to be made, as everything else will be adapted dynamically.
  my  @listModules  = qw(ATS AVS ETC SIGNALS);

#---------------------------------------------------------------------------------------------------
# WhoAmI
#---------------------------------------------------------------------------------------------------

sub WhoAmI
{
    return 'DIABAS';
}


#---------------------------------------------------------------------------------------------------
# Register
#
# Get the target paths of the different file types which can be created in this module;
# Append the files which will be created in this file in the corresponding filelists;
# List all push intentions here.
#---------------------------------------------------------------------------------------------------
sub Register
{

    my $target_path_arr = $_[1];
	$self_store_dir  = $_[2];
    my $genfilelists    = $_[3];
    my $flist_arr       = $_[4];
    my @additional_files = ();
    my $file    ;
    conf_process::Log("# start " . WhoAmI() . " configuration script!\n");


    # Targer path to generate the report file
	$gen_report_target = $$target_path_arr[6];
}




#---------------------------------------------------------------------------------------------------
# SetGlobals
#
# Export global data here.
#
#---------------------------------------------------------------------------------------------------
sub SetGlobals
{
}




#---------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------
sub Forward
{
    conf_process::Log(" begin forward phase for " . WhoAmI() . "\n");

    my %hashDIABAS = ();
    my %temphash=();
    my $temphash=();
    my $loop;
    my $report_content = "";
    my $report_shiftview = "";
    my $report_shiftview_fileref = "";
    my $report_mcop = "";
    my @array;
    my $shiftview_set = 0;  # Variables to deal with multiple configurations of the same tag

    # Collect all the DIABAS configurations here
    $hashDIABAS{'DIABAS'}= conf_process::Pop(WhoAmI());

    # Check if DiaBas configuration is present
    if (defined ($hashDIABAS{'DIABAS'}->{'DIABAS_CONFIG'} ) )
    {
        my @configuration = @{$hashDIABAS{'DIABAS'}->{'DIABAS_CONFIG'}};

        foreach my $temp (@configuration)
        {
            if (defined ($temp->{'DIABAS_SHIFTVIEW'}->{'content'} ) )
            {
                # Check if this tag has already been defined in any other file
                if ( $shiftview_set == 0)
                {
                    if(uc($temp->{'DIABAS_SHIFTVIEW'}->{'content'}) eq 'ENABLE')
                    {
                        foreach $loop(@listModules)
                        {
                            if (conf_process::IsModuleExistent($loop))
                            {
                                my $var = $loop ."_SHIFTVIEW";
                                # Push to submodules
                                $temphash = {$var => "ENABLED"};
                                pop @array;
                                push @array,$temphash ;
                                conf_process::Push( WhoAmI(),[$loop], \@array );
                            }
                        }
                        # Set the flag to indicate that the configuration is done once in the project
                        $shiftview_set = 1;
                        $report_shiftview = "Shiftview is enabled for the DiaBas Package via configuration.\n";
                        $report_shiftview_fileref .= "Configured File: ". $temp->{'FileRef'}."\n";
                    }
                    else
                    {
                        # Set the flag to indicate that the configuration is done once in the project
                        $shiftview_set = 1;
                        $report_shiftview = "Shiftview is disabled for the DiaBas Package via configuration.\n";
                        $report_shiftview_fileref .= "Configured File: ". $temp->{'FileRef'}."\n";
                    }
                }
                else
                {
                    # Configuration is done for this tag more than once. Crash the build
                    $report_shiftview_fileref .= "Configured File: ". $temp->{'FileRef'}."\n";
                    conf_process::Exit("The tag <DIABAS_SHIFTVIEW> is configured at multiple locations. Correct the configuration.\n$report_shiftview_fileref");
                }
            }
            else
            {
                # Check if this tag has already been defined in any other file
                if ($shiftview_set == 0)
                {
                    # No tag is defined. Use the default Value
                    $report_shiftview = "Shiftview is disabled (default state) for the DiaBas Package as the tag <DIABAS_SHIFTVIEW> is not configured.\n";
                }
            }
        }
    }
    else
    {
        $report_shiftview = "Shiftview is disabled (default state) for the DiaBas Package as the tag <DIABAS_SHIFTVIEW> is not configured in the project.\n";
    }
    
    # MCOP call tree checks
    foreach $loop(@listModules)
    {
        if (conf_process::IsModuleExistent($loop))
        {
            my $var = $loop ."_MCOP_CALL_TREE";
            #Push to submodules
            $temphash = {$var => "ENABLE"};
            pop @array;
            push @array,$temphash ;
            conf_process::Push( WhoAmI(),[$loop], \@array );
        }
    }
    $report_mcop = "MCOP call tree establishment is enabled for the DiaBas Package by default.\n".
                                "The MCOP call tree establishment can no longer be disabled!\n";

    # Prepare for report File Generation

    $report_shiftview .= $report_shiftview_fileref."\n";



    # Call the function to create the report
    &Create_Report ( \$report_content, $report_shiftview, $report_mcop );

    #####################################################################################################################
    #
    #  Compatibility Check between DiaBas , DiaSrv
    #####################################################################################################################

    my %DiaBas_config = %{$hashDIABAS{'DIABAS'}};
    my $suppress_check = GetValidationCond(\%DiaBas_config);
    
    if($suppress_check eq 'DISABLE')
    {
        my $DiaSrv = GetDiaSrvVer(\%DiaBas_config);
        my @Comp_DiaBas_Ver = GetListofCompDiabasVer(\%DiaBas_config);
        my $ThisBCVersion = GetCurrentBC(\%DiaBas_config);

        if(CheckDiabasInList(\@Comp_DiaBas_Ver,$ThisBCVersion))
        {
            conf_process::Log( WhoAmI() . " : DiaBas and DiaSrv Versions integrated are compatible .\n");
        }
        elsif((CheckDiaSrvInCompTable(\%DiaBas_config,$DiaSrv)))
        {
            conf_process::Log( WhoAmI() . " : DiaBas and DiaSrv Versions integrated are compatible .\n");
        }
        else
        {
            conf_process::Exit(WhoAmI() . ": DiaSrv Version:".$DiaSrv." is not compatible with DiaBas Version:".$ThisBCVersion."!!!");
        }
    }
    else
    {
        conf_process::Log( WhoAmI() . " : DiaBas and DiaSrv Versions compatibility check is Disabled.\n");
    }


}


#---------------------------------------------------------------------------------------------------
# Generate
#
# Generate all files here.
#---------------------------------------------------------------------------------------------------
sub Generate
{
    conf_process::Log("# begin generate phase for " . WhoAmI() . "\n");
    my $name;

    # loop through all files which have to be generated
    foreach $name (@hashGenerateFiles)
    {
        conf_process::GenerateFile($name->{FILENAME},
                                   $name->{CONTENT});
    }
}

sub TwoDigits{ return "0" x (2 - length($_[0])) . $_[0]; }

#---------------------------------------------------------------------------------------------------
# BEGIN: FUNCTION TO CREATE THE REPORT FILE CONTENT
#---------------------------------------------------------------------------------------------------
sub Create_Report
{
    my $report_content = $_[0];
    my $report_shiftview = $_[1];
    my $report_mcop = $_[2];
    my @Time_Date = localtime(time());
    my $date =  ($Time_Date[5]+1900). "-".
                TwoDigits($Time_Date[4]+1). "-".
                TwoDigits($Time_Date[3]);

    my $time =  TwoDigits($Time_Date[2]). ":".
                TwoDigits($Time_Date[1]). ":".
                TwoDigits($Time_Date[0]);

    my $report_header = "\n".
                      " -----------------------------------------------------------------\n".
                      "|    DiaBas Report (configuration run at $time, $date)    |\n".
                      " -----------------------------------------------------------------\n\n";


    my $report_general_info =  "\n".
                                " -----------------------------------------------------------------\n".
                                "|                     General Information                         |\n".
                                " -----------------------------------------------------------------\n\n";

    my $report_shiftview_info = "DIABAS SHIFTVIEW INFORMATION:";
    my $report_mcop_info = "DIABAS MCOP CALL TREE IMPLEMENTATION INFORMATION:";

    $$report_content .= $report_header."\n".
                        $report_general_info."\n".
                        $report_shiftview_info."\n".
                        $report_shiftview. "\n\n".
                        $report_mcop_info."\n".
                        $report_mcop."\n";


    @hashGenerateFiles =
                        (
                            {
                               FILENAME => $gen_report_target . "/diabas_report.txt",   #generate diabas_report.txt
                               CONTENT => "$$report_content"
                            }
                        );

    return;
}

#---------------------------------------------------------------------------------------------------
# END: FUNCTION TO CREATE THE REPORT FILE CONTENT
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
# GetDiaSrvVer
#
# Identifies the DiaSrv Version integrated in the PVER and returns it.
# $_[0] Hash which contains all the DiaBas , DiaSrv versions compatible info
#
# Returns:
# DiaSrv Version integrated in this PVER.
#---------------------------------------------------------------------------------------------------
sub GetDiaSrvVer
{
    my %self = %{shift()};
    my $DiaSrvVer;
    if(exists($self{'DIASRV_CMPBLTY_CHK'}->{'DIASRV_BC_VERSION'}->{'content'}))
    {
         $DiaSrvVer= $self{'DIASRV_CMPBLTY_CHK'}->{'DIASRV_BC_VERSION'}->{'content'};
    }
    else
    {
        conf_process::Exit("SC:DiaSrv :- DiaSrv version info which is a mandatory info is missing!!!");
    }
    return $DiaSrvVer;
}

#---------------------------------------------------------------------------------------------------
# GetListofCompDiabasVer
#
# Identifies the list of DiaBas Versions that are compatible with this DiaSrv version.
# $_[0] Hash which contains all the DiaBas , DiaSrv versions compatible info
#
# Returns:
# list of DiaBas Versions.
#---------------------------------------------------------------------------------------------------
sub GetListofCompDiabasVer
{
    my %self = %{shift()};
    my @ListDiaBas;
    my @temp = @{$self{'DIASRV_CMPBLTY_CHK'}{'DIASRV_CMPBL_DIABAS_LIST'}{'DIASRV_CMPBL_DIABAS_VERSION'}};

    
    for(my $j = 0 ; $j < @temp ; $j++)
    {
        $ListDiaBas[$j] = $temp[$j]{'DIABAS_VERSION'} {'content'};
    }
    return @ListDiaBas;
}
#---------------------------------------------------------------------------------------------------
# GetCurrentBC
#
# Identifies the DiaBas Version integrated in the PVER and returns it.
# $_[0] Hash which contains all the DiaBas , DiaSrv versions compatible info
#
# Returns:
# DiaBas Version.
#---------------------------------------------------------------------------------------------------
sub GetCurrentBC
{
    my %self      = %{shift()};
    my $DiaBasVer ;
    if(exists($self{'DIABAS_CMPBLTY_CHK'}{'DIABAS_BC_VERSION'}{'content'}))
    {
         $DiaBasVer = $self{'DIABAS_CMPBLTY_CHK'}{'DIABAS_BC_VERSION'}{'content'};
    }
    else
    {
        conf_process::Exit(WhoAmI() . ": DiaBas Version which is a mandatory configuration is missing!!!");
    }
    return $DiaBasVer;
}

#---------------------------------------------------------------------------------------------------
# CheckDiabasInList
#
# Checks whether DiaBas Version integrated is one among the list of compatible versions 
# specified by Diasrv.
# $_[0] List of compatible DiaBas versions which are compatible with DiaSrv integrated.
# $_[1] Current DiaBas Version
#
# Returns:
# 1 or 0
# 1: Both the versions are compatible.
# 0: Check has failed.
#---------------------------------------------------------------------------------------------------
sub CheckDiabasInList
{
     my $ListAdr    = $_[0];
     my $ThisBC     = $_[1];
     my @ListDiaBas = @{$ListAdr};
     my $flag       = 0;

    foreach (@ListDiaBas)
    {
        if($_ eq $ThisBC)
        {
            $flag = 1;
            last;
        }
            
    }
    return $flag;
}
#---------------------------------------------------------------------------------------------------
# CheckDiaSrvInCompTable
#
# Checks whether DiaSrv Version integrated is one among the list of compatible versions 
# specified by DiaBas.
# $_[0] Hash which contains all the DiaBas , DiaSrv versions compatible info
# $_[1] Current DiaSrv Version
#
# Returns:
# 1 or 0
# 1: Both the versions are compatible.
# 0: Check has failed.
#---------------------------------------------------------------------------------------------------

sub CheckDiaSrvInCompTable
{

    my $selfAdr    = $_[0];
    my $srv        = $_[1];
    my %self       = %{$selfAdr};
    my @ver        = split(/\./,$srv);
    my $alt        = $ver[0];
    my $flag       = 0;
    my @temp_alt   = @{$self{'DIABAS_CMPBLTY_CHK'}{'DIABAS_CMPBL_DIASRV_LIST'}}; 
    my $i ; # iterator

    #find the alternative of DiaSrv

    for my $j (0..$#temp_alt)
    {

        if($alt eq $temp_alt[$j]{'DIASRV_ALTV_INFO'}{'content'} )
        {
            $flag = 1;
            $i=$j;
            last;
        }
    }
    if($flag == 0)
    {
        return 0;
    }
    else
    {
        $flag = 0;
    }
    my @temp_srv = @{$self{'DIABAS_CMPBLTY_CHK'}{'DIABAS_CMPBL_DIASRV_LIST'}[$i]{'DIABAS_CMPBL_DIASRV_VERSION'}}; 
    
    # Search whether this DiaSrv is one of the compatible versions listed by DiaBas
    for $i (0..$#temp_srv)
    {
        if($srv eq $temp_srv[$i]{'DIASRV_VERSION'}{'content'} )
        {
            $flag = 1;
            last;
        }
    }
    return $flag;
    
}

#---------------------------------------------------------------------------------------------------
# GetValidationCond
#
# Checks whether DIABAS_SUPP_CMPBLTY_CHK is configured and return the configuration. 
# $_[0] Hash which contains all the DiaBas , DiaSrv versions compatible info
#
# Returns:
# ENABLE or DISABLE
# Default : DISABLE
#---------------------------------------------------------------------------------------------------

sub GetValidationCond
{
    my %self = %{shift()};
    my $check_condn ;

    if(exists($self{'DIABAS_CONFIG'}[0]{'DIABAS_SUPP_CMPBLTY_CHK'}{'content'}))
    {
        $check_condn = $self{'DIABAS_CONFIG'}[0]{'DIABAS_SUPP_CMPBLTY_CHK'}{'content'};
    }
    else
    {
        $check_condn = 'DISABLE';
    }
    return $check_condn;
}


#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}
