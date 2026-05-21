#! /usr/bin/perl -w
#
########################################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2015. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
########################################################################################################################
#

package rba_IoSrvLib_Ext;
use strict;
use warnings;

########################################################################################################################
#
#  Definition of header and end string for generated files in case of disabled configuration
#
########################################################################################################################

my $rba_IoSrvLib_HeaderString_s =
"/*
 ***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2015. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
*/\n";

#***********************************************************************************************************************
# Helper methods
#***********************************************************************************************************************

#-----------------------------------------------------------------------------------------------------------------------
#
# SortArrayOfHashesByContentValue (wrapper)
#
# The function sorts an array of hashes by value of a given key.
#
# Parameters:
# $_[0]: inputHash_pa : Array of hashes containing the BCT raw data including 'content-subkey' [IN]
# $_[1]: inputKey_s : Key the array will be sorted by its values [IN]
#
# Returns:
# Sorted array [OUT]
#
#-----------------------------------------------------------------------------------------------------------------------
# start SortArrayOfHashesByContentValue
sub SortArrayOfHashesByContentValue
{
    my $inputHash_pa     = $_[0];
    my $inputKey_s       = $_[1];
    my $localErrFlg_s    = 0;
    my @array_a;


    # Validate hash reference
    if( ref $inputHash_pa eq ref[] )
    {
        # Validate the number of array elements
        if( @{$inputHash_pa} >= 1 )
        {
            # Create list of strings
            my @listOfStrings_a;
            foreach my $oneHash_ph (@{ $inputHash_pa })
            {
                if( exists $oneHash_ph->{$inputKey_s}->{'content'} )
                {
                    push( @listOfStrings_a, $oneHash_ph->{$inputKey_s}->{'content'} );
                }
                else
                {
                    conf_process::Exit( "# ERROR rba_IoSrvLib::SortArrayOfHashesByContentValue : input key: ".
                                        "$inputKey_s is not avaliable in all array elements." );
                }
            }
            # Sort strings
            my @sortedArray_a = SortArrayOfStrings( \@listOfStrings_a );

            # Sort array of hashes by key
            foreach my  $currArrayElm_s ( @sortedArray_a )
            {
                # Sorted list
                foreach my $currElm_ph (@{ $inputHash_pa} )
                {
                    # Input hash
                    if( $currElm_ph->{$inputKey_s}->{'content'} eq $currArrayElm_s )
                    {
                        push( @array_a, $currElm_ph );
                    }
                }
            }
        }
        else
        {
            conf_process::Exit( "# ERROR rba_IoSrvLib::SortArrayOfHashesByContentValue : input array does not have".
                                "any element!" );
        }
    }
    else
    {
        conf_process::Exit( "# ERROR rba_IoSrvLib::SortArrayOfHashesByContentValue : invalid array reference of hashes!" );
    }


    return @array_a;
}
# end SortArrayOfHashesByContentValue
#-----------------------------------------------------------------------------------------------------------------------
#
# SortArrayOfStrings (native sort)
#
# The function alphabetical sorts the given array of list (A->Z)
#
# Parameters:
# $_[0]: ioArray_pa : Array of strings [IN]
#
# Returns:
# Alphabetical sorted array [OUT]
#
#-----------------------------------------------------------------------------------------------------------------------
# start SortArrayOfStrings
sub SortArrayOfStrings
{
    my $ioArray_pa    = $_[0];
    my @sortedArray_a;


    # Validate input arguments
    if( ref $ioArray_pa eq ref[] )
    {
        if( @{$ioArray_pa} >= 1 )
        {
            # Sort array alphabetical
            @sortedArray_a = sort{ $a cmp $b } @{ $ioArray_pa };
        }
        else
        {
            conf_process::Exit( "# ERROR rba_IoSrvLib::SortArrayOfStrings : input array does not have any element!" );
        }
    }
    else
    {
        conf_process::Exit( "# ERROR rba_IoSrvLib::SortArrayOfStrings : ioArray_pa is not an array reference!" );
    }


    return @sortedArray_a;
}
# end SortArrayOfStrings
#-----------------------------------------------------------------------------------------------------------------------
#
# GetPostBuildVariantName
#
# The function extracts the variant name from the name of a postbuild data set.
#
# Parameters:
# $_[0]: cfgName_s : Post build dataset name [IN]
#
# Returns:
# Variant name of the postbuild data set[OUT]
#
# Example:
# $_[0]:   cfgName_s : "rba_IoSigDio_ConfigSet_4Cyl"
#
# Returns: "_4cyl"
#
#-----------------------------------------------------------------------------------------------------------------------

sub GetPostBuildVariantName
{
    my $cfgName_s     = $_[0];
    my $cfgNameExt_s  = "";


    if( $cfgName_s =~ /_ConfigSet$/ )
    {
        $cfgNameExt_s = "";
    }
    elsif( $cfgName_s =~ /_ConfigSet(_.+)$/ )
    {
        $cfgNameExt_s = $1;
    }
    else
    {
        conf_process::Exit( "# ERROR rba_IoSrvLib::GetPostBuildVariantName : invalid PostBuild configuration name!" );
    }


    return $cfgNameExt_s;
}

#-----------------------------------------------------------------------------------------------------------------------
#
# ValidateConnectorString
#
# The function extracts the hardware name, hardware number and hardware PIN from each other.
#
# Parameters:
# $_[0]: Connector string name [IN]
#
# Returns:
# Hash [OUT]
#
# Example:
# $_[0]:   cnctrString : "CJ950_01_02" OR "CJ950_A_07"
#
# Returns: "%result_h = {
#                         Name      =>  CJ950
#                         Instance  =>  01
#                         Unit      =>  02
#                       }
#
#-----------------------------------------------------------------------------------------------------------------------

sub ValidateConnectorString
{
    my $cnctrString   = $_[0];
    my %result_h      = ();


    # Validate connector string
    if( $cnctrString =~ /(^[A-Z][A-Z,a-z,0-9]*?)_(\d{2}|[A-Z])_(\d{2})$/ )
    {
        $result_h{'Name'}       = $1;
        $result_h{'Instance'}   = $2;
        $result_h{'Unit'}       = $3;
    }
    else
    {
        conf_process::Exit( "# ERROR rba_IoSrvLib::ValidateConnectorString : invalid connector string setting! \n".
                            "#                                                                                 \n".
                            "# $cnctrString is not a valid configuration string!                               \n".
                            "#                                                                                 \n".
                            "#                                                                                 \n".
                            "# Example configuration:                                                          \n".
                            "# -> For JDP controller:    CJ950_A_02                                            \n".
                            "# -> For IFX controller:    CJ950_01_02                                           \n".
                            "#                                                                                 \n");
    }


    return %result_h;
}

#-----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#-----------------------------------------------------------------------------------------------------------------------
{
    1;
}