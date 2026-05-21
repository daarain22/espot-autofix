#/*<RBHead>
# *********************************************************************************************************************
# *                                                                                                                   *
# *                                             ROBERT BOSCH GMBH                                                     *
# *                                                 STUTTGART                                                         *
# *                                                                                                                   *
# *                                 Alle Rechte vorbehalten - All rights reserved                                     *
# *                                                                                                                   *
# *********************************************************************************************************************
# *
# *    __   __   ___  ___
# *   /_ / /  / /__  /    /__/
# *  /__/ /__/ __ / /__  /  /
# *
# *
# *********************************************************************************************************************
# *    Administrative Information (automatically filled in by eASEE)                                                  *
# *********************************************************************************************************************
# *
# * $Filename__:$
# *
# * $Author____:$
# *
# * $Function__:$
# *
# *********************************************************************************************************************
# * $Domain____:$
# * $User______:$
# * $Date______:$
# * $Class_____:$
# * $Name______:$
# * $Variant___:$
# * $Revision__:$
# * $Type______:$
# * $State_____:$
# *
# *********************************************************************************************************************
# * List Of Changes
# *
# * $History$
# *
# *
# *********************************************************************************************************************
#</RBHead>*/

package rba_IoSigIfAdapt_Stm;
use strict;
use warnings;
use conf_process;

#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate
{

    my $dirHeaders_s   = $_[1][1];
    my $path_reports_s = $_[1][6];
    my $dirScripts_s   = $_[2];

    # Get the ECUC values for this module
    my $nameAction_s = 'rba_IoSigIfAdapt_Generate';
    my $ecucStm_ph   = conf_process::Pop('rba_IoSigIfAdapt_Stm');
    my $stmConfig_ph;

    # Check if there are configuration values available
    if ( defined $ecucStm_ph )
    {
        $stmConfig_ph = GetConfig( $nameAction_s, $ecucStm_ph );
    }

    # Invoke the actual generator methods
    GenerateStmCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, $stmConfig_ph );
    GenerateStmH( $nameAction_s, $dirScripts_s, $dirHeaders_s);

    conf_process::Log("File generation finished.");
} ## end sub Generate


#----------------------------------------------------------------------------------------------------------------------
# GetConfig: Checks the validity of the configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetConfig
{

    # Store supplied information and declare result hash
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];

    my %result_h;

    # Validate and store the development error detection switch
    my $ecucDevErrorDetect_ph = $ecuc_ph->{'rba_IoSigIfAdapt_Stm_General'}->{'rba_IoSigIfAdapt_Stm_DevErrorDetect'};
    if ( !defined($ecucDevErrorDetect_ph) )
    {
        conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
    }
    $result_h{'rba_IoSigIfAdapt_Stm_DevErrorDetect'} = conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'} );

    # Validate and store the development error detection switch
    my $ecucIoDiagPsDetect_ph = $ecuc_ph->{'rba_IoSigIfAdapt_Stm_General'}->{'rba_IoSigIfAdapt_IoDiagPs_Api'};
    if ( !defined($ecucIoDiagPsDetect_ph) )
    {
        conf_process::Exit("ERROR ($nameAction_s): No IoDiagPs setting found!");
    }
    $result_h{'rba_IoSigIfAdapt_IoDiagPs_Api'} = conf_process::GetBoolean( $ecucIoDiagPsDetect_ph->{'content'} );

    # Validate and store the development error detection switch
    my $ecucIoSigStmDetect_ph = $ecuc_ph->{'rba_IoSigIfAdapt_Stm_General'}->{'rba_IoSigIfAdapt_IoSigStm_Api'};
    if ( !defined($ecucIoSigStmDetect_ph) )
    {
        conf_process::Exit("ERROR ($nameAction_s): No IoSigStm setting found!");
    }
    $result_h{'rba_IoSigIfAdapt_IoSigStm_Api'} = conf_process::GetBoolean( $ecucIoSigStmDetect_ph->{'content'} );


    # Return result
    return \%result_h;
} ## end sub GetConfig


