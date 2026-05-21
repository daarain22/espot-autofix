package signals_std_conf_freezesignal;
####################################################################################################
# Package "signals_std_conf_freezesignal" for handling of one Signal that is freeze configured.
#   It is needed for reading, analysing and storing the freeze configuration for one certain Signal
####################################################################################################
use strict;
use warnings;
#use Data::Dumper;

####################################################################################################
# List of supported values for the conversion type and the function pointers to the check functions
####################################################################################################
my  $suppConvTypes  =
{
  linearphys    =>  {
                      checkfunc =>  \&CheckConversionLinPhys,
                      copyfunc  =>  \&CopyLinPhys,
                      key       =>  "CONVERSION_LIN_PHYS",
                    },
  binaryint2ext =>  {
                      checkfunc =>  \&CheckConversionBinary,
                      copyfunc  =>  \&CopyBinary,
                      key       =>  "CONVERSION_BIN_INT2EXT",
                    },
  linearint2ext =>  {
                      checkfunc =>  \&CheckConversionLinear,
                      copyfunc  =>  \&CopyLinInt2Ext,
                      key       =>  "CONVERSION_LIN_INT2EXT",
                    }
};
####################################################################################################
# A similar list for all freeze parameters placed "above" the conversion
####################################################################################################
my  $CopyFreezeParametersFunctions  =
{
  SIGNALS_FREEZESIGNAL_SIGNUMEXT      =>  \&CopySigNumExt,
  SIGNALS_FREEZESIGNAL_CONVERSION_DIA =>  \&CopyConvDIA,
  SIGNALS_FREEZESIGNAL_CONVERSION_CAN =>  \&CopyConvCAN,
  SIGNALS_FREEZESIGNAL_SDS            =>  \&copy_freeze_sd
};

#List of all parameter short- and long names
#This is need for plaintext in reporting
my  $mapParamNames  =
{
  SIGNALS_SIGNUM_EXT        =>  "External Signal number",
  CAN_SIGNALS_OUTPUT_LENGTH =>  "Signal length for standardisation \"CAN\"",
  CAN_SIGNALS_LIMVAL_MIN    =>  "External range, lower limit for standardisation \"CAN\"",
  CAN_SIGNALS_LIMVAL_MAX    =>  "External range, upper limit for standardisation \"CAN\"",
  CAN_CONVERSION_LIN_INT2EXT=>  "Linear internal to external conversion (direct method) for standardisation \"CAN\"",
  CAN_CONVERSION_BIN_INT2EXT=>  "Binary internal to external conversion (direct method) for standardisation \"CAN\"",
  CAN_CONVERSION_LIN_PHYS   =>  "Linear physical conversion for standardisation \"CAN\"",
  DIA_SIGNALS_OUTPUT_LENGTH =>  "Signal length for standardisation \"DIA\"",
  DIA_SIGNALS_LIMVAL_MIN    =>  "External range, lower limit for standardisation \"DIA\"",
  DIA_SIGNALS_LIMVAL_MAX    =>  "External range, upper limit for standardisation \"DIA\"",
  DIA_CONVERSION_LIN_INT2EXT=>  "Linear internal to external conversion (direct method) for standardisation \"DIA\"",
  DIA_CONVERSION_BIN_INT2EXT=>  "Binary internal to external conversion (direct method) for standardisation \"DIA\"",
  DIA_CONVERSION_LIN_PHYS   =>  "Linear physical conversion for standardisation \"DIA\"",

};


####################################################################################################
# MapReportText2FreezeParam
# Maps the shortname of a freeze parameter to it's longname for reporting
#
# Maps the shortname of a freeze parameter to it's longname for reporting
####################################################################################################
sub MapReportText2FreezeParam
{
  my  ($self, $shortName) = @_;
  if(defined($mapParamNames->{$shortName}))
  {
    return $mapParamNames->{$shortName};
  }
  else
  {
    return "";
  }
}



