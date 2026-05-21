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

package rba_IoExtFscSps_DB;

use conf_process;
use strict;
use warnings;
use Data::Dumper;
use rba_IoExtFscSps_Template;
use rba_IoExtFscSps_CfgSet;
use rba_IoExtFscSps_Diag;
use rba_IoExtFscSps_Library qw(pushConf exitError getEcuContent getEcuValue getContainers);


########################################################################################################################
# CONTENT of the CLASS
#
# METHODS:
#
#     new                - constructor
#     dumpToFile         - dump to rba_IoExtFscSps_DB.txt
#     forwardDevInfo     - forward data to DIO,PWM and DiagPS (register the Sps at signal level)
#     forwardConfigData  - forward data to other modules
#     generateFiles      - generate c-files and report
#     ++many simple methods
#
########################################################################################################################

########################################################################################################################
#
# Constructor
#
# Initialise a DataBase object
#
# \param   [0]           Self object
#          [dirPtr]      path information
#          [datPtr]      ECUC values
#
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
    # check the input parameter
    unless(exists($PARA_h{datPtr})) { exitError("rba_IoExtFscSps_PB::new Parameter 'datPtr' must be given"); }
    unless(exists($PARA_h{dirPtr})) { exitError("rba_IoExtFscSps_PB::new Parameter 'dirPtr' must be given"); }

    $self_ph->{dirPtr} = $PARA_h{dirPtr};

    #-------------------------------------------------------------------------------------------
    # parse the mandatory rba_IoExtFscSps_General
    $self_ph->{genPtr}{DevErrorDetect} = "STD_OFF";
    $self_ph->{genPtr}{VersionInfoApi} = "STD_OFF";
    $self_ph->{genPtr}{DiagApi}        = "STD_OFF";
    $self_ph->{genPtr}{DioApi}         = "STD_OFF";
    $self_ph->{genPtr}{PwmApi}         = "STD_OFF";

    my @GenData_a = getContainers($PARA_h{datPtr}, 'rba_IoExtFscSps_General', 0);
    foreach my $GenData_ph ( @GenData_a )
    {
        $self_ph->{genPtr} = $self_ph->_setGeneral ( datPtr => $GenData_ph );
    }

    #-------------------------------------------------------------------------------------------
    # parse the diagnosis presets
    $self_ph->{DiaSets}   = []; # start with empty diag array

    # parse the diag data
    my @DiagSet_a = getContainers($PARA_h{datPtr}, 'rba_IoExtFscSps_Diag', 0);
    foreach my $DiagSet_ph ( @DiagSet_a )
    {
        my $diag_obj = rba_IoExtFscSps_Diag->new ( datPtr => $DiagSet_ph  );

        # update index in diagnosis object ( index over all diagnosis sets )
        $diag_obj->setIdx( $self_ph->getNumDiag );

        push ( @{$self_ph->{DiaSets}} , $diag_obj );
    }

    #-------------------------------------------------------------------------------------------
    # parse the rba_IoExtFscSps_ConfigSet
    $self_ph->{CfgSets} = []; #start with empty postbuild array

    my @ConfigSets_a = getContainers($PARA_h{datPtr}, 'rba_IoExtFscSps_ConfigSet', 0);
    foreach my $ConfigSet_ph ( @ConfigSets_a )
    {
        my $cfg_obj = rba_IoExtFscSps_CfgSet->new ( datPtr => $ConfigSet_ph ,
                                                    dirPtr => $self_ph->getDirPtr() ,
                                                    diaPtr => [$self_ph->getDiags()],
                                                    genPtr => $self_ph->getGenPtr()
                                                  );
        $cfg_obj->setIdx($self_ph->getNumCfg );
        push ( @{$self_ph->{CfgSets}} , $cfg_obj );
    }

    #-------------------------------------------------------------------------------------------
    # DIO-signal-names are common over all config sets therefore the same index is used for all config sets.
    # The signals is be located at the same position inside the config sets arrays.
    # Not used signals of a config must be marked as NULL entry

    $self_ph->setSuperDios;
    my $superdio_ph = $self_ph->getSuperDios;

    foreach my $cfg_obj ( $self_ph->getCfgs )
    {
        foreach my $dio_obj ( $cfg_obj->getDios )
        {
            $dio_obj->setIdx( $superdio_ph->{$dio_obj->getSigName} );
        }
    }

    #-------------------------------------------------------------------------------------------
    # PWM-signal-names are common over all config sets therefore the same index is used for all config sets.
    # The signals is be located at the same position inside the config sets arrays.
    # Not used signals of a config must be marked as NULL entry

    $self_ph->setSuperPwms;
    my $superpwm_ph = $self_ph->getSuperPwms;

    foreach my $cfg_obj ( $self_ph->getCfgs )
    {
        foreach my $dio_obj ( $cfg_obj->getPwms )
        {
            $dio_obj->setIdx( $superpwm_ph->{$dio_obj->getSigName} );
        }
    }

    #-------------------------------------------------------------------------------------------
    # get list of getvar / sense over all cfg sets
    my @Names_a;
    # collect all getvar signal names over all config sets
    foreach my $cfg_obj ( $self_ph->getCfgs )
    {
        foreach my $dev_obj ( $cfg_obj->getDevices )
        {
            foreach my $adc_obj ( $dev_obj->getAdcs )
            {
                if ("DUMMY" ne $adc_obj->getSense)
                {
                    foreach my $stg_obj ( $adc_obj->getStages )
                    {
                        push( @Names_a , $stg_obj->getSpsName );
                    }
                }
            }
        }
    }

    # remove double name out of the list (without loosing the sequence of the array )
    # unify the names
    my @GetvarNamesUnique = ();
    my %seen   = ();

    foreach my $elem ( @Names_a )
    {
        next if $seen{ $elem }++;
        push @GetvarNamesUnique, $elem;
    }

    # create a hash out of the array
    # give a index to each name
    my $i=0;
    foreach my $Name_s ( @GetvarNamesUnique )
    {
        $self_ph->{SuperGetVars}{$Name_s} = $i++;
    }

    # provide the index to the involved stages
    foreach my $cfg_obj ( $self_ph->getCfgs )
    {
        foreach my $dev_obj ( $cfg_obj->getDevices )
        {
            foreach my $adc_obj ( $dev_obj->getAdcs )
            {
                if ("DUMMY" ne $adc_obj->getSense)
                {
                    foreach my $stg_obj ( $adc_obj->getStages )
                    {
                        $stg_obj->setGetVarIdx($self_ph->{SuperGetVars}{$stg_obj->getSpsName});
                    }
                }
            }
        }
    }

    return($self_ph);
}