#----------------------------------------------------------------------------------------------------------------------
# GenerateStmCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateStmCfgH
{

    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $stmConfig_ph     = $_[3];

    my $cy150MemApi_s;
    my $contentsGenFile_s;
    my $ps_Configured;
    my $ecuc_Signals_Avilable_ph   = conf_process::Pop('rba_IoSigIfAdapt_Stm');
    if ( defined($stmConfig_ph) )
    {

        # Load the template file
        my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Cfg_Stm.ht';
        conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
        $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s );

        # Fill out the RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT section
        my $devErrorReport_s = ( $stmConfig_ph->{'rba_IoSigIfAdapt_Stm_DevErrorDetect'} != 0 ) ? 'STD_ON' : 'STD_OFF';
        $devErrorReport_s = CreateDefine( 'RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT', $devErrorReport_s );
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT\/>\n/$devErrorReport_s/;

        # Fill out the RBA_IOSIGIFADAPT_IODIAGPS_API_ACTIVE section
        my $ioDiagPsReport_s = ( $stmConfig_ph->{'rba_IoSigIfAdapt_IoDiagPs_Api'} != 0 ) ? 'STD_ON' : 'STD_OFF';
        $ioDiagPsReport_s = CreateDefine( 'RBA_IOSIGIFADAPT_IODIAGPS_API_ACTIVE', $ioDiagPsReport_s );
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_IODIAGPS_API_ACTIVE\/>\n/$ioDiagPsReport_s/;

        # Fill out the RBA_IOSIGIFADAPT_IODSIGSTM_API_ACTIVE section
        my $ioSigStmReport_s = ( $stmConfig_ph->{'rba_IoSigIfAdapt_IoSigStm_Api'} != 0 ) ? 'STD_ON' : 'STD_OFF';
        $ioSigStmReport_s = CreateDefine( 'RBA_IOSIGIFADAPT_IODSIGSTM_API_ACTIVE', $ioSigStmReport_s );
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_IODSIGSTM_API_ACTIVE\/>\n/$ioSigStmReport_s/;

        #Check the Cy150 memory api is enabled or not
        if(exists($ecuc_Signals_Avilable_ph->{'rba_IoSigIfAdapt_Stm_Device'}))
        {
            my $cy150_Device_ph = $ecuc_Signals_Avilable_ph->{'rba_IoSigIfAdapt_Stm_Device'};
            my $cy150_KeyItem_ph = $cy150_Device_ph->{'rba_IoSigIfAdapt_Stm_DeviceCompName'};
            my $cy150Key_s = $cy150_KeyItem_ph->{'content'};

            if(($cy150Key_s eq "rba_IoExtCy150"))
            {
            	# Memory Api of CY150 is active.
                $cy150MemApi_s= CreateDefine( 'RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE', 'STD_ON' );
            }
        }
        else
        {
             # Memory Api of CY150 is disabled.
             $cy150MemApi_s= CreateDefine( 'RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE', 'STD_OFF' );
        }##end if(exists($ecuc_Cy150_MemApi_ph->{'rba_IoSigIfAdapt_Stm_Device'}))
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE\/>\n/$cy150MemApi_s/;

        #Check the PowerStage configured from IoSigStm
        if(exists($ecuc_Signals_Avilable_ph->{'rba_IoSigIfAdapt_Stm_Ps'}))
        {
            my $ecucSignals_ph;
            my $psConfigured_ph;
            my %ps_Exits_h;
            foreach $psConfigured_ph (@{$ecuc_Signals_Avilable_ph->{'rba_IoSigIfAdapt_Stm_Ps'}})
            {
                my $psSelected_s = $psConfigured_ph->{'rba_IoSigIfAdapt_Stm_Ps__KEY'}{'content'};
                my $psSignalId_s = $psConfigured_ph->{'rba_IoSigIfAdapt_Stm_SignalId'}{'content'};
                $ps_Exits_h{$psSignalId_s} = $psSelected_s ;
            }
            if(exists($ps_Exits_h{0}) && !exists($ps_Exits_h{1}))
            {
                $ps_Configured.= CreateDefine( 'RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED', 'STD_ON' );
                $ps_Configured.= CreateDefine( 'RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED', 'STD_OFF' );
                $ps_Configured.=
                      CreateDefine(" rba_IoSigIfAdapt_Stm_Ps1","rba_IoSigDioConf_rba_IoSigDio_Signal_$ps_Exits_h{0}");
            }
            elsif(!exists($ps_Exits_h{1}) && exists($ps_Exits_h{0}))
            {
                $ps_Configured.= CreateDefine( 'RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED', 'STD_OFF' );
                $ps_Configured.= CreateDefine( 'RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED', 'STD_ON' );
                $ps_Configured.=
                      CreateDefine(" rba_IoSigIfAdapt_Stm_Ps2","rba_IoSigDioConf_rba_IoSigDio_Signal_$ps_Exits_h{1}");
            }
            elsif(exists($ps_Exits_h{1}) && exists($ps_Exits_h{0}))
            {
                $ps_Configured.= CreateDefine( 'RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED', 'STD_ON' );
                $ps_Configured.= CreateDefine( 'RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED', 'STD_ON' );
                $ps_Configured.=
                     CreateDefine(" rba_IoSigIfAdapt_Stm_Ps1","rba_IoSigDioConf_rba_IoSigDio_Signal_$ps_Exits_h{0}");
                $ps_Configured.=
                     CreateDefine(" rba_IoSigIfAdapt_Stm_Ps2","rba_IoSigDioConf_rba_IoSigDio_Signal_$ps_Exits_h{1}");
            }

        }# end of if(exists($ecuc_Signals_Avilable_ph->{'rba_IoSigIfAdapt_Stm_Ps'}))
        else
        {
            # Stm powerstage are not configured.
            $ps_Configured.= CreateDefine( 'RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED', 'STD_OFF' );
            $ps_Configured.= CreateDefine( 'RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED', 'STD_OFF' );

        }##end if(exists($ecuc_Stm_Avilable_ph->{'rba_IoSigStm_IoSigIfAdapt_StmApi'}))
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_STM_PS_CONFIGURATION\/>\n/$ps_Configured/;

    } ## end if ( defined($stmConfig_ph...))

    else
    {
        $contentsGenFile_s  = "#ifndef RBA_IOSIGIFADAPT_CFG_STM_H\n";
        $contentsGenFile_s .= "#define RBA_IOSIGIFADAPT_CFG_STM_H\n";
        # Replace the content of the template with just one line for the switch to deactivate the module's code
        $contentsGenFile_s .= CreateDefine( 'RBA_IOSIGIFADAPT_STM_CFG_MODULE_ACTIVE', 'STD_OFF' );
        $contentsGenFile_s .= CreateDefine( 'RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE', 'STD_OFF' );
        $contentsGenFile_s .= "#endif\n";

    } ## end else [ if ( defined($stmConfig_ph...))]

    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigIfAdapt_Cfg_Stm.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

} ## end sub GenerateStmCfgH
#----------------------------------------------------------------------------------------------------------------------
# GenerateStmH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateStmH
{

    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Stm.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s );

    # Write the filled out template to the output file
    my $nameGenFile_s = 'stm.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateStmH

#----------------------------------------------------------------------------------------------------------------------
# CreateDefine
#
# Subroutine to generate a #define
#
# Parameters:
# $_[0]: Name of the define to be generated
# $_[1]: Value which should be assigned to the define
#
# Return value:
# 0: #define text as a scalar
#----------------------------------------------------------------------------------------------------------------------
sub CreateDefine
{
    my $name_s  = $_[0];
    my $value_s = $_[1];

    return sprintf( "#define %-55s %s\n", $name_s, $value_s );
} ## end sub CreateDefine

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
  1;
}