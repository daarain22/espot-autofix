package signals_std_defaultconf;
use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# Handling of the default Signal. This needs to be added to EVERY project configuration, therefore
# it is not configured in a ConfData file but provided by this package.
####################################################################################################

####################################################################################################
# Constants
####################################################################################################
use constant  SIGNALS_DEFAULTNAME       =>  "Signals_Default";  #Name of default signal

#List of all needed lengths for fill signals. Names are generated automatically from the length,
#so they don't need to be stored
my  @lstFillSigLengths =  qw(1 2 3 4 5 6 7 8 16 32);

####################################################################################################
# GetDefaultName
#   Returns the SIGNAME of the default signal
####################################################################################################
sub GetDefaultName
{
  return  SIGNALS_DEFAULTNAME;
}


####################################################################################################
# GetLstFilLSigLength
# Returns an array that contains the length all available  fill signals in bits
#
# Returns an array that contains the length all available  fill signals in bits
####################################################################################################
sub GetLstFilLSigLength
{
  return @lstFillSigLengths;
}


####################################################################################################
# CreateFillSignals
# Creates all needed FillSignals and stores them
# $_[0] Pointer to ctrl hash
# Returns
#   0:  Something failed, no fill signals were created
#   1:  All fill signals were created
####################################################################################################
sub CreateFillSignals
{
  my  ($ptCtrl) = @_;

  if(ref($ptCtrl) ne "signals_ctrl")
  {
    return 0;
  }
  else
  {
    #Create a new linear int2ext conversion formula
    my  $ptConvHash = signals_conversion->New
                      (
                        TYPE      =>  signals_constants->SIGNALS_CONVTYPE_LIN,
                        NAME      =>  "SIGNALS_FILLSIG_ONE2ONE",
                        OFFSET    =>  0,
                        FACTOR    =>  4096,
                        NORM      =>  12,
                        DESC      =>  "Created from Signals process as conversion for all " .
                                      "fill signals",
                        FILE      =>  "Created from Signals process as conversion for all " .
                                      "fill signals",
                        APPL      =>  0,
                        SIGGEN    =>  1,
                        USED      =>  1,
                      );
    #Add the conversion to the CTRL hash
    my $cmName = $ptCtrl->AddConv($ptConvHash);

    foreach my $length (@lstFillSigLengths)
    {
      #Create Signal name from given rule and length
      my  $postFix;
      if($length % 8 != 0)
      {
        #Bit Signal
        $postFix = $length . "Bit";
      }
      else
      {
        #Byte Signal
        $postFix = ($length / 8) . "Byte";
      }
      #Build Signal and message name
      my  $sigName =  "Signals_FillSig_" . $postFix;
      my  $messName = "Signals_FillSigMess_u8";
      my  $unit = "bit";
      if($length > 1)
      {
        $unit .= "s";
      }
      #Create the new Signal
      my  $fillSig =  signals_element->New
                      (
                        SIGNAME           =>  $sigName,
                        DESC              =>  "Fill signal of length " . $length . " " . $unit,
                        LABEL             =>  $messName,
                        DATATYPE          =>  "uint8",
						COMPNAME          =>  "Signals_Std",
                        FILEREF           =>  {
                                                MESSAGE         =>  "Created by Signals process",
                                                IMPLEMENTATION  =>  "Created by Signals process",
                                              },
                        PHYSICAL          =>  {
                                                MINVAL            =>  0,
                                                MAXVAL            =>  0,
                                              },

                      );
      #Add bitlength, external minimum and maximum for each conversion type
      foreach my $cmType (qw(DIA CAN))
      {
        $fillSig->SetLength($cmType, $length);
        $fillSig->SetExtMin($cmType, 0);
        $fillSig->SetExtMax($cmType, 0);
      }

      #Add the conversion to the signal
      $fillSig->SetCMRef(signals_constants->SIGNALS_STANDARD_TYPE_DIA, $cmName);
      $fillSig->SetCMRef(signals_constants->SIGNALS_STANDARD_TYPE_CAN, $cmName);

      #Also the PaVaSt method
      $fillSig->SetDiapExpRatFunc([0,1,0,0,0,1]);

      #Store the Signal in the overall Signal list
      $ptCtrl->CS_AddSignal($fillSig);

      #Annouce the Signal as a fill signal
      $ptCtrl->CS_AddFillSignal($fillSig);
    }
    return 1;
  }
}