########################################################################################################################
#
# dumpToFile
#
# dump the data to rba_IoExtFscSps_DB.txt
#
# \param   [0]  Self object
#
########################################################################################################################
sub dumpToFile
{
    my $self_ph = $_[0];

    # Dump the internal data
    conf_process::GenerateFile($self_ph->getDirDump.'rba_IoExtFscSps_DB.txt' , Data::Dumper->Dump([$self_ph]) );
}

########################################################################################################################
#
# _setGeneral
#
# Parse the general configuration
#
# \param   [0]  Self object
#          [1]  Ecuc values
#
########################################################################################################################
sub _setGeneral
{
    my $self_ph = shift(@_);
    my %PARA_h  = @_;

    my $Gen_ph;
    #-------------------------------------------------------------------------------------------
    $Gen_ph->{DevErrorDetect} = "STD_OFF";
    if ( 1 == conf_process::GetBoolean( getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_DevErrorDetect' ) ) )
    {
        $Gen_ph->{DevErrorDetect} = "STD_ON";
    }

    #-------------------------------------------------------------------------------------------
    $Gen_ph->{VersionInfoApi} = "STD_OFF";
    if ( 1 == conf_process::GetBoolean( getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_VersionInfoApi' ) ) )
    {
        $Gen_ph->{VersionInfoApi} = "STD_ON";
    }

    #-------------------------------------------------------------------------------------------
    $Gen_ph->{DiagApi} = "STD_OFF";
    if ( 1 == conf_process::GetBoolean( getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_DiagApi', "true" ) ) )
    {
        $Gen_ph->{DiagApi} = "STD_ON";
    }

    #-------------------------------------------------------------------------------------------
    $Gen_ph->{DioApi} = "STD_OFF";
    if ( 1 == conf_process::GetBoolean( getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_DioApi', "true" ) ) )
    {
        $Gen_ph->{DioApi} = "STD_ON";
    }

    #-------------------------------------------------------------------------------------------
    $Gen_ph->{PwmApi} = "STD_OFF";
    if ( 1 == conf_process::GetBoolean( getEcuContent($PARA_h{datPtr}, 'rba_IoExtFscSps_PwmApi',  "true" ) ) )
    {
        $Gen_ph->{PwmApi} = "STD_ON";
    }

    return($Gen_ph);
}

########################################################################################################################
#
# forwardConfigData
#
# forward data for each configuration set
#
# \param   [0]  Self object
#
########################################################################################################################
sub forwardConfigData
{
    my $self_ph = $_[0];

    foreach my $cfg_obj( $self_ph->getCfgs )
    {
        $cfg_obj->forwardConfigData();
    }
}

########################################################################################################################
#
# forwardDevInfo
#
# forward data to DIO,PWM and DiagPS to register the SPS at signal level
# otherwise no signal data is forwarded to the SPS from signal level
#
# \param   [0]  Self object
#
########################################################################################################################
sub forwardDevInfo
{
    my $self_ph = $_[0];

    if ( $self_ph->getDioApi eq "STD_ON" )
    {
        pushConf("rba_IoExtFscSps",["rba_IoSigDio"],
            {
                rba_IoSigDio__KEY => { content => 'rba_IoSigDio'},
                rba_IoSigDio_Device =>
                {
                    rba_IoSigDio_Device__KEY    => { content => 'FSCSPS'                           },
                    rba_IoSigDio_DeviceCompName => { content => 'rba_IoExtFscSps'                  },
                    rba_IoSigDio_DeviceDescName => { content => 'rba_IoExtFscSps_DioInterface_cst' },
                    rba_IoSigDio_DeviceHeader   => { content => 'rba_IoExtFscSps.h'                }
                }
            },
            '/RB/RBA/rba_IoSigDio/EcucModuleDefs',
            $self_ph->getDirDump
        );
    }

    if ( $self_ph->getPwmApi eq "STD_ON" )
    {
        pushConf("rba_IoExtFscSps",["rba_IoSigPwm"],
            {
                rba_IoSigPwm__KEY => { content => 'rba_IoSigPwm'},
                rba_IoSigPwm_Device =>
                {
                  rba_IoSigPwm_Device__KEY    => { content => 'FSCSPS'                           },
                  rba_IoSigPwm_DeviceCompName => { content => 'rba_IoExtFscSps'                  },
                  rba_IoSigPwm_DeviceDescName => { content => 'rba_IoExtFscSps_PwmInterface_cst' },
                  rba_IoSigPwm_DeviceHeader   => { content => 'rba_IoExtFscSps.h'                }
                }
            },
            '/RB/RBA/rba_IoSigPwm/EcucModuleDefs',
            $self_ph->getDirDump
        );
    }

    if ( $self_ph->getDiagApi eq "STD_ON" )
    {
        pushConf("rba_IoExtFscSps",["rba_IoDiagPs"],
            {
                rba_IoDiagPs__KEY   => { content => 'rba_IoDiagPs'},
                rba_IoDiagPs_Device =>
                {
                    rba_IoDiagPs_Device__KEY       => { content => 'FSCSPS'                               },
                    rba_IoDiagPs_DeviceCompName    => { content => 'rba_IoExtFscSps'                      },
                    rba_IoDiagPs_DeviceDescNameDio => { content => 'rba_IoExtFscSps_DioDiagInterface_cst' },
                    rba_IoDiagPs_DeviceDescNamePwm => { content => 'rba_IoExtFscSps_PwmDiagInterface_cst' },
                    rba_IoDiagPs_DeviceHeader      => { content => 'rba_IoExtFscSps.h'                    }
                },
            },
            '/RB/RBA/rba_IoDiagPs/EcucModuleDefs',
            $self_ph->getDirDump
        );
    }


}

########################################################################################################################
#
# generateFiles
#
# generation of all source and report files
# Content of the files is accumulated over several objects before by new methods
#
# \param   [0]  Self object
#
########################################################################################################################
sub generateFiles
{
    my $self_ph = $_[0];

    my %fileName_h  = (  # source template name           # destination c name
                         'rba_IoExtFscSps_PBcfg.ct'    => 'rba_IoExtFscSps_PBcfg.c',
                         'rba_IoExtFscSps_PBcfg.ht'    => 'rba_IoExtFscSps_PBcfg.h',
                         'rba_IoExtFscSps_Cfg.ct'      => 'rba_IoExtFscSps_Cfg.c',
                         'rba_IoExtFscSps_Cfg.ht'      => 'rba_IoExtFscSps_Cfg.h',
                         'rba_IoExtFscSps_Report.rt'   => 'rba_IoExtFscSps_Report.txt',
                      );
    foreach my $file_s (keys %fileName_h)
    {
        my $tmpl_ph = rba_IoExtFscSps_Template->new( src_filename => $self_ph->getDirScript . $file_s,
                                                     Db           => $self_ph
                                                    );
        my $dir_s;

        if($fileName_h{$file_s} =~ m/.h/){$dir_s = $self_ph->getDirHeader;}
        if($fileName_h{$file_s} =~ m/.c/){$dir_s = $self_ph->getDirSource;}
        else                             {$dir_s = $self_ph->getDirDump;  }

        conf_process::GenerateFile( $dir_s.$fileName_h{$file_s}, $tmpl_ph->toTxt() );

    }
}

########################################################################################################################
#
# simple Methods
#
########################################################################################################################
sub setSuperDios
{
    my $self_ph = $_[0];

    my @Names_a;
    # collect all dio names over all config sets
    foreach my $cfg_obj ( $self_ph->getCfgs )
    {
        foreach my $dio_obj ( $cfg_obj->getDios )
        {
            push( @Names_a , $dio_obj->getSigName );
        }
    }

    # remove double name out of the list (without loosing the sequence of the array )
    my @dioNamesUnique = ();
    my %seen   = ();

    foreach my $elem ( @Names_a )
    {
        next if $seen{ $elem }++;
        push @dioNamesUnique, $elem;
    }

    # create a hash out of the array
    my $i=0;
    foreach my $Name_s ( @dioNamesUnique )
    {
        $self_ph->{SuperDios}{$Name_s} = $i++;
    }
}


sub setSuperPwms
{
    my $self_ph = $_[0];

    my @Names_a;
    # collect all pwm names over all config sets
    foreach my $cfg_obj ( $self_ph->getCfgs )
    {
        foreach my $pwm_obj ( $cfg_obj->getPwms )
        {
            push( @Names_a , $pwm_obj->getSigName );
        }
    }

    # remove double name out of the list (without loosing the sequence of the array )
    my @pwmNamesUnique = ();
    my %seen   = ();

    foreach my $elem ( @Names_a )
    {
        next if $seen{ $elem }++;
        push @pwmNamesUnique, $elem;
    }

    # create a hash out of the array
    my $i=0;
    foreach my $Name_s ( @pwmNamesUnique )
    {
        $self_ph->{SuperPwms}{$Name_s} = $i++;
    }
}

########################################################################################################################
#
# simple Methods
#
########################################################################################################################
sub dumpMe            { print       Dumper($_[0]);                         }

sub getNumCfg         { return(scalar (       @{$_[0]->{CfgSets}})      ); }
sub getCfgs           { return(               @{$_[0]->{CfgSets}}       ); }

sub getNumDiag        { return(scalar (       @{$_[0]->{DiaSets}})      ); }
sub getDiags          { return(               @{$_[0]->{DiaSets}}       ); }

sub getNumSuperDio    { return(scalar ( keys  %{$_[0]->{SuperDios}})    ); }
sub getSuperDios      {return(                  $_[0]->{SuperDios}      ); }

sub getNumSuperPwm    { return(scalar ( keys  %{$_[0]->{SuperPwms}})    ); } 
sub getSuperPwms      { return(                 $_[0]->{SuperPwms}      ); }

sub getNumSuperGetVar { return(scalar ( keys  %{$_[0]->{SuperGetVars}}) ); }
sub getSuperGetVars   { return(                 $_[0]->{SuperGetVars}   ); }

sub getMaxDioIdx    { my $maxIdx =  undef;
                      foreach my $obj_ph ( $_[0]->getCfgs )
                      {
                          if ( defined $obj_ph->getMaxDioIdx )
                          {
                              if ( defined $maxIdx )
                              {
                                  if ( $maxIdx < $obj_ph->getMaxDioIdx )
                                  {    $maxIdx = $obj_ph->getMaxDioIdx; }
                              }
                              else
                              {
                                  $maxIdx = $obj_ph->getMaxDioIdx;
                              }
                          }
                      }
                      return($maxIdx );
                    }
sub getMaxPwmIdx    { my $maxIdx =  undef;
                      foreach my $obj_ph ( $_[0]->getCfgs )
                      {
                          if ( defined $obj_ph->getMaxPwmIdx )
                          {
                              if ( defined $maxIdx )
                              {
                                  if ( $maxIdx < $obj_ph->getMaxPwmIdx )
                                  {    $maxIdx = $obj_ph->getMaxPwmIdx; }
                              }
                              else
                              {
                                  $maxIdx = $obj_ph->getMaxPwmIdx;
                              }
                          }
                      }
                      return($maxIdx );
                    }
sub getMaxDeviceIdx { my $maxIdx =  undef;
                      foreach my $obj_ph ( $_[0]->getCfgs )
                      {
                          if ( defined $obj_ph->getMaxDeviceIdx )
                          {
                              if ( defined $maxIdx )
                              {
                                  if ( $maxIdx < $obj_ph->getMaxDeviceIdx )
                                  {    $maxIdx = $obj_ph->getMaxDeviceIdx; }
                              }
                              else
                              {
                                  $maxIdx = $obj_ph->getMaxDeviceIdx;
                              }
                          }
                      }
                      return($maxIdx );
                    }
sub getMaxStageIdx  { my $maxIdx =  undef;
                      foreach my $obj_ph ( $_[0]->getCfgs )
                      {
                          if ( defined $obj_ph->getMaxStageIdx )
                          {
                              if ( defined $maxIdx )
                              {
                                  if ( $maxIdx < $obj_ph->getMaxStageIdx )
                                  {    $maxIdx = $obj_ph->getMaxStageIdx; }
                              }
                              else
                              {
                                  $maxIdx = $obj_ph->getMaxStageIdx;
                              }
                          }
                      }
                      return($maxIdx );
                    }

sub getMaxAdcIdx    { my $maxIdx =  undef;
                      foreach my $obj_ph ( $_[0]->getCfgs )
                      {
                          if ( defined $obj_ph->getMaxAdcIdx )
                          {
                              if ( defined $maxIdx )
                              {
                                  if ( $maxIdx < $obj_ph->getMaxAdcIdx )
                                  {    $maxIdx = $obj_ph->getMaxAdcIdx; }
                              }
                              else
                              {
                                  $maxIdx = $obj_ph->getMaxAdcIdx;
                              }
                          }
                      }
                      return($maxIdx );
                    }

sub getMaxGetVarIdx { my $maxIdx =  undef;
                      foreach my $obj_ph ( $_[0]->getCfgs )
                      {
                          if ( defined $obj_ph->getMaxGetVarIdx )
                          {
                              if ( defined $maxIdx )
                              {
                                  if ( $maxIdx < $obj_ph->getMaxGetVarIdx )
                                  {    $maxIdx = $obj_ph->getMaxGetVarIdx; }
                              }
                              else
                              {
                                  $maxIdx = $obj_ph->getMaxGetVarIdx;
                              }
                          }
                      }
                      return($maxIdx );
                    }

sub getMaxNumDevices{ my $num =  0;
                      foreach my $obj_ph ( $_[0]->getCfgs )
                      {
                          if ( defined $obj_ph->getNumDevices )
                          {
                              if ( defined $num )
                              {
                                  if ( $num < $obj_ph->getNumDevices )
                                  {    $num = $obj_ph->getNumDevices; }
                              }
                              else
                              {
                                  $num = $obj_ph->getNumDevices;
                              }
                          }
                      }
                      return($num );
                    }
sub getMaxNumDios   { my $num =  0;
                      foreach my $obj_ph ( $_[0]->getCfgs )
                      {
                          if ( defined $obj_ph->getNumDios )
                          {
                              if ( defined $num )
                              {
                                  if ( $num < $obj_ph->getNumDios )
                                  {    $num = $obj_ph->getNumDios; }
                              }
                              else
                              {
                                  $num = $obj_ph->getNumDios;
                              }
                          }
                      }
                      return($num );
                    }

sub getMaxNumPwms   { my $num =  0;
                      foreach my $obj_ph ( $_[0]->getCfgs )
                      {
                          if ( defined $obj_ph->getNumPwms )
                          {
                              if ( defined $num )
                              {
                                  if ( $num < $obj_ph->getNumPwms )
                                  {    $num = $obj_ph->getNumPwms; }
                              }
                              else
                              {
                                  $num = $obj_ph->getNumPwms;
                              }
                          }
                      }
                      return($num );
                    }
sub getMaxNumStages { my $num =  0;
                      foreach my $obj_ph ( $_[0]->getCfgs )
                      {
                          if ( defined $obj_ph->getNumStages )
                          {
                              if ( defined $num )
                              {
                                  if ( $num < $obj_ph->getNumStages )
                                  {    $num = $obj_ph->getNumStages; }
                              }
                              else
                              {
                                  $num = $obj_ph->getNumStages;
                              }
                          }
                      }
                      return($num );
                    }
sub getMaxNumAdcs   { my $num =  0;
                      foreach my $obj_ph ( $_[0]->getCfgs )
                      {
                          if ( defined $obj_ph->getNumAdcs )
                          {
                              if ( defined $num )
                              {
                                  if ( $num < $obj_ph->getNumAdcs )
                                  {    $num = $obj_ph->getNumAdcs; }
                              }
                              else
                              {
                                  $num = $obj_ph->getNumAdcs;
                              }
                          }
                      }
                      return($num );
                    }
sub getMaxNumGetVars{ my $num =  0;
                      foreach my $obj_ph ( $_[0]->getCfgs )
                      {
                          if ( defined $obj_ph->getNumGetVars )
                          {
                              if ( defined $num )
                              {
                                  if ( $num < $obj_ph->getNumGetVars )
                                  {    $num = $obj_ph->getNumGetVars; }
                              }
                              else
                              {
                                  $num = $obj_ph->getNumGetVars;
                              }
                          }
                      }
                      return($num );
                    }

sub getDirPtr          { return ( $_[0]->{dirPtr}                   ); }
sub getDirScript       { return ( $_[0]->{dirPtr}{script}           ); }
sub getDirSource       { return ( $_[0]->{dirPtr}{source}           ); }
sub getDirHeader       { return ( $_[0]->{dirPtr}{header}           ); }
sub getDirDump         { return ( $_[0]->{dirPtr}{dump}             ); }

sub getGenPtr          { return ( $_[0]->{genPtr}                   ); }
sub getDevErrorDetect  { return ( $_[0]->{genPtr}->{DevErrorDetect} ); }
sub getVersionInfoApi  { return ( $_[0]->{genPtr}->{VersionInfoApi} ); }
sub getDiagApi         { return ( $_[0]->{genPtr}->{DiagApi}        ); }
sub getDioApi          { return ( $_[0]->{genPtr}->{DioApi}         ); }
sub getPwmApi          { return ( $_[0]->{genPtr}->{PwmApi}         ); }

########################################################################################################################
{
  1;
}