####################################################################################################
# CopyFreezeParameters
# Copies all freeze configured parameters to the original implementation
# $_[0] Pointer to freeze Signal object
# $_[1] Pointer to implementation
# $_[2] Pointer to report list (must be of type array), all reports that have occured whilst
#       copying the freeze parameters will be listed here.
# Returns:
#   1:  Parameters copied, everything is fine
#   0:  Something went wrong
####################################################################################################
sub CopyFreezeParameters
{
  my  ($self, $ptImpl, $ptReport)  = @_;
  my  $ptList = [];

  #Check if a valid implementation has been passed
  if(!defined($ptImpl))
  {
    push @{$ptReport},  "Implementation is undefined, something was wrong in the configuration of " .
                        "<SIGNALS_IMPLEMENT> for Signal " . $self->GetName() . "\n";
    return 0;
  }
  else
  {
    #Fetch all available freeze paramters of the freeze Signal
    my  @lstParams = $self->GetListFreezeParams();
    my  $retVal = 1;
    #Loop and transfer all parameters
    foreach my $param (@lstParams)
    {
      #Check if the found freeze parameter is supported
      if(defined($CopyFreezeParametersFunctions->{$param}))
      {
        #It is, call the copy function that works especially for this parameter
        my $tmp = $CopyFreezeParametersFunctions->{$param}( $self->{$param},
                                                            $ptImpl,
                                                            $ptReport,
                                                            $ptList);
        if($tmp == 2)
		{
		 $self->{transfer_sd} = 1;
		}
        #Store a negative response
        if($tmp == 0)
        {
          $retVal = 0;
		  $self->{transfer} = -1;
        }
      }
      else
      {
        #Unsupported parameter, probably manually configured, faulty elements...
        push @{$ptReport}, "Undefined element: <" . $param . "> in freeze configuration.";
        $retVal = 0;
      }
    }

    #Store the general freeze configuration info
    $ptImpl->{freeze} =
    {
      isfreezeconfig      => 1,
      fileref             => $self->{FileRef},
      paramfreezeconfig   => $ptList,
    };
    #Store the info, that this freeze Signal has been transferred properly.
    $self->{transfer} = 1 if($retVal == 1);
    return $retVal;
  }
}

