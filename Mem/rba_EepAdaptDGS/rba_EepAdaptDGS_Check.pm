#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.  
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

package rba_EepAdaptDGS_Check_Proc;
use strict;
use conf_process;

#----------------------------------------------------------------------------------------------------------------------
# CheckBlkConfig: Function to check configuration of blocks and add default values if necessary
#
# Parameters:
# $_[0]: Reference to (already prepared) FeeBlockDescriptor information [IN|OUT]
#----------------------------------------------------------------------------------------------------------------------
sub CheckBlkConfig{
	my (undef, $nameAction_s, $msrEepBlockDescriptor_ph) = @_;
    
	foreach my $block (keys %{$msrEepBlockDescriptor_ph}){
	    my $blockname = $msrEepBlockDescriptor_ph->{$block}{'EEP_BLOCK_NAME'};			
		my $lenBlock = $msrEepBlockDescriptor_ph->{$block}{'EEP_BLOCK_SIZE'};
        # Check if the block has any content
		if ($lenBlock == 0) {
            conf_process::Exit("ERROR ($nameAction_s): For block $blockname no content is configured !");	        		        	
		}
	}	        
}

#----------------------------------------------------------------------------------------------------------------------
# Get_CheckYesNo: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Caller
# $_[1]: Hash to upper structue, e.g. NvMCommon [IN] 
# $_[2]: Name of the invoking action [IN]
# $_[3]: Name of configuration tag which should be checked [IN]
# $_[4]: pointer to a list with allowed values [IN]
# $_[5]: Multiplicity of this TAG
#----------------------------------------------------------------------------------------------------------------------
sub Get_CheckYesNo
{
	# Store supplied information
	my (undef, $ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $multiplicity) = @_;

	# Validate supplied parameter value and convert into numeric value
	my $ConfValue = 'no';
	
	# (1) check if configuration tag NvMCompiledConfigId exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content})){
		if ($multiplicity > 0){
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");	
		}else{
			# per definition of me, the defaultvalue (if tag is not configured) this default-tag was still copied

		}	
	}else{
		# (2) copy content of $config_tag_name in a local variable
		$ConfValue = $ecuc_ph->{$config_tag_name}->{content};		
	}

	# (3) check if the configured value is in the allowes range
	if ( ($ConfValue !~ m/yes/i) && ($ConfValue !~ m/no/i)){
		conf_process::Exit("ERROR ($nameAction_s): $ConfValue is not in allowed range $config_tag_name\[YES | NO\]!");		
	}  
		
	$$result_ptr{$config_tag_name} = uc $ConfValue;	
}

#----------------------------------------------------------------------------------------------------------------------
# Get_CheckEnumeratorList: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Hash to upper structue, e.g. FeeGeneral) [IN] 
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to the result hash [OUT]
# $_[4]: pointer to a list with allowed values [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_CheckEnumeratorList
{
	# Store supplied information
	my (undef,$ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $values_ptr, $multiplicity) = @_; 

	# Validate supplied parameter value and convert into numeric value
	my $result_s = 'not_configured';
	my $ConfValue;
	# (1) check if configuration tag e.g. NvMCompiledConfigId exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content})){
		if ($multiplicity > 0){
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");	
		}else{
			# per definition of me, the defaultvalue (if tag is not configured) is the first enumerator value
			$ConfValue = (@{$values_ptr})[1];
		}
	}else{
		# (2) copy content of $config_tag_name in a local variable
		$ConfValue = $ecuc_ph->{$config_tag_name}->{content};		
	}

	# (3) search if configured value is in the list with allowed values
	foreach (@{$values_ptr}){
		if ($ConfValue eq $_){
			$result_s = $_;	
		}	
	}	
	# (4) check if an allowed value was found
	if ($result_s eq 'not_configured'){
		$result_s = $$values_ptr[0];
#		conf_process::Exit("ERROR ($nameAction_s): $ConfValue is not a valid value for $config_tag_name!");
	}
		
	$$result_ptr{$config_tag_name} = $result_s;	
}