####################################################################################################
# CreateNonZeroFillSignals
# Creates all needed FillSignals and stores them
# $_[0] Pointer to ctrl hash
# Returns
#   0:  Something failed, no fill signals were created
#   1:  All fill signals were created
####################################################################################################
sub CreateNonZeroFillSignals
{
  my  ($ptCtrl) = @_;

  if(ref($ptCtrl) ne "signals_ctrl")
  {
    return 0;
  }
  else
  {
    #Create a new linear int2ext conversion formula
    my  $ptConvHash = signals_conversion->New
                      (
                        TYPE      =>  signals_constants->SIGNALS_CONVTYPE_LIN,
                        NAME      =>  "SIGNALS_NONZEROFILLSIG_ONE2ONE",
                        OFFSET    =>  0,
                        FACTOR    =>  4096,
                        NORM      =>  12,
                        DESC      =>  "Created from Signals process as conversion for all " .
                                      "fill signals",
                        FILE      =>  "Created from Signals process as conversion for all " .
                                      "fill signals",
                        APPL      =>  0,
                        SIGGEN    =>  1,
                        USED      =>  1,
                      );
    #Add the conversion to the CTRL hash
    my $cmName = $ptCtrl->AddConv($ptConvHash);

    foreach my $length (@lstFillSigLengths)
    {
      #Create Signal name from given rule and length
      my  $postFix;
      if($length % 8 != 0)
      {
        #Bit Signal
        $postFix = $length . "BIT";
      }
      else
      {
        #Byte Signal
        $postFix = ($length / 8) . "BYTE";
      }
      #Build Signal and message name
      my  $sigName =  "SIGNALS_FILLSIG_" . $postFix."NZ";
      my  $messName = "Signals_FillSigNonZero_u32";
      my  $unit = "bit";
      if($length > 1)
      {
        $unit .= "s";
      }
      #Create the new Signal
      my  $fillSig =  signals_element->New
                      (
                        SIGNAME           =>  $sigName,
                        DESC              =>  "Fill signal of length " . $length . " " . $unit,
                        LABEL             =>  $messName,
                        DATATYPE          =>  "uint32",
						COMPNAME          =>  "Signals_Std",
                        FILEREF           =>  {
                                                MESSAGE         =>  "Created by Signals process",
                                                IMPLEMENTATION  =>  "Created by Signals process",
                                              },
                        PHYSICAL          =>  {
                                                MINVAL            =>  0,
                                                MAXVAL            =>  0,
                                              },

                      );
      #Add bitlength, external minimum and maximum for each conversion type
      foreach my $cmType (qw(DIA CAN))
      {
        $fillSig->SetLength($cmType, $length);
        $fillSig->SetExtMin($cmType, 0);
        $fillSig->SetExtMax($cmType, 0);
      }

      #Add the conversion to the signal
      $fillSig->SetCMRef(signals_constants->SIGNALS_STANDARD_TYPE_DIA, $cmName);
      $fillSig->SetCMRef(signals_constants->SIGNALS_STANDARD_TYPE_CAN, $cmName);

      #Also the PaVaSt method
      $fillSig->SetDiapExpRatFunc([0,1,0,0,0,1]);

      #Store the Signal in the overall Signal list
      $ptCtrl->CS_AddSignal($fillSig);

      #Annouce the Signal as a fill signal
      $ptCtrl->CS_AddNonZeroFillSignal($fillSig);
    }
    return 1;
  }
}