####################################################################################################
# Transfer functions for all supported freeze parameters
####################################################################################################
  ##################################################################################################
  # CopySigNumExt
  #   Copies the external Signal number from freeze configuration to the implementation
  # $_[0] Pointer to freeze content
  # $_[1] Pointer to implementation
  # $_[2] Pointer to report list
  # $_[3] Pointer to array containing all transfered parameters
  ##################################################################################################
  sub CopySigNumExt
  {
    my  ($freezeParam, $ptImpl, $ptReport, $ptList)  = @_;
    $ptImpl->{SIGNALS_SIGNUM_EXT}{content} = $freezeParam->{content};
    push @{$ptList}, "SIGNALS_SIGNUM_EXT";
    return 1;
  }

    ##################################################################################################
  # copy_freeze_sd
  #   Doesnot do any manipulation. Just returns a value 2 to indicate that special data is configured
  # $_[0] Pointer to freeze content
  # $_[1] Pointer to implementation
  # $_[2] Pointer to report list
  # $_[3] Pointer to array containing all transfered parameters
  # return 2
  ##################################################################################################

  sub copy_freeze_sd
  {
   return 2;
  }
  ##################################################################################################
  # CopyConvDIA
  #   Encapsulates CopyConv for standardisation type DIA
  # $_[0] Pointer to freeze content
  # $_[1] Pointer to implementation
  # $_[2] Pointer to report list
  # $_[3] Pointer to array containing all transfered parameters
  # Returns:
  #   1:  Parameters copied, everything is fine
  #   0:  Something went wrong
  ##################################################################################################
  sub CopyConvDIA
  {
    my  ($freezeParam, $ptImpl, $ptReport, $ptList)  = @_;
    return CopyConv("DIA", $freezeParam, $ptImpl, $ptReport, $ptList);
  }

  ##################################################################################################
  # CopyConvCAN
  #   Encapsulates CopyConv for standardisation type CAN
  # $_[0] Pointer to freeze content
  # $_[1] Pointer to implementation
  # $_[2] Pointer to report list
  # $_[3] Pointer to array containing all transfered parameters
  # Returns:
  #   1:  Parameters copied, everything is fine
  #   0:  Something went wrong
  ##################################################################################################
  sub CopyConvCAN
  {
    my  ($freezeParam, $ptImpl, $ptReport, $ptList)  = @_;
    return CopyConv("CAN", $freezeParam, $ptImpl, $ptReport, $ptList);
  }

  ##################################################################################################
  # CopyConv
  #   Copies the content of one standardisation from freeze configuration to the implementation
  # $_[0] Type of standardisation, either "DIA" or "CAN"
  # $_[1] Pointer to freeze content
  # $_[2] Pointer to implementation
  # $_[3] Pointer to report list
  # $_[3] Pointer to array containing all transfered parameters
  # Returns:
  #   1:  Parameters copied, everything is fine
  #   0:  Something went wrong
  ##################################################################################################
  sub CopyConv
  {
    my  ($type, $freezeParam, $ptImpl, $ptReport, $ptList)  = @_;
    my  $retVal = 1;

    #Search the conversion of the correct type in the implementation
    my  $conv = $ptImpl->SearchConv($type);

    if(!defined($conv))
    {
      #Conversion was not found, impossible to assign a freeze configuration
      push @{$ptReport}, "No conversion of type " . $type . " found, therefore the freeze " .
                        "configuration for that part couldn't be assigned.";
      return 0;
    }
    else
    {
      ##############################################################################################
      # Copy Signal length, external min and max if present in the freeze Signal
      ##############################################################################################
      my  $sigLength  = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_SIGLENGTH";
      my  $extMin     = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_LIMITS_MIN";
      my  $extMax     = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_LIMITS_MAX";
      if(defined($freezeParam->{$sigLength}))
      {
        $conv->{SIGNALS_OUTPUT_LENGTH}{content} = $freezeParam->{$sigLength}{content};
        push @{$ptList}, $type . "_SIGNALS_OUTPUT_LENGTH";
      }
      if(defined($freezeParam->{$extMin}))
      {
        $conv->{SIGNALS_EXTERNAL_REPRESENTATION}{SIGNALS_LIMVAL_MIN}{content} = $freezeParam->{$extMin}{content};
        push @{$ptList}, $type . "_SIGNALS_LIMVAL_MIN";
      }
      if(defined($freezeParam->{$extMax}))
      {
        $conv->{SIGNALS_EXTERNAL_REPRESENTATION}{SIGNALS_LIMVAL_MAX}{content} = $freezeParam->{$extMax}{content};
        push @{$ptList}, $type . "_SIGNALS_LIMVAL_MAX";
      }
      ##############################################################################################
      # Copy the conversion itself
      #   First, it needs to be checked, which conversion is present, then the according copy
      #   function will be called
      ##############################################################################################
      my  $found  = 0;
      my  $key    = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSIONTYPE";
      my  $convName = $freezeParam->{$key}{content};
      if(defined($suppConvTypes->{$convName}))
      {
        #Conversion found - search the conversion in the implementation and remove this
        my  $convType = $ptImpl->GetConvType($type);
        if(defined($convType))
        {
          #Delete the old conversion
          delete($conv->{$convType});
          #Now, copy the new conversion, make the conversion name universal and call the copy function
          $retVal =  &{$suppConvTypes->{$convName}{copyfunc}}($type, $freezeParam, $conv, $ptList);
        }
        else
        {
          push @{$ptReport},  "The implementation contains a faulty conversion, \"" . $convType .
                              "\" which isn't supported by Signals.";
          return 0;
        }
      }
      else
      {
        push @{$ptReport},  "Unsupported conversion type for standardisation " . $type . " in the ".
                            "freeze configuration. Conversion " . $convName . " is not supported.";
        return 0;
      }
    }
    return $retVal;
  }

  ##################################################################################################
  # CopyLinPhys
  #   Copies a linear physical conversion
  # $_[0] Standardisation type, either "DIA" or "CAN"
  # $_[1] Pointer to freeze element
  # $_[2] Pointer to conversion of implementation
  # $_[3] Pointer to array containing all transfered parameters
  ##################################################################################################
  sub CopyLinPhys
  {
    my  ($type, $convFreeze, $convImpl, $ptList)  = @_;
    my  $root   = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_LIN_PHYS";
    my  $coeff1 = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_LIN_PHYS_COEFF1";
    my  $coeff2 = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_LIN_PHYS_COEFF2";
    my  $coeff3 = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_LIN_PHYS_COEFF3";
    my  $coeff4 = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_LIN_PHYS_COEFF4";
    #Copy the values
    $convImpl->{SIGNALS_CONVERSION_LIN}{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_B}{content}    = $convFreeze->{$root}{$coeff1}{content};
    $convImpl->{SIGNALS_CONVERSION_LIN}{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_C}{content}    = $convFreeze->{$root}{$coeff2}{content};
    $convImpl->{SIGNALS_CONVERSION_LIN}{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_E}{content}  = $convFreeze->{$root}{$coeff3}{content};
    $convImpl->{SIGNALS_CONVERSION_LIN}{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_F}{content}  = $convFreeze->{$root}{$coeff4}{content};
    push @{$ptList}, $type . "_CONVERSION_LIN_PHYS";
    return 1;
  }

  ##################################################################################################
  # CopyBinary
  #   Copies a binary conversion
  # $_[0] Standardisation type, either "DIA" or "CAN"
  # $_[1] Pointer to freeze element
  # $_[2] Pointer to conversion of implementation
  # $_[3] Pointer to array containing all transfered parameters
  ##################################################################################################
  sub CopyBinary
  {
    my  ($type, $convFreeze, $convImpl, $ptList)  = @_;
    my  $rootImpl   = $convImpl->{SIGNALS_COMPUMETHOD_BIN};
    my  $rootFreeze = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_BIN_INT2EXT";
    $rootFreeze = $convFreeze->{$rootFreeze};
    my  $startpos   = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_BIN_INT2EXT_STARTPOS";
    my  $length     = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_BIN_INT2EXT_BITLENGTH";
    #Copy the values
    $rootImpl->{SIGNALS_BITFIELD_STARTPOS}{content} = $rootFreeze->{$startpos}{content};
    $rootImpl->{SIGNALS_BITFIELD_LENGTH}{content}   = $rootFreeze->{$length}{content};
    push @{$ptList}, $type . "_CONVERSION_BIN_INT2EXT";
    return 1;
  }
  ##################################################################################################
  # CopyLinInt2Ext
  #   Copies a linear internal to external conversion
  # $_[0] Standardisation type, either "DIA" or "CAN"
  # $_[1] Pointer to freeze element
  # $_[2] Pointer to conversion of implementation
  # $_[3] Pointer to array containing all transfered parameters
  ##################################################################################################
  sub CopyLinInt2Ext
  {
    my  ($type, $convFreeze, $convImpl, $ptList)  = @_;
    my  $root     = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_LIN_INT2EXT";
    my  $scale    = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_LIN_INT2EXT_SCALE";
    my  $norm     = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_LIN_INT2EXT_NORM";
    my  $ofs      = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_LIN_INT2EXT_OFFSET";
    #Copy the values
    $convImpl->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}{SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}{content} = $convFreeze->{$root}{$scale}{content};
    $convImpl->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}{SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM}{content}   = $convFreeze->{$root}{$norm}{content};
    $convImpl->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}{SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET}{content} = $convFreeze->{$root}{$ofs}{content};
    push @{$ptList}, $type . "_CONVERSION_LIN_INT2EXT";
    return 1;
  }