#----------------------------------------------------------------------------------------------------------------------
# EcucIntegerParamDef: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Hash to upper structue, e.g. NvMCommon) [IN] 
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
# $_[4]: min allowed value [IN]
# $_[5]: max allowed value [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_CheckInteger
{
	# Store supplied information
	my (undef,$ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $min, $max, $multiplicity) = @_; 

	# Validate supplied parameter value and convert into numeric value
	my $result_s = 'not_configured';

	# (1) check if configuration tag NvMCompiledConfigId exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content})){	
		if ($multiplicity > 0){
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");	
		}else{
			# per definition of me, the defaultvalue (if tag is not configured) is the min. value
			$result_s = $min; 
		}
	}else{
		# (2) copy content of $config_tag_name in a local variable
		$result_s = $ecuc_ph->{$config_tag_name}->{content};
	}

	# (3) check if the configured value is in the allowes range
	if ( ($result_s < $min) || ($result_s > $max) ){
		conf_process::Exit("ERROR ($nameAction_s): $result_s is not in allowed range $config_tag_name\[$min .. $max\]!");		
	}  
		
	$$result_ptr{$config_tag_name} = $result_s;	
}

#---------------------------------------------------------------------------------------------------
# Subfunction to check parameter lists of replace values and first init values
#---------------------------------------------------------------------------------------------------
sub Check_ValueList
{
    # Return value:
    # Modified value string

    # Parameters:
    my $valuestring   = $_[1];  # Parameter to check
    my $arraycolumns  = $_[2];  # Number of colums in array
    my $arrayrows     = $_[3];  # Number of rows in array
    my $blockname     = $_[4];  # Name of block
    my $parametername = $_[5];  # Name of parameter
    my $stringtype    = $_[6];  # Type of string

    my $text;                   # Textstring
    my $reststring;             # Working string
    my $openbraces;             # Number of opened braces
    my $closebraces;            # Number of closed braces
    my $bracepairs;             # Number of braces pairs
    my $commaseperator;         # Number of commas
    my @numbers;                # Array with all numbers
    my $number;                 # Single number of array @numbers
    my $i;                      # Loop variable


    # Delete all whitespaces, tabs, ...
    $valuestring =~ s/\s*//sg;

    # check for illegal characters ...
    if ($valuestring =~ m/.*?[a-zA-Z_äöüßÄÖÜ@*~#]/g)
    {
        conf_process::Exit(
            "# Error: An illegal ($valuestring)character was foung in $stringtype value list\n" .
            "# of element '$parametername' in block '$blockname'.\n");
    }

    ####################################
    # Check braces
    ####################################

    $text = $valuestring;
    # Delete all numbers and commas
    $text =~ tr/0-9,//d;
    # Delete some other signs
    $text =~ tr/.//d;
    $text =~ tr/+//d;
    $text =~ tr/-//d;
    # Number of opening braces
    $openbraces = $text =~ tr/\{//;
    # Number of closing braces
    $closebraces = $text =~ tr/\}//;
    # Number of comma separators
    $bracepairs = $text =~ s/(\{\})//g;

    if (($arrayrows == 1) &&
        ($openbraces || $closebraces))
    {
        conf_process::Exit(
            "# Error: Do not use braces in an one-dimensional array in\n" .
            "# $stringtype value list of element '$parametername' in block '$blockname'.\n");
    }

    # Number of '{' should be the same as number of '}' and number of '{}'
    if (($openbraces != $closebraces) ||
        ($openbraces != $bracepairs))
    {
        conf_process::Exit(
            "# Error: To few braces in $stringtype value list\n" .
            "# of element '$parametername' in block '$blockname'.\n");
    }

    if (($openbraces == 0) && ($arrayrows > 1))
    {
        conf_process::Exit(
            "# Error: Use braces to define $stringtype values of two-dimensional\n" .
            "# array in element '$parametername' in block '$blockname'.\n");
    }

    ##############################################################
    # Check comma separator between separate array elements
    ##############################################################

    # With the number of the commas the dimension of the array is determined
    $text = $valuestring;
    $commaseperator = $text =~ s/(\},)//g;
    $commaseperator += 1;

    if ($commaseperator > $arrayrows)
    {
        conf_process::Exit(
            "# Error: There are more array elements defined than are allowed by\n" .
            "# parameter ARRAY_ROW in in $stringtype value list in element \n" .
            "# '$parametername' in block '$blockname'.\n");
    }

    # Fill the rest of a not completely defined array field with default values
    if ($arrayrows > 1)
    {
        if (($arrayrows >= $commaseperator) && ($commaseperator > $bracepairs))
        {
            for ($i = ($commaseperator - 1); $i < $arrayrows; $i++)
            {
                $valuestring .= "\{";
                for ($number = 0; $number < $arraycolumns; $number++)
                {
                    $valuestring .= "0,";
                }
                # Remove last comma from string
                $valuestring =~ s/,$//;

                $valuestring .= "\},";
            }
            # Remove last comma from string
            $valuestring =~ s/,$//;
        }
    }

    #####################################
    # Check commas inside arrays
    #####################################

    $reststring = $valuestring;

    if ($arrayrows > 1)
    {
        # Check value string for two-dimensional arrays

        # To count number of commas between the single array elements
        $number = 0;
        $valuestring = "";

        do
        {
            # Search closing brace and copies text before the clip in $text and
            # text afterwards in $reststring
            if ($reststring =~ m/^(.*?)\}(.*)$/g)
            {
                $text = $1;
                $reststring = $2;

                # Leading opening brace exists ?
                if (!($text =~ m/^\{/))
                {
                    conf_process::Exit(
                        "# Error: '{' and/or '}' is missed in $stringtype value list\n" .
                        "# of element '$parametername' in block '$blockname'.\n");
                }

                # Count number of commas inside the array (between {..})
                # -> From it can be determined the number of the values contained in the array.
                $commaseperator = ($text =~ tr/,//) + 1;

                # Are more values given than defined by ARRAY_COLUMN ?
                if ($commaseperator > $arraycolumns)
                {
                    conf_process::Exit(
                        "# Error: More array values are defined in $stringtype value list\n" .
                        "# than are allowed by parameter ARRAY_COLUMN in element \n" .
                        "# '$parametername' in block '$blockname'.\n");
                }

                # If only one value is given, although array size is greater than one
                # a comma should be given after the value
                if ((($commaseperator == 1) && ($arraycolumns > 1)) ||
                    (!($text=~ tr/[0-9]//)))
                {
                    conf_process::Exit(
                        "# Error: To few values are defined in $stringtype value list\n" .
                        "# in  element '$parametername' in block '$blockname'.\n" .
                        "# (Perhaps a concluding comma is missed to fill the rest of\n" .
                        "#  the array with default values automatically.)\n");
                }

                # Looks for this: {,4.... or {,}
                if ($text =~ m/^(.*?)(\{,)/)
                {
                    conf_process::Exit(
                        "# Error: To few values are defined in $stringtype value list\n" .
                        "# in  element '$parametername' in block '$blockname'.\n" .
                        "# There is no value before a comma.\n");
                }

                if ($reststring)
                {
                    $number++;

                    # Comma exists ? (search for comma between  "},{" )
                    if (!($reststring =~ m/^,/))
                    {
                        conf_process::Exit(
                            "# Error: Array separator ',' is missed in $stringtype value list\n" .
                            "# of element '$parametername' in block '$blockname'.\n");
                    }

                    # Remove leading comma from string
                    $reststring =~ s/^,//;
                }
                else
                {
                    # Exists a comma after the last array (after the last "}") ?
                    if (($number + 1) < $arrayrows)
                    {
                        conf_process::Exit(
                            "# Error: Because not all values of the $stringtype value list\n" .
                            "# are defined in element '$parametername' in block '$blockname',\n" .
                            "# a concluding comma is missed to fill the rest of the\n" .
                            "# array with default values automatically.\n");
                    }
                }

                # Fill the rest of a not completely defined array with default values
                if ($text =~ m/,+$/)
                {
                    $valuestring .= $text;

                    for ($i = ($commaseperator - 1); $i < $arraycolumns; $i++)
                    {
                       $valuestring .= "0,";
                    }
                    # Remove last comma from string
                    $valuestring =~ s/,$//;

                    $valuestring .= "\},";
                }
                else
                {
                    $valuestring .= "$text\},";
                }

            }
            else
            {
                # If a string remains -> to few braces are given !
                if ($reststring)
                {
                    conf_process::Exit(
                        "# Error: To few braces in $stringtype value list\n" .
                        "# of element '$parametername' in block '$blockname'.\n");
                }

                # The complete sting is processed - > leave the loop
                last;
            }

        }
        while ($reststring);

        # Remove last comma from string
        $valuestring =~ s/,$//;
    }
    else
    {
        # Check value string for one-dimensional arrays

        # Count number of commas - > From it can be determined the number
        # of the values contained in the array.

        $commaseperator = ($valuestring =~ tr/,//) + 1;

        if ($commaseperator > $arraycolumns)
        {
            conf_process::Exit(
                "# Error: More array values are defined in $stringtype value list\n" .
                "# than are allowed by parameter ARRAY_COLUMN in element \n" .
                "# '$parametername' in block '$blockname'.\n");
        }

        $text = $valuestring;
        if (($commaseperator < $arraycolumns) && !($text =~ s/,$//))
        {
            conf_process::Exit(
                "# Error: Because not all values of the $stringtype value list\n" .
                "# are defined in element '$parametername' in block '$blockname',\n" .
                "# a concluding comma is missed to fill the rest of the\n" .
                "# array with default values automatically.\n");
        }

        # Fill the rest of a not completely defined array with default values
        $text = $valuestring;
        if (($commaseperator != $arraycolumns) || ($text =~ s/,$//))
        {
            for ($number = ($commaseperator - 1); $number < $arraycolumns; $number++)
            {
                $valuestring .= "0,";
            }
            # Remove last ","
            $valuestring =~ s/,$//;
        }
    }


    ###############################
    # Check given numbers
    ###############################

    $text = $valuestring;
    # Delete all braces
    $text =~ tr/\{\}//d;
    # Remove double commas
    $text =~ s/,,/,/g;
    # Split single numbers to a array
    @numbers = split /,/, $text;

    for $number (@numbers)
    {
        if (!($number =~ /^[-+]?\d+\.?\d*$/))
        {
            conf_process::Exit(
                "# Error: A given number is incorrect in $stringtype value list\n" .
                "# in element '$parametername' in block '$blockname'.\n");
        }

        my $tmpnumber;
        if (($number > 0x7FFFFFFF) && ($number <= 0xFFFFFFFF))
        {
            $tmpnumber = $number . "ul";
            $valuestring =~ s/$number/$tmpnumber/g;
        }
        $valuestring =~ s/ulul/ul/g;
    }

    return $valuestring;
}


#----------------------------------------------------------------------------------------------------------------------
# CalcUUIDBlkNr: Calculate the UUID for a block, this algorithm must be the same as in the NvM.
#
# Parameters:
# $_[1]: Name of the block [IN] 
# $_[2]: Block length [IN]
# $_[3]: Overview of already calculated CRCs [IN]
#----------------------------------------------------------------------------------------------------------------------
sub CalcUUIDBlkNr
{
    my $Blockname      = $_[1];
    my $BlockLen       = $_[2];
    my $CrcValOverview = $_[3];

    my $crc = (crc16Local($Blockname) ^ $BlockLen) & 0xFFFF;
    my $retVal = 1;
    my $blockId;
    
	if (exists ($$CrcValOverview{$crc}) && ($$CrcValOverview{$crc} ne $Blockname))
	{
    	# hash values was calculated for a different block!
        conf_process::Exit("# Same UUID calculated for these 2 blocks:\n-$Blockname\n-$$CrcValOverview{$crc}\n");
  	}
    else
    {
        # hash value was not calculated yet or it was still already calculated bit for this this block
        $$CrcValOverview{$crc} = $Blockname;
        $blockId = $crc;
    }        

    return ($blockId);
}

my @CRC16CCITTTAB =
(
  0x0000,0x1189,0x2312,0x329B,0x4624,0x57AD,0x6536,0x74BF,
  0x8C48,0x9DC1,0xAF5A,0xBED3,0xCA6C,0xDBE5,0xE97E,0xF8F7,
  0x1081,0x0108,0x3393,0x221A,0x56A5,0x472C,0x75B7,0x643E,
  0x9CC9,0x8D40,0xBFDB,0xAE52,0xDAED,0xCB64,0xF9FF,0xE876,
  0x2102,0x308B,0x0210,0x1399,0x6726,0x76AF,0x4434,0x55BD,
  0xAD4A,0xBCC3,0x8E58,0x9FD1,0xEB6E,0xFAE7,0xC87C,0xD9F5,
  0x3183,0x200A,0x1291,0x0318,0x77A7,0x662E,0x54B5,0x453C,
  0xBDCB,0xAC42,0x9ED9,0x8F50,0xFBEF,0xEA66,0xD8FD,0xC974,
  0x4204,0x538D,0x6116,0x709F,0x0420,0x15A9,0x2732,0x36BB,
  0xCE4C,0xDFC5,0xED5E,0xFCD7,0x8868,0x99E1,0xAB7A,0xBAF3,
  0x5285,0x430C,0x7197,0x601E,0x14A1,0x0528,0x37B3,0x263A,
  0xDECD,0xCF44,0xFDDF,0xEC56,0x98E9,0x8960,0xBBFB,0xAA72,
  0x6306,0x728F,0x4014,0x519D,0x2522,0x34AB,0x0630,0x17B9,
  0xEF4E,0xFEC7,0xCC5C,0xDDD5,0xA96A,0xB8E3,0x8A78,0x9BF1,
  0x7387,0x620E,0x5095,0x411C,0x35A3,0x242A,0x16B1,0x0738,
  0xFFCF,0xEE46,0xDCDD,0xCD54,0xB9EB,0xA862,0x9AF9,0x8B70,
  0x8408,0x9581,0xA71A,0xB693,0xC22C,0xD3A5,0xE13E,0xF0B7,
  0x0840,0x19C9,0x2B52,0x3ADB,0x4E64,0x5FED,0x6D76,0x7CFF,
  0x9489,0x8500,0xB79B,0xA612,0xD2AD,0xC324,0xF1BF,0xE036,
  0x18C1,0x0948,0x3BD3,0x2A5A,0x5EE5,0x4F6C,0x7DF7,0x6C7E,
  0xA50A,0xB483,0x8618,0x9791,0xE32E,0xF2A7,0xC03C,0xD1B5,
  0x2942,0x38CB,0x0A50,0x1BD9,0x6F66,0x7EEF,0x4C74,0x5DFD,
  0xB58B,0xA402,0x9699,0x8710,0xF3AF,0xE226,0xD0BD,0xC134,
  0x39C3,0x284A,0x1AD1,0x0B58,0x7FE7,0x6E6E,0x5CF5,0x4D7C,
  0xC60C,0xD785,0xE51E,0xF497,0x8028,0x91A1,0xA33A,0xB2B3,
  0x4A44,0x5BCD,0x6956,0x78DF,0x0C60,0x1DE9,0x2F72,0x3EFB,
  0xD68D,0xC704,0xF59F,0xE416,0x90A9,0x8120,0xB3BB,0xA232,
  0x5AC5,0x4B4C,0x79D7,0x685E,0x1CE1,0x0D68,0x3FF3,0x2E7A,
  0xE70E,0xF687,0xC41C,0xD595,0xA12A,0xB0A3,0x8238,0x93B1,
  0x6B46,0x7ACF,0x4854,0x59DD,0x2D62,0x3CEB,0x0E70,0x1FF9,
  0xF78F,0xE606,0xD49D,0xC514,0xB1AB,0xA022,0x92B9,0x8330,
  0x7BC7,0x6A4E,0x58D5,0x495C,0x3DE3,0x2C6A,0x1EF1,0x0F78
);

#---------------------------------------------------------------------------------------------------
# crc16
#
# Computes 16bit CRC of the passed string argument
#
#---------------------------------------------------------------------------------------------------
sub crc16
{
    my $data = $_[1];
    my $crc = 0xFFFF;
    my $i = length $data;

    while ($i--)
    {
        my $locrc = $crc & 0xFF;
        my $hicrc = $crc >> 8;
        my $databyte = ord (substr ($data, $i, 1));
        $crc = $CRC16CCITTTAB[$hicrc ^ $databyte] ^ $locrc;
    }

    return $crc;
}

#---------------------------------------------------------------------------------------------------
# crc16Local
#
# Computes 16bit CRC of the passed string argument
#
#---------------------------------------------------------------------------------------------------
sub crc16Local
{
    my $data = $_[0];
    my $crc = 0xFFFF;
    my $i = length $data;

    while ($i--)
    {
        my $locrc = $crc & 0xFF;
        my $hicrc = $crc >> 8;
        my $databyte = ord (substr ($data, $i, 1));
        $crc = $CRC16CCITTTAB[$hicrc ^ $databyte] ^ $locrc;
    }

    return $crc;
}

#---------------------------------------------------------------------------------------------------
# crc32
#
# Computes 32bit CRC of the passed string argument
#
#---------------------------------------------------------------------------------------------------
sub crc32
{
    my $Data        = $_[1];   # data stream
    my $startval    = $_[2];   # start value of checksum
    my $checksum;              # calculated checksum
    my $xor_result;            # result of feedback xor-tree
    my $i;


    # Set start value
    $checksum = $startval & 0xffffffff;

    # Fill data with 0
    while ((length($Data) % 8) != 0)
    {
        $Data .= "0";
    }

    # Calculate checksum
    while (length($Data) > 0)
    {
        # Calculate xor-result
        $xor_result = 0;

        for ($i = 0; $i <= 31; $i++)
        {
            $xor_result ^= ((($checksum & 0xedb88320) >> $i) & 0x00000001);
        }

        $xor_result = (($checksum << 1) | $xor_result ) & 0xffffffff;

        $checksum = (substr ($Data, 0, 8)) ^ $xor_result;

        # Reduce data stream
        $Data = substr $Data, 8, (length($Data) - 8);
    }

    return $checksum;
}

#---------------------------------------------------------------------------------------------------
#anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}


####################################################################################################
# END OF FILE ######################################################################################
####################################################################################################


