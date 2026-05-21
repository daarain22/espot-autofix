#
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

#package dsm_dtr;
#require Exporter;

#@ISA       = qw(Exporter);
#use strict;

use Data::Dumper;


###################################
#
#   This version supports for the scaling only the scaling factor resolution 2^13 = 8192
#
#########################################
my $FactorResolution = 2**13;


sub ProcessDTRDefinitions
{
    # parameter passing:
    my $PtHash       =  $_[0];    # Hash wich contains all definitions after analyse call
    my $ctBorder     =  $_[1];   # array with border numbers between groups


    my $name;
    my $ElemName;
    my $buffer;
    my $buffer2;
    my $Count;
    my $FactTmp;
    my $Fact;
    my $NormExp;




################################################################################
# Process compu method definitions definitions
################################################################################

    if (exists  $$PtHash{DSM}->{DSM_DTR_CONF_COMP})
    {

       foreach $name (@{$$PtHash{DSM}->{DSM_DTR_CONF_COMP}} )
       {
           # check first whether the information is complete and syntax is ok
           # copy all information into a hash which can be assigned via the element name
           # and destroy the orignal information then

           #############################
           # check the name of the Mode6 definition
           if (!(exists $name->{DSM_DTR_COMP_INT_REF}->{content}))
             {
               &errorLog("DSM_DTR_CONF_COMP definition without"
                        ." DSM_DTR_COMP_INT_REF name found",
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
             }
           # remove eventual blanks
           $name->{DSM_DTR_COMP_INT_REF}->{content} =~ s/ //sg;
           # copy into local var for easy access
           $ElemName = $name->{DSM_DTR_COMP_INT_REF}->{content};

           #check if already a compu method with same name is defined
           if (exists $$PtHash{Out}->{DTR_COMP}->{$ElemName})
           {
               #compu method with same name already exists
               &errorLog("DSM_DTR_CONF_COMP with DSM_DTR_COMP_INT_REF >$ElemName< is defined twice.\n"
                        ."         First definition:  in file $$PtHash{Out}->{DTR_COMP}->{$ElemName}->{FileRef} "
                        ."belonging to module $$PtHash{Out}->{DTR_COMP}->{$ElemName}->{Module}",
                        $name->{FileRef}, $name->{Module}, 'DSM_Gen_ElemDouble');
           }

           ##################################################################
           # check existance of destination scaling
           if (!(exists $name->{DSM_DTR_COMP_DIA_REF}->{content}))
           {
               &errorLog("DSM_DTR_CONF_COMP definition without"
                        ." DSM_DTR_COMP_DIA_REF name found",
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
           }
           # copy into local var for easy access
           $buffer = $name->{DSM_DTR_COMP_DIA_REF}->{content};
           # remove eventual blanks
           $buffer =~ s/ //sg;
           # check the naming convention not possible, because for
           # compu methods now naming convention is available, so simple check for reasonable length
           unless($buffer =~ m/\A\s*[0-9]{1,3}?\s*\z/s)
           {
               &errorLog("DSM_DTR_CONF_COMP definition contains "
                       . " incorect DSM_DTR_COMP_DIA_REF \n"
                        ."Only values between 0 and 999  are allowed.",
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
           }

           if($buffer > 255)
           {
               &errorLog("DSM_DTR_CONF_COMP definition $ElemName contains "
                       . " incorrect DSM_DTR_COMP_DIA_REF $buffer \n"
                        ."Only values between 0 and 255  are allowed.",
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
           }

           $$PtHash{Out}->{DTR_COMP}->{$ElemName}->{DESTINATION} = $buffer;

           #####################################################################
           # check existance of description text
           if (!(exists $name->{DESC}->{content}))
           {
               &processLog("DSM_DTR_CONF_COMP definition $ElemName without description"
                          ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');

               # provide default description
               $name->{DESC}->{content} = "Description missing";
           }
           # copy to destination
           $$PtHash{Out}->{DTR_COMP}->{$ElemName}->{DESC} = $name->{DESC}->{content};
           if (exists $name->{DESC_GERMAN}->{content})
           {
               $$PtHash{Out}->{DTR_COMP}->{$ElemName}->{DESC_GERMAN} = $name->{DESC_GERMAN}->{content};
           }



           ##################################################################
           # check existance of factor
           if (!(exists $name->{DSM_DTR_FACTOR}->{content}))
           {
               &errorLog("DSM_DTR_CONF_COMP definition without DSM_DTR_FACTOR found",
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
           }
           # copy into local var for easy access
           $buffer = $name->{DSM_DTR_FACTOR}->{content};
           # remove eventual blanks
           $buffer =~ s/ //sg;
           # check whether it is a value:
           # optional + or -
           # one ore more digits
           # optional decimal point
           # optional more digits
           unless($buffer =~ m/\A[+-]?[0-9]+?[.]?[0-9]*\z/s)
           {
               &errorLog("DSM_DTR_CONF_COMP definition contains "
                       . "incorect DSM_DTR_FACTOR value \"$buffer\", must \n"
                        ."be number or floating point number whithout exponent.",
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
           }

           # now the factor must be converted into ECU interpretation (integer with 12 bit
           # factor and the lower 4 bit exponent for normalization.
           # Factor is multiplied by 2 and exponent is incrmented by one each loop
           # until either
           #              - the resulting conversion has exactly the demanded factor
           #              - the exponent reaches a maximum limit of 15
           #              - the mantissa gets bigger than half of maximum value.
           # Do this only if factor is not 0, if 0 this means shift and must taken untouched.

           $Fact    = $buffer;

           if($buffer > 0)
           {
               $FactTmp = $buffer * 2;  # compensate the start value of exponent
               $NormExp = 1;            # start value of exponent = 2**1 = 2

               while(  ($FactTmp ne int($FactTmp))   # not exact factor reached
                     &&($FactTmp < (2**11))          # maxium mantissa not reached
                     &&($NormExp < 15))              # maxium exponent not reached
               {
                 $FactTmp = $FactTmp * 2;
                 $NormExp ++;
               }
               #Calculate new integer value for factor with the correct quantisation
               $Fact = (int($FactTmp)) * 16; # put mantissa into upper 12 bits
               $Fact += $NormExp;            # put exponent into lower 4 bits

               # test only: print "\n result: $Fact   mant: $FactTmp   exp:  $NormExp";

           }
           # store result into hash
           $$PtHash{Out}->{DTR_COMP}->{$ElemName}->{FACTOR} = $Fact;
           $$PtHash{Out}->{DTR_COMP}->{$ElemName}->{SET_FACTOR} = $buffer;



           ##################################################################
           # check existance of offset
           if (!(exists $name->{DSM_DTR_OFFSET}->{content}))
           {
               &errorLog("DSM_DTR_CONF_COMP definition without DSM_DTR_OFFSET found",
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
           }
           # copy into local var for easy access
           $buffer = $name->{DSM_DTR_OFFSET}->{content};
           # remove eventual blanks
           $buffer =~ s/ //sg;
           # check whether it is a value:
           # optional + or -
           # one ore more digits
           # optional decimal point
           # optional more digits
           unless($buffer =~ m/\A[+-]?[0-9]+?[.]?[0-9]*\z/s)
           {
               &errorLog("DSM_DTR_CONF_COMP definition contains "
                       . "incorect DSM_DTR_OFFSET value \"$buffer\", must \n"
                        ."be number or floating point number whithout exponent.",
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
           }
           # now the offset must be converted into integer and the range must be checked
           $buffer2 = int( $buffer);
           if (($buffer2 >= (2**15)) || ($buffer2 <= (-1*(2**15))))
           {
               &errorLog("DSM_DTR_CONF_COMP definition Offset $buffer exeeds"
                        ." possible integer range. Choose different targed"
                        ." computation \nor enhance DTR Functionality to handle this",
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
           }
           $$PtHash{Out}->{DTR_COMP}->{$ElemName}->{OFFSET} = $buffer2;

           #add file ref and module
           $$PtHash{Out}->{DTR_COMP}->{$ElemName}->{FileRef} = $name->{FileRef};
           $$PtHash{Out}->{DTR_COMP}->{$ElemName}->{Module} = $name->{Module};
       }
    }
    # remove the original hash
    $$PtHash{DSM}->{DSM_DTR_CONF_COMP} = ();

    # Numbering can only be done if the used compu methods are separated from the unused




################################################################################
# Process the DSM_DTR definitions
################################################################################

    if (exists  $$PtHash{DSM}->{DSM_DTR})
    {

       foreach $name (@{$$PtHash{DSM}->{DSM_DTR}} )
       {
           # check first whether the information is complete and syntax is ok
           # copy all information into a hash which can be assigned via the element name
           # and destroy the orignal information then

           #############################
           # check the name of the Mode6 definition
           if (!(exists $name->{ELEMENT_NAME}->{content}))
           {
               &errorLog("DSM_DTR definition without ELEMENT_NAME name found",
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
           }
           # remove eventual blanks
           $name->{ELEMENT_NAME}->{content} =~ s/ //sg;
           # copy into local var for easy access
           $ElemName = $name->{ELEMENT_NAME}->{content};
           # check the naming convention
           if (!($ElemName =~ m/^DTR_/))
           {
               &processLog("DSM_DTR definition contains element name  \""
                          . $ElemName ."\"  \n"
                          ."this name is incorrect. It does not start with DTR_."
                           ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_Name');
           }
           #check for double defined DTRs
           if (exists $$PtHash{Out}->{DTR}->{$ElemName})
           {
               &errorLog ("DSM_DTR $ElemName is defined twice.\n".
                          "First definition in File: $$PtHash{Out}->{DTR}->{$ElemName}->{FILE}, ".
                          "Module: $$PtHash{Out}->{DTR}->{$ElemName}->{MODULE}\n",
                          $name->{FileRef}, $name->{Module}, 'DSM_Gen_ElemDouble');
           }



           ##################################################################################
           # check existence of Description and add to parsed data
           if (!exists $name->{DESC})
           {
                #default value
                $name->{DESC}->{content} = '';
           }
           # add description
           $$PtHash{Out}->{DTR}->{$ElemName}->{DESC} = $name->{DESC}->{content};
           if (exists $name->{DESC_GERMAN}->{content})
           {
               # add description
               $$PtHash{Out}->{DTR}->{$ElemName}->{DESC_GERMAN} = $name->{DESC_GERMAN}->{content};
           }

           #################################################################
           # check existance of optional! array size definition, if not existing assign size 1
           if (exists  $name ->{DSM_ELEMENT_COUNT}->{content})
           {
               # Test whether contents is a valid number
               $buffer =  $name ->{DSM_ELEMENT_COUNT}->{content};
               $buffer =~ s/\s//sg;  #remove whitespace

               #Even though the function is passed with the error text,the error is genrated only in the case of invalid input
          	   &ValidateIntIp("In the DTR definition of ".$name->{ELEMENT_NAME}->{content}.",the configuration tag DSM_ELEMENT_COUNT \n"
	            	           ."which expects integer value is configured with a non integer value : ".$buffer.".\n"
	                	       ,\$buffer,$name->{'FileRef'},$name->{'Module'});

               unless($buffer =~ m/\A\s*[1-9][0-9]??\s*\z/s)
               {
                   &processLog("DTR definition " . $name->{ELEMENT_NAME}->{content}
                              ." contains incorrect DSM_ELEMENT_COUNT definition. \n"
                              ."Only values between 1 and 99 without leading 0 are allowed. \n"
                              ."If definition is present a number must be provided \n"
                              ."Found value: " . $buffer
                             . " default set to 1!"
                               ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
                   # if no valid element count is defined set default to 1
                   $buffer = 1;
               }
           }
           else
           {
              # no array size definition found - 1 assumed
               $buffer = 1;
           }
           $$PtHash{Out}->{DTR}->{$ElemName}->{SIZE}   = $buffer;



            ##################################################################################
            # check existence of assigned check information
            # if no existing check is found "DFC_Unused" is assigned
            if (exists  $name ->{DSM_DTR_CHECK}->{content})
            {
                # check whether the defined check is existing

                # fetch alias information into buffer
                $buffer =  $name ->{DSM_DTR_CHECK}->{content};
                $buffer =~ s/\s//sg;  #remove whitespace

                if($buffer ne "") # handle only if not empty
                {

                    my @DFCsOfDFPList = (); # temporary array for the list of DFCs mapped to DFP

                    # If at all a DFP name was mentioned (probably the DTR was configured in XDD format),
                    # then map it to corresponding DFC name.
                    &getAnyDfcOfDfp($buffer, $PtHash, \@DFCsOfDFPList);

                    # If the feature to "centrally suppress the DTR output when the associated fault is disabled" is activated
                    if($$PtHash{Out}->{SYSCONST}->{DSMBAS_CENSUPPDTR_SC} > 0)
                    {
                        # It is required that each DTR is mapped to maximum one fault check(DFC). But if a DTR
                        # is mapped to a DFP which in turn corresponds to more than one DFCs, then abort the SWB.
                        if(scalar(@DFCsOfDFPList) > 1)
                        {
                            &errorLog("DSM_DTR definition \"$ElemName\" refers to $buffer which contains : "
                                   . join (", ", @DFCsOfDFPList)
                                   . ". Each DTR must refer to utmost one DFC(also in code) when DSMBAS_CENSUPPDTR_SC > 0."
                                     ,$name->{FileRef}, $name->{Module}, 'DSM_DTR_DFCMulti');
                        }
                    }


                    # Extract the first entry from the array. This will be either one of the following
                    # - same name if no DFP by the given name exists in the project (Eg: If it's not a DFP name but a DFC name)
                    # - "none" if the DFP exists but it is not mapped to any DFC
                    # - A DFC name corresponding to MAX type if it exists, else of MIN type if it exists, else
                    #   of SIG type if it exists, otherwise of NPL type. This ordering is not important currently
                    #   since the information is not used
                    # Note: Only the first element of the array considered to retain legacy behaviour
                    $buffer = shift (@DFCsOfDFPList);

                    # If the feature to "centrally suppress the DTR output when the associated fault is disabled" is inactive
                    if($$PtHash{Out}->{SYSCONST}->{DSMBAS_CENSUPPDTR_SC} == 0)
                    {
                        # now check existance of check
                        if (lc $buffer eq lc "none")
                        {
                            #DTR element without DFC
                            $$PtHash{Out}->{DTR}->{$ElemName}->{Check} = "DFC_Unused";
                        }
                        # ONLY DFC names allowed (in case of DFC arrays, only the DFC base name expected)
                        elsif(exists  $$PtHash{Out}->{DFCbyName}->{$buffer})
                        {
                            # Add to a sub hash
                            $$PtHash{Out}->{DTR}->{$ElemName}->{Check} = $buffer;
                        }
                        else
                        {
                            &processLog("DSM_DTR definition \"" . $ElemName ."\"  \n"
                            ."contains in DSM_DTR_CHECK definition a not valid check name:" . $buffer
                            ,$name->{FileRef}, $name->{Module}, 'DSM_DTR_UnresDFC');
                            $$PtHash{Out}->{DTR}->{$ElemName}->{Check} = "DFC_Unused";
                        }
                    }
                    else  # If the feature to "centrally suppress the DTR output when the associated fault is disabled" is active
                          # This requires more severe sanity checks than in the legacy implementation
                    {
                        if(lc($buffer) ne "none")
                        {
                            my $dfc_s = '';
                            my $dfcIndex_s ='';

                            if ($buffer =~ m/^(\w+)(\[(\d{1,2})\])?$/)
                            {
                                $dfc_s = $1;
                                if (defined $3)
                                {
                                    $dfcIndex_s = $3;
                                }
                                #check if DFC exists
                                if (exists $$PtHash{Out}->{DFCbyName}->{$dfc_s})
                                {
                                    #check array consistency i.e. DFC and DTR both have to be an array or not
                                    if ($dfcIndex_s ne '')
                                    {
                                        #DFC is a concrete element of an array => DTR must be a single element
                                        if ($$PtHash{Out}->{DTR}->{$ElemName}->{SIZE} == 1)
                                        {
                                            #check if array index is too big
                                            if ($$PtHash{Out}->{DFCbyName}->{$dfc_s}->{ElemRef}->{DSM_ELEMENT_COUNT}->{content} > $dfcIndex_s)
                                            {
                                                #add the index to the DFC name
                                                $dfc_s .= '_' . $dfcIndex_s;

                                                #store the DFC
                                                $$PtHash{Out}->{DTR}->{$ElemName}->{Check} = $dfc_s;
                                            }
                                            else
                                            {
                                                &errorLog("Index $dfcIndex_s for DFC $dfc_s referenced in DSM_DTR_CHECK for $ElemName is out of range.\n".
                                                         "$dfc_s has only $$PtHash{Out}->{DFCbyName}->{$dfc_s}->{ElemRef}->{DSM_ELEMENT_COUNT}->{content} elements.",
                                                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_ArrayInd');
                                            }
                                        }
                                        else
                                        {
                                            &errorLog("$buffer referenced in DSM_DTR_CHECK for $ElemName is a single element of an array\n".
                                                     "but $ElemName is an array so the referenced DFC must also be an array\n".
                                                     "and not a single element of an array.",
                                                     $name->{FileRef}, $name->{Module}, 'DSM_DTR_ArrayConsistency');
                                        }
                                    }
                                    elsif ($$PtHash{Out}->{DTR}->{$ElemName}->{SIZE} == $$PtHash{Out}->{DFCbyName}->{$dfc_s}->{ElemRef}->{DSM_ELEMENT_COUNT}->{content})
                                    {
                                        #store the DFC (only base name in case of array)
                                        $$PtHash{Out}->{DTR}->{$ElemName}->{Check} = $dfc_s;
                                    }
                                    else
                                    {
                                        &errorLog("The $dfc_s is defined as DSM_DTR_CHECK for $ElemName.\n".
                                                 "Element count $$PtHash{Out}->{DTR}->{$ElemName}->{SIZE} of $ElemName is not equal to the\n".
                                                 "element count $$PtHash{Out}->{DFCbyName}->{$dfc_s}->{ElemRef}->{DSM_ELEMENT_COUNT}->{content} of $dfc_s. This is not supported.",
                                                 $name->{FileRef}, $name->{Module}, 'DSM_DTR_ArrayConsistency');
                                    }
                                }
                                else
                                {
                                    &errorLog("DFC $dfc_s referenced in DSM_DTR_CHECK for $ElemName does not exist.",
                                             $name->{FileRef}, $name->{Module}, 'DSM_DTR_UnresDFC');
                                }
                            }
                            else
                            {
                                &errorLog("DSM_DTR_CHECK $ElemName contains invalid input \"$buffer\"",
                                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
                            }
                        }
                        else
                        {
                            #store the DFC as DFC_Unused (since the DTR is not related to any fault symptom)
                            $$PtHash{Out}->{DTR}->{$ElemName}->{Check} = "DFC_Unused";
                        }
                    }
                }
                else
                {
                    &processLog("DSM_DTR definition \"" . $ElemName ."\"  \n"
                ."contains empty DSM_DTR_CHECK definition."
                ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
                $$PtHash{Out}->{DTR}->{$ElemName}->{Check} = "DFC_Unused";
            }
        }
        else
        {
            # no assigned check definition
            &processLog("DSM_DTR definition $ElemName without DSM_DTR_CHECK name found."
            ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
            $$PtHash{Out}->{DTR}->{$ElemName}->{Check} = "DFC_Unused";
        }


            #################################################################
            # DFC for upper and lower bound (input supposed to be from XDI, but also possible via MSR/confdata)
            my %dfcList_h = (); #use hash to filter double entries

            # DFC for upper bound
            if (exists $name->{DSM_DTR_DFC_MAX})
            {
                foreach my $dfcMax_ph (@{$name->{DSM_DTR_DFC_MAX}})
                {
                    my $dfcMax_s = '';
                    my $dfcIndex_s ='';
                    if ($dfcMax_ph->{content} =~ m/^(\w+)(\[(\d{1,2})\])?$/)
                    {
                        $dfcMax_s = $1;
                        if (defined $3)
                        {
                            $dfcIndex_s = $3;
                        }
                        #check if DFC exists
                        if (exists $$PtHash{Out}->{DFCbyName}->{$dfcMax_s})
                        {
                            #check array consistency of,
                            #i.e. DFC and DTR both have to be an array or not
                            if ($dfcIndex_s ne '')
                            {
                                #DFC is a concrete element of an array => DTR must be a single element
                                if ($$PtHash{Out}->{DTR}->{$ElemName}->{SIZE} == 1)
                                {
                                    #check if array index is too big
                                    if ($$PtHash{Out}->{DFCbyName}->{$dfcMax_s}->{ElemRef}->{DSM_ELEMENT_COUNT}->{content} > $dfcIndex_s)
                                    {
                                        #add the index to the DFC name
                                        $dfcMax_s .= '_' . $dfcIndex_s;
                                        #store the DFC
                                        push @{$$PtHash{Out}->{DTR}->{$ElemName}->{DSM_DTR_DFC_MAX}}, $dfcMax_s;
                                        $dfcList_h{$dfcMax_s} = '';
                                    }
                                    else
                                    {
                                       &errorLog("Index $dfcIndex_s for DFC $dfcMax_s referenced in DSM_DTR_DFC_MAX for $ElemName is out of range.\n".
                                                 "$dfcMax_s has only $$PtHash{Out}->{DFCbyName}->{$dfcMax_s}->{ElemRef}->{DSM_ELEMENT_COUNT}->{content} elements.",
                                                 $name->{FileRef}, $name->{Module}, 'DSM_Gen_ArrayInd');
                                    }
                                }
                                else
                                {
                                   &errorLog("$dfcMax_s referenced in DSM_DTR_DFC_MAX for $ElemName is a single element of an array\n".
                                             "but $ElemName is an array so the referenced DFC must also be an array\n".
                                             "and not a single element of an array.",
                                             $name->{FileRef}, $name->{Module}, 'DSM_DTR_ArrayConsistency');
                                }
                            }
                            elsif ($$PtHash{Out}->{DTR}->{$ElemName}->{SIZE} == $$PtHash{Out}->{DFCbyName}->{$dfcMax_s}->{ElemRef}->{DSM_ELEMENT_COUNT}->{content})
                            {
                                #store the DFC
                                push @{$$PtHash{Out}->{DTR}->{$ElemName}->{DSM_DTR_DFC_MAX}}, $dfcMax_s;
                                $dfcList_h{$dfcMax_s} = '';
                            }
                            else
                            {
                                   &errorLog("The $dfcMax_s is defined as DSM_DTR_DFC_MAX for $ElemName.\n".
                                             "Element count $$PtHash{Out}->{DTR}->{$ElemName}->{SIZE} of $ElemName is not equal to the\n".
                                             "element count $$PtHash{Out}->{DFCbyName}->{$dfcMax_s}->{ElemRef}->{DSM_ELEMENT_COUNT}->{content} of $dfcMax_s. This is not supported.",
                                             $name->{FileRef}, $name->{Module}, 'DSM_DTR_ArrayConsistency');
                            }
                        }
                        else
                        {
                           &errorLog("DFC $dfcMax_s referenced in DSM_DTR_DFC_MAX for $ElemName does not exist.",
                                     $name->{FileRef}, $name->{Module}, 'DSM_DTR_UnresDFC');
                        }
                    }
                    else
                    {
                       &errorLog("DSM_DTR_DFC_MAX $ElemName contains invalid input \"$dfcMax_ph->{content}\"",
                                 $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
                    }
                }
            }

            # DFC for lower bound
            if (exists $name->{DSM_DTR_DFC_MIN})
            {
                foreach my $dfcMin_ph (@{$name->{DSM_DTR_DFC_MIN}})
                {
                    my $dfcMin_s = '';
                    my $dfcIndex_s ='';
                    if ($dfcMin_ph->{content} =~ m/^(\w+)(\[(\d{1,2})\])?$/)
                    {
                        $dfcMin_s = $1;
                        if (defined $3)
                        {
                            $dfcIndex_s = $3;
                        }
                        #check if DFC exists
                        if (exists $$PtHash{Out}->{DFCbyName}->{$dfcMin_s})
                        {
                            #check array consistency of,
                            #i.e. DFC and DTR both have to be an array or not
                            if ($dfcIndex_s ne '')
                            {
                                #DFC is a concrete element of an array => DTR must be a single element
                                if ($$PtHash{Out}->{DTR}->{$ElemName}->{SIZE} == 1)
                                {
                                    #check if array index is too big
                                    if ($$PtHash{Out}->{DFCbyName}->{$dfcMin_s}->{ElemRef}->{DSM_ELEMENT_COUNT}->{content} > $dfcIndex_s)
                                    {
                                        #add the index to the DFC name
                                        $dfcMin_s .= '_' . $dfcIndex_s;
                                        #store the DFC
                                        push @{$$PtHash{Out}->{DTR}->{$ElemName}->{DSM_DTR_DFC_MIN}}, $dfcMin_s;
                                        $dfcList_h{$dfcMin_s} = '';
                                    }
                                    else
                                    {
                                       &errorLog("Index $dfcIndex_s for DFC $dfcMin_s referenced in DSM_DTR_DFC_MIN for $ElemName is out of range.\n".
                                                 "$dfcMin_s has only $$PtHash{Out}->{DFCbyName}->{$dfcMin_s}->{ElemRef}->{DSM_ELEMENT_COUNT}->{content} elements.",
                                                 $name->{FileRef}, $name->{Module}, 'DSM_Gen_ArrayInd');
                                    }
                                }
                                else
                                {
                                   &errorLog("$dfcMin_s referenced in DSM_DTR_DFC_MIN for $ElemName is a single element of an array\n".
                                             "but $ElemName is an array so the referenced DFC must also be an array\n".
                                             "and not a single element of an array.",
                                             $name->{FileRef}, $name->{Module}, 'DSM_DTR_ArrayConsistency');
                                }
                            }
                            elsif ($$PtHash{Out}->{DTR}->{$ElemName}->{SIZE} == $$PtHash{Out}->{DFCbyName}->{$dfcMin_s}->{ElemRef}->{DSM_ELEMENT_COUNT}->{content})
                            {
                                #store the DFC
                                push @{$$PtHash{Out}->{DTR}->{$ElemName}->{DSM_DTR_DFC_MIN}}, $dfcMin_s;
                                $dfcList_h{$dfcMin_s} = '';
                            }
                            else
                            {
                                   &errorLog("The $dfcMin_s is defined as DSM_DTR_DFC_MIN for $ElemName.\n".
                                             "Element count $$PtHash{Out}->{DTR}->{$ElemName}->{SIZE} of $ElemName is not equal to the\n".
                                             "element count $$PtHash{Out}->{DFCbyName}->{$dfcMin_s}->{ElemRef}->{DSM_ELEMENT_COUNT}->{content} of $dfcMin_s. This is not allowed.",
                                             $name->{FileRef}, $name->{Module}, 'DSM_DTR_ArrayConsistency');
                            }
                        }
                        else
                        {
                           &errorLog("DFC $dfcMin_s referenced in DSM_DTR_DFC_MIN for $ElemName does not exist.",
                                     $name->{FileRef}, $name->{Module}, 'DSM_DTR_UnresDFC');
                        }
                    }
                    else
                    {
                       &errorLog("DSM_DTR_DFC_MIN $ElemName contains invalid input \"$dfcMin_ph->{content}\"",
                                 $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
                    }
                }
            }

            # merge the DFCs configured via DSM_DTR_CHECk to list in %dfcList_h
            if($$PtHash{Out}->{DTR}->{$ElemName}->{Check} ne "DFC_Unused")
            {
           		$dfcList_h{$$PtHash{Out}->{DTR}->{$ElemName}->{Check}} = '';
            }
            else
            {
            	# if %dfcList_h is empty
            	if(!keys %dfcList_h)
            	{
            		# Atleast DFC_Unused is necessary
            		$dfcList_h{'DFC_Unused'} = '';
            	}
            }

            # If the feature to "centrally suppress the DTR output when the associated fault is disabled" is active
            if($$PtHash{Out}->{SYSCONST}->{DSMBAS_CENSUPPDTR_SC} > 0)
            {
                # If more than one DFC is referred in the DTR configuration (by splitting the comma separated list)
                # No need to check for valid DFC name since it's already ensured above
                if(scalar (keys %dfcList_h) > 1)
                {
                    my $tempList = join(', ', keys %dfcList_h);
                    &errorLog("DSM_DTR definition \"$ElemName\" refers to the DFCs : $tempList. "
                              . "Each DTR must refer to utmost one DFC(also in code) when DSMBAS_CENSUPPDTR_SC > 0."
                               ,$name->{FileRef}, $name->{Module}, 'DSM_DTR_DFCMulti');
                }
            }

            # copy DFCs into a comma separated list
            my $dfcList_s = '';
            foreach my $dfc_s (sort keys %dfcList_h)
            {
                $dfcList_s .= ',' . $dfc_s;
            }
            $dfcList_s =~ s/^,//s; # remove first comma

            $$PtHash{Out}->{DTR}->{$ElemName}->{Check} = $dfcList_s;


           #################################################################
           # check existance of the obsolete GS legacy s6xyz array name (to throw error if still used)
           if (exists  $name ->{DSM_DTRM6GS_ARRAY})
           {
               &errorLog("DSM_DTR definition $ElemName requires support for the GS legacy  "
                       . 'S6 array interface for Mode$06. But this feature is not available in MDG1C.',
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_FeatureNotSupported');
           };


           #################################################################
           # check existence of compu method
           if (exists  $name ->{DSM_DTR_COMP_INT_REF}->{content})
           {
               # Insert here test whether compu method is defined. For this purpose the
               # hash with compu methods must be created before this code.
               $buffer =  $name ->{DSM_DTR_COMP_INT_REF}->{content};
               $buffer =~ s/\s//sg;  #remove whitespace

               if(!exists $$PtHash{Out}->{DTR_COMP}->{$buffer})
               {
                   &errorLog("DSM_DTR definition $ElemName contains "
                           . "DSM_DTR_COMP_INT_REF (DAMOS compu method) \"$buffer\" "
                           . " which is not available",
                             $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
               }

               # Add information to new hash
               $$PtHash{Out}->{DTR}->{$ElemName}->{COMPU_METH}   = $buffer;
               # mark the compu method as used
               $$PtHash{Out}->{DTR_COMP}->{$buffer}->{USED} = 1;



           }
           else
           {
              # no assigned compu method found
               &errorLog("DSM_DTR definition $ElemName without "
                       . "DSM_DTR_COMP_INT_REF (DAMOS compu method) found",
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
           }

           #################################################################
           # check for OBDMID
           if (exists $name->{DSM_DTR_OBDMID}->{content})
           {
                my $obdmid = &trim($name->{DSM_DTR_OBDMID}->{content});

                #check for valid content
                if (0) #pt temp disable due to BCT issue !($obdmid =~ m/^[0-9A-F]{2}$/))
                {
                   &errorLog("DSM_DTR definition $ElemName contains invalid "
                           . "DSM_DTR_OBDMID. Only Hex-Numbers with 2 digits are allowed.",
                             $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
                }

                # Add information to new hash
                $$PtHash{Out}->{DTR}->{$ElemName}->{OBDMID} = $obdmid;
           }

           #######################################
           # copy the file and module information
           $$PtHash{Out}->{DTR}->{$ElemName}->{FILE}   = $name->{FileRef};
           $$PtHash{Out}->{DTR}->{$ElemName}->{MODULE} = $name->{Module};

       }
       # remove the original information
       $$PtHash{DSM}->{DSM_DTR} = ();


       # assign numbers in alphabetical order to the new hash
       # create array with all elements (including array elements) as basis for verbal conversion

       $Count = 0;
       @$PtHash{Out}->{DTR_ARR} = (); #Init Array as empty


       foreach $name (sort keys %{$$PtHash{Out}->{DTR}} )
       {
           my $ElmSize;
           my %ElmNum;
           my $idx;
           my $Offset;


           $$PtHash{Out}->{DTR}->{$name}->{Number} = $Count;
           # number of next element is number of actual + size of actual.
           $ElmSize = $$PtHash{Out}->{DTR}->{$name}->{SIZE};
           #handle array with all elements
           if($ElmSize == 1)
           {
               $$PtHash{Out}->{DTR_ARR}->[$Count]->{NAME_RAW}   = $name;
               $$PtHash{Out}->{DTR_ARR}->[$Count]->{NAME}   = $name;
               $$PtHash{Out}->{DTR_ARR}->[$Count]->{NUMBER} = $Count;

               # If the feature "centrally suppress the DTR output when the associated fault is disabled" is active
               if($$PtHash{Out}->{SYSCONST}->{DSMBAS_CENSUPPDTR_SC} > 0)
               {
                   # The checks above already ensure that only one valid DFC name is available, so no further validation required here
                   $$PtHash{Out}->{DTR_ARR}->[$Count]->{DTR_DFC} = $$PtHash{Out}->{DTR}->{$name}->{Check};
               }


               # Push to the list of DTRs for use by shiftview feature
               my $tmpMod = &trim($$PtHash{Out}->{DTR}->{$name}->{MODULE});
               $$PtHash{Out}->{ProCol}->{DTRList}->{$tmpMod}->{$name} = $$PtHash{Out}->{DTR}->{$name}->{FILE};
           }
           else
           {
               $Offset = 0;
               for($idx = $Count; $idx < ($Count + $ElmSize); $idx++)
               {
                   $$PtHash{Out}->{DTR_ARR}->[$idx]->{NAME_RAW}   = $name;
                   $$PtHash{Out}->{DTR_ARR}->[$idx]->{NAME}   = $name . "_" . $Offset;
                   $$PtHash{Out}->{DTR_ARR}->[$idx]->{NUMBER} = $idx;

                   # If the feature to centrally suppress the DTR output when the associated fault is disabled is active
                   if($$PtHash{Out}->{SYSCONST}->{DSMBAS_CENSUPPDTR_SC} > 0)
                   {
                   	   my $dtrdfc = $$PtHash{Out}->{DTR}->{$name}->{Check};

                   	   if($dtrdfc ne 'DFC_Unused')
                   	   {
                   	   	   $dtrdfc .= "_" . $Offset;

	                   	   if(exists $$PtHash{Out}->{Elements}->{$dtrdfc})
	                       {
	                       	   $$PtHash{Out}->{DTR_ARR}->[$idx]->{DTR_DFC} = $dtrdfc ;
	                       }
	                       else
	                       {
	                       		# This path must never be reached. Nevertheless, abort if reached, with useful
	                       		# message (at least for debugging)
	                       		&errorLog("DSM_DTR definition \"" . $name ."\"  \n"
                                    ."refers to an invalid check name:" . $$PtHash{Out}->{DTR}->{$name}->{Check}
                                    , $$PtHash{Out}->{DTR}->{$name}->{File}, $$PtHash{Out}->{DTR}->{$name}->{MODULE}, 'DSM_DTR_UnresDFC');
	                       }
                   	   }

                       $$PtHash{Out}->{DTR_ARR}->[$idx]->{DTR_DFC} = $dtrdfc;
                   }

                   # Push to the list of DTRs for use by shiftview feature
                   my $tmpMod = &trim($$PtHash{Out}->{DTR}->{$name}->{MODULE});
                   $$PtHash{Out}->{ProCol}->{DTRList}->{$tmpMod}->{$name . "_"  . $Offset} = $$PtHash{Out}->{DTR}->{$name}->{FILE};

                   $Offset++;
               }
           }
           $Count = $Count + $ElmSize;
       }
       # Store sum of found elements
       $$PtHash{Out}->{DTR_DATA}->{ELEMENT_COUNT} = $Count;

	   # Abort make if more than 65535 elements are configured since the current version does not support more than 65535 elements
       # (Size of the calibration array DTR_xAsgnCANRslt_CA, DTR_Unused is hardcoded to 65535, limit imposed on DSM_DTR_SIZE_CAN,
       # DSM_DTR_SIZE_KLINE, array containing the used DTR compu methods etc need to be changed if more than 65535 elements
       # need to be supported in future)
       if($$PtHash{Out}->{DTR_DATA}->{ELEMENT_COUNT} > 65535)
       {
       		&errorLog("Currently configured number of DTR elements in the project is $Count. However more than 65535 DTR elements"
            	      . " is not supported by the DSM." ,"","","DSM_Gen_FeatureNotSupported");
       }
   }


   #do numbering of compu methods within the new hash, only used compu methods are assigned
   # to number, add each used compu method to an array with array element number equal to
   # to the compu method number. This can be later used to generate the table of compu
   # methods for the compiler
   $Count = 0;
   @$PtHash{Out}->{DTR_COMP_ARR} = ();

   foreach $name (sort (keys %{$$PtHash{Out}->{DTR_COMP}}))
   {
       if( exists $$PtHash{Out}->{DTR_COMP}->{$name}->{USED})
       {
           # compu method is used

           if($Count > 255)
           {
                &errorLog("The number of used DTR compu methods in the project exceeds 255"
                          ,"","","DSM_Gen_FeatureNotSupported");
           }

           $$PtHash{Out}->{DTR_COMP}->{$name}->{REF_NUM} = $Count;
           $Count ++;
           # push key to array
           push  @{$$PtHash{Out}->{DTR_COMP_ARR}} , $name;
       }

   }



################################################################################
# Process the DSM_DTR_CONF_SIZE definitions
################################################################################


    if (exists  $$PtHash{DSM}->{DSM_DTR_CONF_SIZE})
    {
        # Check if only one definition is existing
        if( (scalar @{$$PtHash{DSM}->{DSM_DTR_CONF_SIZE}}) > 1)
        {
           # size defined more than once
            &errorLog("More than one DSM_DTR_CONF_SIZE definition found."
               . "This is not allowed \n"
               . "first occurance in file $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[0]->{FileRef} "
               . "belonging to module $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[0]->{Module}",
                 $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[1]->{FileRef}, $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[1]->{Module}, 'DSM_Conf_Double');
        }



        #######################################
        # Check if K-Line Size exists
        if (exists  $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[0]->{DSM_DTR_SIZE_KLINE}->{content})
        {
            # test contents and store it to new destination
            $buffer =  $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[0]->{DSM_DTR_SIZE_KLINE}->{content};
            $buffer =~ s/\s//sg;  #remove whitespace

            &CheckRangeMinMax($buffer,
                      1,
                      65535,
                      'DSM_DTR_SIZE_KLINE',
                      'DSM_DTR_CONF_SIZE',
                      $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[0]->{FileRef},
                      $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[0]->{Module});

            # Add information to new hash
            $$PtHash{Out}->{DTR_SIZE}->{SIZE_K}   = $buffer;
        }
        else
        {
           # no size for K-Line Calibration parameters found
            $$PtHash{Out}->{DTR_SIZE}->{SIZE_K}     = $$PtHash{Out}->{DTR_DATA}->{ELEMENT_COUNT};
            #Warning only if standard configuration is not activated
            if ($$PtHash{Out}->{StandardConfig}->{DSM_STANDARD_CONFIG_DTR} == 0)
            {
                &infoLog("DSM_DTR_CONF_SIZE definition without "
                       . "DSM_DTR_SIZE_KLINE found \n"
                       . "max. number of DTR elements used: " . $$PtHash{Out}->{DTR_DATA}->{ELEMENT_COUNT},
                         $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[0]->{FileRef},
                         $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[0]->{Module}, 'DSM_Conf_NoValueDef');
            }
        }

        #######################################
        # Check if CAN Size exists
        if (exists  $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[0]->{DSM_DTR_SIZE_CAN}->{content})
        {
            # test contents and store it to new destination
            $buffer =  $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[0]->{DSM_DTR_SIZE_CAN}->{content};
            $buffer =~ s/\s//sg;  #remove whitespace

            &CheckRangeMinMax($buffer,
                      1,
                      65535,
                      'DSM_DTR_SIZE_CAN',
                      'DSM_DTR_CONF_SIZE',
                      $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[0]->{FileRef},
                      $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[0]->{Module});

            # Add information to new hash
            $$PtHash{Out}->{DTR_SIZE}->{SIZE_CAN}   = $buffer;
        }
        else
        {
           # no size for CAN Calibration parameters found
            $$PtHash{Out}->{DTR_SIZE}->{SIZE_CAN}   = $$PtHash{Out}->{DTR_DATA}->{ELEMENT_COUNT};
            #Warning only if standard configuration is not activated
            if ($$PtHash{Out}->{StandardConfig}->{DSM_STANDARD_CONFIG_DTR} == 0)
            {
                &infoLog("DSM_DTR_CONF_SIZE definition without "
                          . "DSM_DTR_SIZE_CAN found \n"
                          . "max. number of DTR elements used: " . $$PtHash{Out}->{DTR_DATA}->{ELEMENT_COUNT},
                            $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[0]->{FileRef},
                            $$PtHash{DSM}->{DSM_DTR_CONF_SIZE}->[0]->{Module}, 'DSM_Conf_NoValueDef');
            }
        }
    }
    else
    { # no assigned check definition
        #Warning only if standard configuration is not activated
        if ($$PtHash{Out}->{StandardConfig}->{DSM_STANDARD_CONFIG_DTR} == 0)
        {
            &infoLog("DSM_DTR_CONF_SIZE definition not found.\n"
                       ."max. number of DTR elements used: $$PtHash{Out}->{DTR_DATA}->{ELEMENT_COUNT}"
                        ,'','','DSM_Conf_NoValueDef');
        }
        $$PtHash{Out}->{DTR_SIZE}->{SIZE_CAN}   = $$PtHash{Out}->{DTR_DATA}->{ELEMENT_COUNT};
        $$PtHash{Out}->{DTR_SIZE}->{SIZE_K}     = $$PtHash{Out}->{DTR_DATA}->{ELEMENT_COUNT};
    }

    #standard configuration
    if ($$PtHash{Out}->{StandardConfig}->{DSM_STANDARD_CONFIG_DTR} == 1)
    {
        my @dtr_a;
        my @xAsgnCANRslt_a;
        my @numCANOBDId_a;
        foreach my $dtr_ph (@{$$PtHash{Out}->{DTR_ARR}})
        {
            my $dtrName = $dtr_ph->{NAME};
            if (exists $$PtHash{Out}->{DTR}->{$dtr_ph->{NAME_RAW}}->{OBDMID})
            {
                push @xAsgnCANRslt_a, $dtrName;
                push @numCANOBDId_a, '0x' . $$PtHash{Out}->{DTR}->{$dtr_ph->{NAME_RAW}}->{OBDMID};
            }
            elsif ($dtr_ph->{NAME_RAW} =~ m/^DTR_OBDMID_([0-9a-fA-F]{2})_TID_.*$/)
            {
                #format: DTR_OBDMID_xx_TID_yyyyy
                my $obdId = $1;

                push @xAsgnCANRslt_a, $dtrName;
                push @numCANOBDId_a, '0x' . $obdId;
            }
            else
            {
                #collect the DTR-Elements, which does not fulfill the GS naming convention
                #to put them to the end of the array
                push @dtr_a, $dtrName;
            }
        }
        foreach my $dtrName (@dtr_a)
        {
            #elements, which does not fulfill the GS naming convention
            push @xAsgnCANRslt_a, $dtrName;
            push @numCANOBDId_a, '0x0';
        }

        $$PtHash{Out}->{DTR_xAsgnCANRslt_CA} = \@xAsgnCANRslt_a;
        $$PtHash{Out}->{DTR_numCANOBDId_CA}  = \@numCANOBDId_a;

        #size of arrays is the number of elements
        $$PtHash{Out}->{DTR_SIZE}->{SIZE_CAN}   = scalar(@{$$PtHash{Out}->{DTR_ARR}});
    }
}






sub generateDTROutput
  {
    local $/;
    # parameter passing:
    my $PtHash       =  $_[0];   # Hash wich contains all definitions after analyse call
    my $header_out   =  $_[1];   # Include path for generated files
    my $source_out   =  $_[2];   # path for generated source files
    my $docu_out     =  $_[3];   # path for generated source files
    my $pavast_out   =  $_[4];   # path for pavast files
    my $PtOutDefines =  $_[5];   # file which contains definition of output processing
    my $adx_out      =  $_[6];   # path for adx files, if not yet supported by conf_process path is root of PVER
    my @FilesToGen ;             # prototype for array to load with eval

    # private loop variables and buffers
    my $outfile;
    my $outfilename;
    my $outfilecontent = "";
    my $loopPt;
    my $name2;
    my $buffer;
    my $buffer2;
    my $LOOP;
    my $EvRes;

    my $fileCont;
    my $warnText;
    my $LoopCnt;
    my $adxLoopIdx;   # stores element index at file generation
    my $dump_id;      # identifies the loops during eval of dump file

    $fileCont = conf_process::GetFileContent(dsmbas_process::WhoAmI(), $$PtOutDefines);
    eval $fileCont;


    conf_process::Exit("can't create output information from template file: $@") if $@;


    ##############################################
    # define generated syntax by hash containing all, this can be later
    # read from a file by eval and allowes then flexible changes and configurations
    ##############################################
    # fixed text strings which will be used allways at the top of the files
    # for C context:
    my $CHead        =
      "/*********************************************************************************************\n"
    . " *   This is an automatically generated file! D o  n o t   e d i t ! \n"
    . " *   \n"
    . " *   The file is created by the DSM scripts based on the information given by the\n"
    . " *   MSR modul definition files.\n"
    . " *  \n"
    . " *********************************************************************************************/\n";




    ##############################################
    # Generate the files defined by configuration hash
    ##############################################
    # for all files to generate
    foreach  $outfile (@FilesToGen)
      {

        # open the configurated file:
        $outfilename = ${$outfile}{"FILE"};
        $outfilecontent = "";
        $LoopCnt = 0;

        # write header with auto generated statement and fixed part
        # but write the general header not for xml files, because in xml it is not interpreted as
        # comment
        if(!($outfilename =~ m/.*?\.xml/sg))
        {
            if(!($outfilename =~ m/.*?\.adx/sg)) # address calculator
            {
                $outfilecontent .= $CHead;
            }
        }

        $buffer = ${$outfile}{"FIX"};
        # evaluate within a loop all expressions in :: :: and insert result
        # instead of the expression
        while ($buffer =~ m/::(.*?)::/s)
          {
            # evaluate result
            $EvRes = eval ($1);
            &cor_eval( \$EvRes, $@, $outfilename. " FIX : \n$1", \"");
            # and insert it
            $buffer =~ s/::.*?::/$EvRes/s;
          }
        $outfilecontent .= $buffer;

        # generate all loops specified for this file
        my @kkrange;
        foreach $loopPt (@{@{$outfile}{"LOOPS"}})
           {
             $LoopCnt = $LoopCnt  + 1;
             $dump_id = ${$loopPt}{ LOOP_ID};
             $buffer = ${$loopPt}{ LOOPHEAD};

             # evaluate within a loop all expressions in :: :: and insert result
             # instead of the expression
             while ($buffer =~ m/::(.*?)::/s)
               {
                 # evaluate result
                 $EvRes = eval ($1);
                 &cor_eval( \$EvRes, $@, " $outfilename ($dump_id) HEAD : \n$1", \"");
                 # and insert it
                 $buffer =~ s/::.*?::/$EvRes/s;


               }
             $outfilecontent .= $buffer;

             # generate range for loop (iterating over this array)
             @kkrange = eval ${$loopPt}{LOOPCONTROL};
             &cor_eval(\@kkrange, $@, " $outfilename ($dump_id) LOOPCONTROL :\n ${$loopPt}{LOOPCONTROL}", []);

             foreach $LOOP (@kkrange)
               {

                $buffer = ${$loopPt}{LOOPBODY};  # get loop text from configuration hash
                 # evaluate within a loop all expressions in :: :: and insert result
                 # instead of the expression

                 while ($buffer =~ m/::(.*?)::/s)
                   {
                     # evaluate result
                     $EvRes = eval ($1);
                     &cor_eval( \$EvRes, $@, " $outfilename ($dump_id) LOOPBODY : \n$1", \"");
                     # and insert it
                     $buffer =~ s/::.*?::/$EvRes/s;
                   }
                    $outfilecontent .= $buffer;
               }

             $buffer = ${$loopPt}{ LOOPFOOTER};

             # evaluate within a loop all expressions in :: :: and insert result
             # instead of the expression
             while ($buffer =~ m/::(.*?)::/s)
               {
                 # evaluate result
                 $EvRes = eval ($1);
                 &cor_eval( \$EvRes, $@, " $outfilename ($dump_id) LOOPFOOTER : \n$1", \"");
                 # and insert it
                 $buffer =~ s/::.*?::/$EvRes/s;
               }
             $outfilecontent .= $buffer;
          }

        conf_process::Log("Generating File $outfilename \n");
        conf_process::GenerateFile($outfilename,
                                   $outfilecontent);
    }

    undef @FilesToGen;  # template no longer needed
 }



sub getAnyDfcOfDfp
{
    my $dfp_name        = $_[0];
    my $PtHash          = $_[1];
    my $PtDFCsOfDFPList = $_[2];

    if (exists($$PtHash{Out}->{ALL_DFP}->{$dfp_name}))
    {
        if(exists($$PtHash{Out}->{ALL_DFP}->{$dfp_name}->{DSM_MAX}))
        {
            push (@$PtDFCsOfDFPList, $$PtHash{Out}->{ALL_DFP}->{$dfp_name}->{DSM_MAX});
        }

        if(exists($$PtHash{Out}->{ALL_DFP}->{$dfp_name}->{DSM_MIN}))
        {
            push (@$PtDFCsOfDFPList, $$PtHash{Out}->{ALL_DFP}->{$dfp_name}->{DSM_MIN});
        }

        if(exists($$PtHash{Out}->{ALL_DFP}->{$dfp_name}->{DSM_SIG}))
        {
            push (@$PtDFCsOfDFPList, $$PtHash{Out}->{ALL_DFP}->{$dfp_name}->{DSM_SIG});
        }

        if(exists($$PtHash{Out}->{ALL_DFP}->{$dfp_name}->{DSM_NPL}))
        {
            push (@$PtDFCsOfDFPList, $$PtHash{Out}->{ALL_DFP}->{$dfp_name}->{DSM_NPL});
        }

        # If no DFC is mapped to the DFP, then just return "none" so that it is interpreted as DFC_Unused
        # with no warning being thrown
        if(scalar (@$PtDFCsOfDFPList) == 0)
        {
            push (@$PtDFCsOfDFPList, "none");
        }
    }
    else
    {
        # if no DFP by the given name exists, then just return the same name itself
        push (@$PtDFCsOfDFPList, $dfp_name);
    }
}







#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
#{
#    1;
#}

#1;