####################################################################################################
# End of transfer functions for all supported freeze parameters
####################################################################################################


####################################################################################################
# GetName
#   Returns the name of a freeze configuration Signal
# $_[0] Pointer to freeze Signal object
#   Returns the name of a freeze configuration Signal
####################################################################################################
sub GetName
{
  my  ($self) = @_;
  return $self->{SIGNALS_FREEZESIGNAL_NAME}{content},
}


####################################################################################################
# GetFileRef
# Returns the file reference of the freeze Signal
# $_[0] Pointer to freeze Signal object
# Returns the file reference of the freeze Signal as a string
####################################################################################################
sub GetFileRef
{
  my  ($self) = @_;
  if(defined($self->{FileRef}))
  {
    return $self->{FileRef};
  }
  else
  {
    return "Unknown configuration file";
  }
}

####################################################################################################
# GetListFreezeParams
# Returns a list of parameters that are changed by freeze configuration
# $_[0] Pointer to freeze Signal object
# Returns a list of parameters that are changed by freeze configuration as an array
####################################################################################################
sub GetListFreezeParams
{
  my  ($self) = @_;
  my  @retAr = ();
  foreach my $key (sort(keys(%{$self})))
  {
    #Ignore all keys that aren't transfered to the "real" Signal, those are:
    # - The name of the Signal
    # - The ctrl element, as this is for internal usage only
    # - The fileref, as this is not transfered directly to the real Signal, but copied to a
    #   separate element
    if($key !~ /(SIGNALS_FREEZESIGNAL_NAME)|(ctrl)|(FileRef)|Module/)
    {
      push @retAr, $key;
    }
  }
  return @retAr;
}

