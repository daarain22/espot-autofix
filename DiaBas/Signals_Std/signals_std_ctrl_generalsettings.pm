####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#   __   __   ___  ___
#  /_ / /  / /__  /   /__/
# /__/ /__/ __ / /__ /  /
#
# C O R E
#
####################################################################################################
#

package signals_std_ctrl_generalsettings;
use Data::Dumper;
use strict;

####################################################################################################
# SetSupportByteRemoval
# Sets whether Signals that are placed on a support byte of a PID are meant to be removed from
# OBD configuration
# $_[0] CTRL object
# $_[1] Setting, is either 0 or 1
# Returns nothing
####################################################################################################
sub SetSupportByteRemoval
{
  my  ($self, $value) = @_;
  if(signals_conf_basetypes::IsValid("VI", {content => $value}), {limlow => 0, limhigh => 1})
  {
    $self->{SETTINGS}{REMOVEPIDSUPPORT} = $value;
    return 1;
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# GetSupportByteRemoval
# Returns whether Signals that are placed on a support byte of a PID are meant to be removed from
# OBD configuration
# $_[0] CTRL object
# Returns:
#       0:  Keep PID configuration on Signal
#       1:  Remove PID configuration from Signal
####################################################################################################
sub GetSupportByteRemoval
{
  my  ($self) = @_;
  if(defined($self->{SETTINGS}{REMOVEPIDSUPPORT}))
  {
    return $self->{SETTINGS}{REMOVEPIDSUPPORT};
  }
  else
  {
    return 0;
  }
}


####################################################################################################
# SetCalibrationmode
# Stores whether the calibration arrays shall be generated READ-ONLY or READ-WRITE
# $_[0] CTRL object
# $_[1] Calibration mode. Allowed values:
#       0:  READ-ONLY
#       1:  READ-WRITE
# Returns if setting was succesfull
#   0 - Faulty value was passed
#   1 - Everything was fine, setting was stored
####################################################################################################
sub SetCalibrationmode
{
  my  ($self, $value) = @_;
  if(signals_conf_basetypes::IsValid("VI", {content => $value}), {limlow => 0, limhigh => 1})
  {
    $self->{SETTINGS}{CALIBRATIONMODE} = $value;
    return 1;
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# GetCalibrationmode
# Returns whether the calibration arrays shall be generated READ-ONLY or READ-WRITE
# $_[0] CTRL object
# Returns:
#       0:  READ-ONLY
#       1:  READ-WRITE
####################################################################################################
sub GetCalibrationmode
{
  my  ($self) = @_;
  if(defined($self->{SETTINGS}{CALIBRATIONMODE}))
  {
    return $self->{SETTINGS}{CALIBRATIONMODE};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# SetForceConvCalcMethodStd
# Stores whether the old or new method for calculating linear phys conversion shall be used
# $_[0] CTRL object
# $_[1] Setting, allowed values:
#
# Returns if setting was succesfull
#   0 - Faulty value was passed
#   1 - Everything was fine, setting was stored
####################################################################################################
sub SetForceConvCalcMethodStd
{
  my  ($self, $value) = @_;

  if(signals_conf_basetypes::IsValid("VB", {content => $value}))
  {
    $self->{SETTINGS}{USEOPTIMISEDCONV} = signals_conf_basetypes::MapBoolean($value);
    return 1;
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# GetForceConvCalcMethodStd
# Returns whether the old or new method for calculating linear phys conversion shall be used
# $_[0] CTRL object
# Returns:
#   0:  New calculation method is used
#   1:  Old calculation method is used
####################################################################################################
sub GetForceConvCalcMethodStd
{
  my  ($self, $value) = @_;
  if(defined($self->{SETTINGS}{USEOPTIMISEDCONV}))
  {
    return $self->{SETTINGS}{USEOPTIMISEDCONV};
  }
  else
  {
    return 0;
  }
}


####################################################################################################
# SetSupportPrio
# Stores whether the prio mechanism is supported by Signals or not
# $_[0] CTRL object
# $_[1] Setting, allowed values:
#       0 - No support of priorisation
#       1 - Priorisation is supported
# Returns if setting was succesfull
#   0 - Faulty value was passed
#   1 - Everything was fine, setting was stored
####################################################################################################
sub SetSupportPrio
{
  my  ($self, $value) = @_;
  if(signals_conf_basetypes::IsValid("VB", {content => $value}))
  {
    $self->{SETTINGS}{SUPPORTPRIO} = signals_conf_basetypes::MapBoolean($value);
    return 1;
  }
  else
  {
    return 0;
  }
}
####################################################################################################
# GetSupportPrio
# Returns whether the prio mechanism is supported by Signals or not
# $_[0] CTRL object
# Returns if setting was succesfull
#   0 - No support of prio mechanism
#   1 - Prio mechanism is supported
####################################################################################################
sub GetSupportPrio
{
  my  ($self) = @_;
  if(defined($self->{SETTINGS}{SUPPORTPRIO}))
  {
    return $self->{SETTINGS}{SUPPORTPRIO};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# OBDConfig_SetSupportRelativeAddressing
# Stores whether the OBD configuration part supports relative addressed Signals within a PID
# $_[0] CTRL object
# $_[1] Setting, allowed values:
#       0 - No support of relative addressing
#       1 - Support of relative addressing
# Returns whether settung the support info was successfull
#   0 - Faulty value was passed
#   1 - Everything was fine, setting was stored
####################################################################################################
sub OBDConfig_SetSupportRelativeAddressing
{
  my  ($self, $value) = @_;
  if(signals_conf_basetypes::IsValid("VB", {content => $value}))
  {
    $self->{SETTINGS}{OBD}{SUPPORTRELATIVEADDRESSING} = signals_conf_basetypes::MapBoolean($value);
    return 1;
  }
  else
  {
    return 0;
  }
}
####################################################################################################
# OBDConfig_GetSupportRelativeAddressing
# Returns whether the OBD configuration part supports relative addressed Signals within a PID
# $_[0] CTRL object
# Returns if setting was succesfull
#   0 - No support of relative addressing
#   1 - Relative addressing is supported
####################################################################################################
sub OBDConfig_GetSupportRelativeAddressing
{
  my  ($self) = @_;
  if(defined($self->{SETTINGS}{OBD}{SUPPORTRELATIVEADDRESSING}))
  {
    return $self->{SETTINGS}{OBD}{SUPPORTRELATIVEADDRESSING};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# SetForcePaVaStImport
# Stores whether Signal messages shall be imported via PaVaSt in general
# $_[0] CTRL object
# $_[1] Setting, allowed values:
#       0 - Import is based on Signal type
#       1 - Import is always done via PaVaSt
# Returns if setting was succesfull
#   0 - Faulty value was passed
#   1 - Everything was fine, setting was stored
####################################################################################################
sub SetForcePaVaStImport
{
  my  ($self, $value) = @_;

  if(signals_conf_basetypes::IsValid("VB", {content => $value}))
  {
    $self->{SETTINGS}{FORCEPAVASTIMPORT} = signals_conf_basetypes::MapBoolean($value);
    return 1;
  }
  else
  {
    return 0;
  }
}
####################################################################################################
# GetForcePaVaStImport
# Returns whether Signal messages shall be imported via PaVaSt in general
# $_[0] CTRL object
# Returns if setting was succesfull
#   0 - Import is based on Signal type
#   1 - Import is always done via PaVaSt
####################################################################################################
sub GetForcePaVaStImport
{
  my  ($self) = @_;
  if(defined($self->{SETTINGS}{FORCEPAVASTIMPORT}))
  {
    return $self->{SETTINGS}{FORCEPAVASTIMPORT};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# SetPush2MemLay
#   Stores the information whether the push to Memlay for measurement determination is supported or
#   not
# $_[0] Pointer to CTRL object
# $_[1] Setting, 0: Push is switched off, 1: Push is switched on
# Returns whether storing the setting was successfull
#   0 - Faulty value was passed
#   1 - Everything was fine, setting was stored
####################################################################################################
sub SetPush2MemLay
{
  my  ($self, $value) = @_;
  if(signals_conf_basetypes::IsValid("VB", {content => $value}))
  {
    $self->{SETTINGS}{PUSH2MEMLAY} = signals_conf_basetypes::MapBoolean($value);
    return 1;
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# GetPush2MemLay
# Returns whether the push to Memlay is switched on
# $_[0] CTRL object
# Returns if setting was succesfull
#   0 - Push to Memlay is switched off
#   1 - Push to Memlay is switched on
####################################################################################################
sub GetPush2MemLay
{
  my  ($self) = @_;
  if(defined($self->{SETTINGS}{PUSH2MEMLAY}))
  {
    return $self->{SETTINGS}{PUSH2MEMLAY};
  }
  else
  {
    return 0;
  }
}

{1;}
