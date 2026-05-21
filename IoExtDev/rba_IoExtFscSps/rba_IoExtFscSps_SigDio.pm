#!/usr/bin/perl -w
#
########################################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
########################################################################################################################
#

package rba_IoExtFscSps_SigDio;

use conf_process;
use strict;
use warnings;
use Data::Dumper;
use rba_IoExtFscSps_Library qw(exitError getEcuContent getEcuValue getContainers);


########################################################################################################################
#
# Constructor
#
# Initialise a DIO signal.
# If ecuc values are provided as input the ecuc values are parsed.
# If only a SignalDio string provided initialise a dummy dio signal to fill up unused data in post build data sets.
#
#
# \param   [0]  Self object
#
#          Parameter set option 1 - Initialises from ecuc values:
#          [datPtr]       Ecuc values coming from tag rba_IoExtFscSps_SignalDio
#
########################################################################################################################
sub new
{
    my $proto_s = shift(@_);
    my $class_s = ref($proto_s) || $proto_s;
    my %PARA_h  = @_;

    my $self_ph = {};
    bless($self_ph, $class_s);
    #-------------------------------------------------------------------------------------------

    #-------------------------------------------------------------------------------------------
    # check the input parameter
    unless(exists($PARA_h{datPtr})) { exitError("rba_IoExtFscSps_Dio::new Configuration 'datPtr' must be given");    }

    #---------------------------------------------------------------------------------------------------------------------
    # Setup config set name and configuration source
    $self_ph->{Type}                   = "DIO";
    $self_ph->{Module}                 = getEcuValue  ($PARA_h{datPtr}, 'Module',                           "DUMMY");
    $self_ph->{FileRef}                = getEcuValue  ($PARA_h{datPtr}, 'FileRef',                          "DUMMY");
    $self_ph->{SigName}                = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_SignalDio__KEY'           );
    $self_ph->{CustSpecName}           = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_CustSpecName',     "DUMMY");

    my @connector_a                    = getContainers($PARA_h{datPtr}, 'rba_IoExtFscSps_Connector',              1);
    if ( 1 != scalar @connector_a )
    {
        exitError( "rba_IoExtFscSps_Dio::new [".$self_ph->{SigName}."]                          \n".
                   "rba_IoExtFscSps_Connector : DIO-signal is routed to more then one SPS-signal\n".
                   "-----------------------------------------------------------------------------\n".
                   "please check:\n".
                   Dumper($PARA_h{datPtr})
                 );
    }
    $self_ph->{Connector}              = getEcuValue($connector_a[0], 'content' );
    $self_ph->{Connector}              =~ m/_(\d+)$/ || exitError("rba_IoExtFscSps_Dio::new [".$self_ph->{SigName}."]             \n".
                                                                  "<rba_IoExtFscSps_Connector> hold    : ".$self_ph->{Connector}."\n".
                                                                  "<rba_IoExtFscSps_Connector> must be : like SPS_0_(d+)          \n".
                                                                  "-------------------------------------------------------------- \n".
                                                                  "please check:\n".
                                                                  Dumper($PARA_h{datPtr})
                                                                 );
    $self_ph->{SpsName}                = "SPS".$1;

    $self_ph->{DiagTestPulseDurActive} = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_DiagTestPulseDurActive', "DUMMY");
    $self_ph->{DiagTestPulseDurIdle}   = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_DiagTestPulseDurIdle',   "DUMMY");
    $self_ph->{OutDiagCurrent}         = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_OutDiagCurrent',         1      );
    if( 0 == conf_process::GetBoolean($self_ph->{OutDiagCurrent}))
    {
        exitError( "rba_IoExtFscSps_Dio::new [".$self_ph->{SigName}."]                                  \n".
                   "OutDiagCurrent : ".$self_ph->{OutDiagCurrent}." is not supported for DIO-SPS-signal \n".
                   "                 the FscSps only support 1 (true) -> enable diagnosis current       \n".
                   "----------------------------------------------------------------------------------- \n".
                   "please check:                                                                       \n".
                   Dumper($PARA_h{datPtr})
                 );
    }
    $self_ph->{OutProtectStrategy}     = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_OutProtectStrategy', "SwitchOff");
    if( "SwitchOff" ne $self_ph->{OutProtectStrategy} )
    {
        exitError( "rba_IoExtFscSps_Dio::new [".$self_ph->{SigName}."]                                          \n".
                   "OutProtectStrategy : ".$self_ph->{OutProtectStrategy}." is not supported for DIO-SPS-signal \n".
                   "                     the FscSps only support -SwitchOff-                                    \n".
                   "------------------------------------------------------------------------------------------- \n".
                   "please check:                                                                               \n".
                   Dumper($PARA_h{datPtr})
                 );
    }
    $self_ph->{InitStrategy}           = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_InitStrategy',           "DUMMY");
    #dio specific
    $self_ph->{InitState}              = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_InitState'                );
    $self_ph->{Direction}              = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_Direction'                );
    $self_ph->{Direction}              =~ m/Output/ || exitError('<rba_IoExtFscSps_Direction> hold    : '.$self_ph->{Direction}."\n".
                                                                 '<rba_IoExtFscSps_Direction> must be : Output'
                                                                );
    $self_ph->{DirectionChangeable}    = getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_DirectionChangeable'      );
    if( 1 == conf_process::GetBoolean($self_ph->{DirectionChangeable}))
    {
        exitError( "rba_IoExtFscSps_Dio::new [".$self_ph->{SigName}."]                                 \n".
                   "<rba_IoExtFscSps_DirectionChangeable> hold    : ".$self_ph->{DirectionChangeable}."\n".
                   "<rba_IoExtFscSps_DirectionChangeable> must be : 0 or false"
                 );
    }

    return($self_ph);
}

########################################################################################################################
#
# simple get methods
#
# \param   [0]  Self object
#
########################################################################################################################
sub getIdx                    { return( $_[0]->{Idx}                   ); }
sub setIdx                    {         $_[0]->{Idx} = $_[1];             }
sub getType                   { return( $_[0]->{Type}                  ); }
sub setType                   {         $_[0]->{Type}= $_[1];             }
sub getModule                 { return( $_[0]->{Module}                ); }
sub getFileRef                { return( $_[0]->{FileRef}               ); }
sub getSigName                { return( $_[0]->{SigName}               ); }
sub getCustSpecName           { return( $_[0]->{CustSpecName}          ); }
sub getConnector              { return( $_[0]->{Connector}             ); }
sub getSpsName                { return( $_[0]->{SpsName}               ); }
sub getDiagTestPulseDurActive { return( $_[0]->{DiagTestPulseDurActive}); }
sub getDiagTestPulseDurIdle   { return( $_[0]->{DiagTestPulseDurIdle}  ); }
sub getInitStrategy           { return( $_[0]->{InitStrategy}          ); }
sub getInitState              { return( $_[0]->{InitState}             ); }
sub getDirection              { return( $_[0]->{Direction}             ); }
sub getDirectionChangeable    { return( $_[0]->{DirectionChangeable}   ); }

########################################################################################################################
{
  1;
}