####################################################################################################
# Validate
#   Analyes all existing content of a freeze Signal (which can be checked at this stage without
#   the content of the "real" Signal) and reports if the freeze Signal is invalid
# $_[0] Pointer to freeze Signal object
# Returns:
#   1:  Signal is valid
#   0:  Signal is invalid
####################################################################################################
sub Validate
{
  my  ($self) = @_;
  $self->{ctrl}{isvalid} = 1 if(!defined($self->{ctrl}{isvalid}));
  #Check both conversion types
  foreach my $type (qw(DIA CAN))
  {
    my  $convRoot = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type;
    my  $convType  = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSIONTYPE";
    if(defined($self->{$convRoot}))
    {
      if(defined($self->{$convRoot}{$convType}{content}))
      {
        my  $convType = $self->{$convRoot}{$convType}{content};
        if(!defined($suppConvTypes->{$convType}))
        {
          $self->AddIR("Conversion type \"" . $convType . "\" for " . $type . " is not supported");
        }
        else
        {
          #Supported type, now check if the corresponding conversion if configured properly.
          &{$suppConvTypes->{$convType}{checkfunc}}($self, $type);
        }
      }
    }
  }
  #Check the external Signal number
  if( defined($self->{SIGNALS_FREEZESIGNAL_SIGNUMEXT}) and
      !signals_conf_basetypes::IsValid("VI", $self->{SIGNALS_FREEZESIGNAL_SIGNUMEXT},
                                      {limlow => 0, limhigh => 65535})
    )
  {
    $self->AddIR("External Signal number was defined, but the value is invalid");
  }
  return $self->{ctrl}{isvalid};
}

####################################################################################################
# CheckConversionLinPhys
#   Checks the content of the linear physical conversion
# $_[0] Pointer to freeze Signal object
# $_[1] Conversion type, either "DIA" or "CAN"
####################################################################################################
sub CheckConversionLinPhys
{
  my  ($self, $type) = @_;
  my  $root = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type;
  my  $conv = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_LIN_PHYS";
  if(!defined($self->{$root}{$conv}))
  {
    $self->{ctrl}{isvalid} = 0;
    $self->AddIR("Conversion type " . $type . ": Chosen conversion type is \"linearphys\" for " . $type .
                 ", but the corresponding conversion is missing.");
  }
  else
  {
    for (my $i = 1; $i <= 4; $i++)
    {
      my $coeff = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_LIN_PHYS_COEFF" . $i;
      if(!defined($self->{$root}{$conv}{$coeff}))
      {
        $self->AddIR("Conversion type " . $type . ": Coefficient " . $i . " is missing.");
      }
      else
      {
        if(!signals_conf_basetypes::IsValid("VF", $self->{$root}{$conv}{$coeff}))
        {
          $self->AddIR("Conversion type " . $type . ": Coefficient " . $i . " is faulty.\n  \"" .
                       $self->{$root}{$conv}{$coeff}{content} . "\" is not a legal value.");
        }
      }
    }
  }
}

####################################################################################################
# CheckConversionBinary
#   Checks the content of the binary internal to external conversion
# $_[0] Pointer to freeze Signal object
# $_[1] Conversion type, either "DIA" or "CAN"
####################################################################################################
sub CheckConversionBinary
{
  my  ($self, $type) = @_;
  my  $root = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type;
  my  $conv = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_BIN_INT2EXT";
  my  $sp   = $conv . "_STARTPOS";
  my  $bl   = $conv . "_BITLENGTH";
  my  $tmp  = 1;

  if(!defined($self->{$root}{$conv}))
  {
    $self->{ctrl}{isvalid} = 0;
    $self->AddIR("Conversion type " . $type . ": Chosen conversion type is \"binaryint2ext\" for " . $type .
                 ", but the corresponding conversion is missing.");
  }
  else
  {
    if(!signals_conf_basetypes::IsValid
       ("VI",
        $self->{$root}{$conv}{$sp},
        {limlow => 0, limhigh => 31}
       )
      )
    {
      $self->AddIR("Conversion type " . $type . ": Start position of bitfield is invalid.");
      $tmp = 0;
    }
    if(!signals_conf_basetypes::IsValid
       ("VI",
        $self->{$root}{$conv}{$bl},
        {limlow => 1, limhigh => 32}
       )
      )
    {
      $self->AddIR("Conversion type " . $type . ": length of bitfield is invalid.");
      $tmp = 0;
    }
    if($tmp and ($self->{$root}{$conv}{$sp}{content} + $self->{$root}{$conv}{$bl}{content} > 32))
    {
      $self->AddIR("Conversion type " . $type . ": bitfield exceeds range of 32Bits.");
    }
  }
}

####################################################################################################
# CheckConversionLinear
#   Checks the content of the linear internal to external conversion
# $_[0] Pointer to freeze Signal object
# $_[1] Conversion type, either "DIA" or "CAN"
####################################################################################################
sub CheckConversionLinear
{
  my  ($self, $type) = @_;
  my  $root   = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type;
  my  $conv   = "SIGNALS_FREEZESIGNAL_CONVERSION_" . $type . "_CONVERSION_LIN_INT2EXT";
  my  $mapParamName =
  {
    SCALE =>  "Scale factor",
    NORM  =>  "Quantisation value",
    OFFSET=>  "Offset",
  };
  if(!defined($self->{$root}{$conv}))
  {
    $self->{ctrl}{isvalid} = 0;
    $self->AddIR("Conversion type " . $type . ": Chosen conversion type is \"linearint2ext\" for " . $type .
                 ", but the corresponding conversion is missing.");
  }
  else
  {
    #Check the parameters
    foreach my $paramName (qw(SCALE NORM OFFSET))
    {
      my  $param = $conv . "_" . $paramName;
      if(!signals_conf_basetypes::IsValid
         ("VI",
          $self->{$root}{$conv}{$param},
         )
        )
      {
        $self->AddIR("Conversion type " . $type . ": " . $mapParamName->{$paramName} ." is invalid.");
      }

    }
  }
}



####################################################################################################
# GetInvalidityReason
#   Returns all reasons that lead to invalidity for one Signal as a string
# $_[0] Pointer to freeze Signal object
#   Returns all reasons that lead to invalidity for one Signal as a string
####################################################################################################
sub GetInvalidityReason
{
  my  ($self) = @_;
  return "  - " . join("\n  - ", @{$self->{ctrl}{invalidityreason}});
}

####################################################################################################
# AddIR
#   Adds one invalidity reason to the overall list
# $_[0] Pointer to freeze Signal object
# $_[1] Reason as a string
# Returns nothing
####################################################################################################
sub AddIR
{
  my  ($self, $reason)  = @_;
  #Init of invalidity list, if not yet done
  $self->{ctrl}{invalidityreason} = [] if(!defined($self->{ctrl}{invalidityreason}));
  #Add the new reason
  push @{$self->{ctrl}{invalidityreason}}, $reason;
  #As a reason was stored, the invalidity needs to be remembered, also
  $self->{ctrl}{isvalid} = 0;
}














{1;}
