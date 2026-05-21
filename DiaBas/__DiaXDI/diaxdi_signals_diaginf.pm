#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#   __   __   ___  ___
#  /_ / /  / /__  /    /__/
# /__/ /__/ __ / /__  /  /
#
#  C O R E
#
####################################################################################################
#

package diaxdi_signals_diaginf;

#-- pragmas and packages
use strict;
use warnings;

our $VERSION = '1.18';

##################################################
## the object constructor                       ##
##################################################
sub new {
    my $class = shift;
    my $self  = {};

    #class variables
    #all variables needs to be stored, are going into $self hash
    #this variables are in the local sense "global variables"
    $self->{LIB}                 = shift;

    $self->{RULES_VARIABLE}     = shift;
    $self->{RULES_VIRTUALS}     = shift;
    $self->{RULES_COMPUMETHODS} = shift;
    $self->{RULES_IMPLEMENT}    = shift;
    $self->{RULES_BITCOMBINER}  = shift;
	$self->{RULES_ARRAY}        = shift;
    $self->{RULES}          = undef;
    $self->{SPACE}          = undef;
    $self->{CURRENT_KEY}    = undef;
    $self->{OUT_ROOT_AP}    = undef;
    $self->{COUNT_ELEMENTS} = undef;
    $self->{ALL_INPUT_KEYS} = undef;
    $self->{ERRORS}         = undef;

    bless ($self, $class);
    return $self;
}

#-- globals

#-- functions and procedures

#---------------------------------------------------------------------------------------------------
# Start
#
# This subroutine is to be used from outside the package. It does:
# - starts the iteration through supplied hash
# - creates output hash
# - checks for missing mandatory elements
#
# returns reference to output hash
#---------------------------------------------------------------------------------------------------
sub Start
{
    my $self    = shift;
    my $hash_hp = shift;
        
    #create output hash
    my $OUT_hp = {
        'SIGNALS' => {
            'SIGNALS_ECU_VARIABLE' => [
                {
                }
            ],
            'SIGNALS_IMPLEMENT' => [
                {
                }
            ]
        }
    };
    
    my $inputHashNotPresent = 1;

    #################################################################################    
    #get variable
    
    if(defined $hash_hp->{DIAXDI_SIGNALS_STANDARD_SIGNALS} and defined $hash_hp->{DIAXDI_SIGNALS_STANDARD_SIGNALS}->{DIAXDI_SIGNALS_STANDARD_SIGNAL})
    {
    	$inputHashNotPresent = 0;
	    $self->{LIB}->Logprint("--------------------- variable ------------------------------------\n");
	    $self->{RULES} = $self->{RULES_VARIABLE};
	    $self->{ERRORS} = $self->{RULES}->GetErrors();
	
	    $self->{OUT_ROOT_AP} = $OUT_hp->{SIGNALS}->{SIGNALS_ECU_VARIABLE};
	
	    my $input_hp = $hash_hp->{DIAXDI_SIGNALS_STANDARD_SIGNALS}->{DIAXDI_SIGNALS_STANDARD_SIGNAL};
	    $self->{LIB}->ScanRecursive($self, $input_hp);
	
	    $self->{ERRORS} = $self->{RULES}->GetErrors();
	    $self->CheckVariables($input_hp);
    }
        
    #################################################################################
    #get virtuals
    
    if(defined $hash_hp->{DIAXDI_SIGNALS_VIRTUAL} and defined $hash_hp->{DIAXDI_SIGNALS_VIRTUAL}->{DIAXDI_SIGNALS_VIRTUAL_SIGNAL})
    {
    	$inputHashNotPresent = 0;
    	$self->{LIB}->Logprint("--------------------- virtuals ------------------------------------\n");
        $self->{RULES} = $self->{RULES_VIRTUALS};
        $self->{RULES}->SetErrors($self->{ERRORS});
    
        my $input_hp = $hash_hp->{DIAXDI_SIGNALS_VIRTUAL}->{DIAXDI_SIGNALS_VIRTUAL_SIGNAL};
        $OUT_hp->{SIGNALS}->{"SIGNALS_VIRTUAL_IMPLEMENT,SIGNALS_VIRTUAL"} = [];
        $self->{OUT_ROOT_AP} = $OUT_hp->{SIGNALS}->{"SIGNALS_VIRTUAL_IMPLEMENT,SIGNALS_VIRTUAL"};

        $self->{LIB}->ScanRecursive($self, $input_hp);

        $self->{ERRORS} = $self->{RULES}->GetErrors();
        $self->CheckVirtuals($input_hp);
    }


    #################################################################################
    #get compumethods
    #   1. pavast part
    #   2. direct part
    #    
    if(defined $hash_hp->{DIAXDI_SIGNALS_COMPUMETHODS})
    {
    	$inputHashNotPresent = 0;
    	$self->{LIB}->Logprint("--------------------- compumethods --------------------------------\n");
        $self->{RULES} = $self->{RULES_COMPUMETHODS};
        $self->{RULES}->SetErrors($self->{ERRORS});
    
    	if(defined $hash_hp->{DIAXDI_SIGNALS_COMPUMETHODS}->{DIAXDI_SIGNALS_COMPUMETHODS_PAVAST} and
    	   defined $hash_hp->{DIAXDI_SIGNALS_COMPUMETHODS}->{DIAXDI_SIGNALS_COMPUMETHODS_PAVAST}->{DIAXDI_SIGNALS_COMPUMETHOD_PAVAST})
    	{
            my $input_hp = $hash_hp->{DIAXDI_SIGNALS_COMPUMETHODS}->{DIAXDI_SIGNALS_COMPUMETHODS_PAVAST}->{DIAXDI_SIGNALS_COMPUMETHOD_PAVAST};
            $OUT_hp->{SIGNALS}->{"SIGNALS_COMPUMETHODS,SIGNALS_COMPUMETHOD"} = [];
            $self->{OUT_ROOT_AP} = $OUT_hp->{SIGNALS}->{"SIGNALS_COMPUMETHODS,SIGNALS_COMPUMETHOD"};
                                      
            $self->{LIB}->ScanRecursive(
                $self, 
                $input_hp
            );
            $self->CheckPavast($input_hp);
    	}
    	
    	my $number_of_pavast_methods =  @{$self->{OUT_ROOT_AP}};
    	
    	if(defined $hash_hp->{DIAXDI_SIGNALS_COMPUMETHODS}->{DIAXDI_SIGNALS_COMPUMETHODS_DIRECT} and
    	   defined $hash_hp->{DIAXDI_SIGNALS_COMPUMETHODS}->{DIAXDI_SIGNALS_COMPUMETHODS_DIRECT}->{DIAXDI_SIGNALS_COMPUMETHOD})
    	{
            my $input_hp = $hash_hp->{DIAXDI_SIGNALS_COMPUMETHODS}->{DIAXDI_SIGNALS_COMPUMETHODS_DIRECT}->{DIAXDI_SIGNALS_COMPUMETHOD};
            $self->{LIB}->ScanRecursive(
                $self, 
                $input_hp,
                $number_of_pavast_methods
            );
            $self->CheckDirect($input_hp);	
    	}
    	
        $self->{ERRORS} = $self->{RULES}->GetErrors();   
    }

    #################################################################################
    #get implement
    
    if(defined $hash_hp->{DIAXDI_SIGNALS_STANDARD_SIGNALS} and defined $hash_hp->{DIAXDI_SIGNALS_STANDARD_SIGNALS}->{DIAXDI_SIGNALS_STANDARD_SIGNAL})
    {
    	$inputHashNotPresent = 0;
	    $self->{LIB}->Logprint("--------------------- implement -----------------------------------\n");
	    $self->{RULES} = $self->{RULES_IMPLEMENT};
	    $self->{RULES}->SetErrors($self->{ERRORS});
	
	    my $input_hp = $hash_hp->{DIAXDI_SIGNALS_STANDARD_SIGNALS}->{DIAXDI_SIGNALS_STANDARD_SIGNAL};
	    $self->{OUT_ROOT_AP} = $OUT_hp->{SIGNALS}->{SIGNALS_IMPLEMENT};
	
	    $self->{RULES}->SetCompumethodsHRef(
	        $hash_hp->{DIAXDI_SIGNALS_COMPUMETHODS}->{DIAXDI_SIGNALS_COMPUMETHODS_PAVAST}->{DIAXDI_SIGNALS_COMPUMETHOD_PAVAST},
	        $hash_hp->{DIAXDI_SIGNALS_COMPUMETHODS}->{DIAXDI_SIGNALS_COMPUMETHODS_DIRECT}->{DIAXDI_SIGNALS_COMPUMETHOD}
	    );
	
	    $self->{LIB}->ScanRecursive($self, $input_hp);
	
	    $self->{ERRORS} = $self->{RULES}->GetErrors();
	        
	    $self->CheckImplement($input_hp);
    }
    
    if($inputHashNotPresent)
    {
    	$OUT_hp = undef;
    }
    #$self->{LIB}->DumpHRef($OUT_hp, "c:\\temp\\out_final.txt");
   
	#################################################################################
	#get bitcombiner
	if(defined $hash_hp->{DIAXDI_SIGNALS_BITCOMBINER_SIGNALS} and defined $hash_hp->{DIAXDI_SIGNALS_BITCOMBINER_SIGNALS}->{DIAXDI_SIGNALS_BITCOMBINER_SIGNAL})
    {

	  
    	$inputHashNotPresent = 0;
	    $self->{LIB}->Logprint("--------------------- BitCombiner -----------------------------------\n");
	    $self->{RULES} = $self->{RULES_BITCOMBINER};
	    $self->{RULES}->SetErrors($self->{ERRORS});
	    my $input_hp = $hash_hp->{DIAXDI_SIGNALS_BITCOMBINER_SIGNALS}->{DIAXDI_SIGNALS_BITCOMBINER_SIGNAL};
		$OUT_hp->{SIGNALS}->{"SIGNALS_BITCOMBINER_SIGNALS,SIGNALS_BITCOMBINER_SIGNAL"} = [];      #Hash that will be pushed to signals
	    $self->{OUT_ROOT_AP} = $OUT_hp->{SIGNALS}->{"SIGNALS_BITCOMBINER_SIGNALS,SIGNALS_BITCOMBINER_SIGNAL"};
	    
	    $self->{LIB}->ScanRecursive($self, $input_hp);
	
	    $self->{ERRORS} = $self->{RULES}->GetErrors();
	        
	    $self->CheckBitcombiner($input_hp);     # Checks if any mandatory tags are missing.
    }
    
    if($inputHashNotPresent)
    {
    	$OUT_hp = undef;
    }
     
    #################################################################################
	#get Array
	if(defined $hash_hp->{DIAXDI_SIGNALS_ARRAY_IMPLEMENT} and defined $hash_hp->{DIAXDI_SIGNALS_ARRAY_IMPLEMENT}->{DIAXDI_SIGNALS_ARRAY})
    {

    	$inputHashNotPresent = 0;
	    $self->{LIB}->Logprint("--------------------- ARRAY IMPLEMENT -----------------------------------\n");
	    $self->{RULES} = $self->{RULES_ARRAY};
	    $self->{RULES}->SetErrors($self->{ERRORS});
		my $input_hp = $hash_hp->{DIAXDI_SIGNALS_ARRAY_IMPLEMENT}->{DIAXDI_SIGNALS_ARRAY};
		$OUT_hp->{SIGNALS}->{"SIGNALS_ARRAY_IMPLEMENT,SIGNALS_ARRAY"} = [];       # Hash that will be pushed to signals
	    $self->{OUT_ROOT_AP} = $OUT_hp->{SIGNALS}->{"SIGNALS_ARRAY_IMPLEMENT,SIGNALS_ARRAY"};

	    $self->{LIB}->ScanRecursive($self, $input_hp);
	
	    $self->{ERRORS} = $self->{RULES}->GetErrors();
	        
	    $self->CheckArray($input_hp);       # Checks if any mandatory tags are missing.
    }
    
    if($inputHashNotPresent)
    {
    	$OUT_hp = undef;
    }
   
    return $OUT_hp; 
}

#---------------------------------------------------------------------------------------------------
# GetErrors
#
# Reports all errors and warnings.
#
# returns $errors_hp
#---------------------------------------------------------------------------------------------------
sub GetErrors
{
    my $self = shift;  

    return $self->{ERRORS};
}

#---------------------------------------------------------------------------------------------------
# CheckVariables
# Scan through the input standard signals structure and check if certain mandatory elements or its 
# content are missing. Report found errors. 
#---------------------------------------------------------------------------------------------------
sub CheckVariables
{
    my $self        = shift;
    my $diaxdi_ap   = shift;
    
    my @diaxdi_a = @$diaxdi_ap;

    $self->{LIB}->Logprint("CheckVariables..\n");
    for(my $i = 0; $i <= $#diaxdi_a; $i++)
    {
        if($i > $self->{LIB}->{NUMBER}) {next;}    #debug only

        $self->{IN_ROOT_HP}->{FileRef}  = $diaxdi_a[$i]->{FileRef};
        
        if(!defined $diaxdi_a[$i]->{DIAXDI_SIGNALS_SIGNAME} or $diaxdi_a[$i]->{DIAXDI_SIGNALS_SIGNAME}->{content} eq q{})
        {
            $self->{CURRENT_ELEMENT} = "standard signals element #$i";
        }
        else
        {
            $self->{CURRENT_ELEMENT} = $diaxdi_a[$i]->{DIAXDI_SIGNALS_SIGNAME}->{content};
        }

        if(defined $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}})
        {
            $self->{CURRENT_ERROR_AP} = $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}}->{error};
        }
        else
        {
            $self->{CURRENT_ERROR_AP} = [];
        }

        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_ABSTRACT_EN', 'CheckVariables');

        #$self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_SPECIFICATION', 'CheckVariables');
        #$self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_SIGNALS_SPECIFICATION}, 'DIAXDI_SIGNALS_MESSAGE_DEFINITION', 'CheckVariables');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_SIGNALS_SPECIFICATION}->{DIAXDI_SIGNALS_MESSAGE_DEFINITION}, 'DIAXDI_SIGNALS_MESSAGE_DEFINITION_DATATYPE', 'CheckVariables');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_SIGNALS_SPECIFICATION}->{DIAXDI_SIGNALS_MESSAGE_DEFINITION}, 'DIAXDI_SIGNALS_MESSAGE_DEFINITION_MESSAGENAME', 'CheckVariables');  
    }

}

#---------------------------------------------------------------------------------------------------
# CheckVirtuals
# Scan through the input virtual signals structure and check if certain mandatory elements or its 
# content are missing. Report found errors. 
#---------------------------------------------------------------------------------------------------
sub CheckVirtuals
{
    my $self        = shift;
    my $diaxdi_ap   = shift;
    
    my @diaxdi_a = @$diaxdi_ap;
    $self->{LIB}->Logprint("CheckVirtuals..\n");

    for(my $i = 0; $i <= $#diaxdi_a; $i++)
    {
        if($i > $self->{LIB}->{NUMBER}) {next;}    #debug only

        $self->{IN_ROOT_HP}->{FileRef}  = $diaxdi_a[$i]->{FileRef};
        
        if(!defined $diaxdi_a[$i]->{DIAXDI_SIGNALS_VIRTUAL_SIGNAME} or $diaxdi_a[$i]->{DIAXDI_SIGNALS_VIRTUAL_SIGNAME}->{content} eq q{})
        {
            $self->{CURRENT_ELEMENT} = "virtual signals element #$i";
        }
        else
        {
            $self->{CURRENT_ELEMENT} = $diaxdi_a[$i]->{DIAXDI_SIGNALS_VIRTUAL_SIGNAME}->{content};
        }

        if(defined $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}})
        {
            $self->{CURRENT_ERROR_AP} = $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}}->{error};
        }
        else
        {
            $self->{CURRENT_ERROR_AP} = [];
        }

        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_VIRTUAL_SIGNAME', 'CheckVirtuals');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_VIRTUAL_CALLBACKFCT', 'CheckVirtuals');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_VIRTUAL_BITLENGTH', 'CheckVirtuals');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_VIRTUAL_ABSTRACT_EN', 'CheckVirtuals');
    }

}

#---------------------------------------------------------------------------------------------------
# CheckPavast
# Scan through the input pavast compumethods structure and check if certain mandatory elements or 
# its content are missing. Report found errors. 
#---------------------------------------------------------------------------------------------------
sub CheckPavast
{
    my $self        = shift;
    my $diaxdi_ap   = shift;
    
    my @diaxdi_a = @$diaxdi_ap;
    $self->{LIB}->Logprint("CheckPavast..\n");

    for(my $i = 0; $i <= $#diaxdi_a; $i++)
    {
        if($i > $self->{LIB}->{NUMBER}) {next;}    #debug only

        $self->{IN_ROOT_HP}->{FileRef}  = $diaxdi_a[$i]->{FileRef};
        
        if(!defined $diaxdi_a[$i]->{DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME} or $diaxdi_a[$i]->{DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME}->{content} eq q{})
        {
            $self->{CURRENT_ELEMENT} = "pavast compumethods element #$i";
        }
        else
        {
            $self->{CURRENT_ELEMENT} = $diaxdi_a[$i]->{DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME}->{content};
        }

        if(defined $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}})
        {
            $self->{CURRENT_ERROR_AP} = $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}}->{error};
        }
        else
        {
            $self->{CURRENT_ERROR_AP} = [];
        }

        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME', 'CheckPavast');

    }
   
}
#---------------------------------------------------------------------------------------------------
# CheckDirect
# Scan through the input direct compumethods structure and check if certain mandatory elements or 
# its content are missing. Report found errors. 
#---------------------------------------------------------------------------------------------------
sub CheckDirect
{
    my $self        = shift;
    my $diaxdi_ap   = shift;
    
    my @diaxdi_a = @$diaxdi_ap;
    $self->{LIB}->Logprint("CheckDirect..\n");
    for(my $i = 0; $i <= $#diaxdi_a; $i++)
    {
        if($i > $self->{LIB}->{NUMBER}) {next;}    #debug only

        $self->{IN_ROOT_HP}->{FileRef}  = $diaxdi_a[$i]->{FileRef};
        
        if(!defined $diaxdi_a[$i]->{DIAXDI_SIGNALS_COMPUMETHOD_NAME} or $diaxdi_a[$i]->{DIAXDI_SIGNALS_COMPUMETHOD_NAME}->{content} eq q{})
        {
            $self->{CURRENT_ELEMENT} = "direct compumethods element #$i";
        }
        else
        {
            $self->{CURRENT_ELEMENT} = $diaxdi_a[$i]->{DIAXDI_SIGNALS_COMPUMETHOD_NAME}->{content};
        }

        if(defined $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}})
        {
            $self->{CURRENT_ERROR_AP} = $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}}->{error};
        }
        else
        {
            $self->{CURRENT_ERROR_AP} = [];
        }

        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_COMPUMETHOD_NAME', 'CheckDirect');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_COMPUMETHOD_TYPE', 'CheckDirect');        
 
    }
    
}
#---------------------------------------------------------------------------------------------------
# CheckImplement
# Scan through the input standard signals structure and check if certain mandatory elements or its 
# content are missing. Report found errors. 
#---------------------------------------------------------------------------------------------------
sub CheckImplement
{
    my $self        = shift;
    my $diaxdi_ap   = shift;
    
    my @diaxdi_a = @$diaxdi_ap;

    $self->{LIB}->Logprint("CheckImplement..\n");

    for(my $i = 0; $i <= $#diaxdi_a; $i++)
    {
        if($i > $self->{LIB}->{NUMBER}) {next;}    #debug only

        $self->{IN_ROOT_HP}->{FileRef}  = $diaxdi_a[$i]->{FileRef};
        
        if(!defined $diaxdi_a[$i]->{DIAXDI_SIGNALS_SIGNAME} or $diaxdi_a[$i]->{DIAXDI_SIGNALS_SIGNAME}->{content} eq q{})
        {
            $self->{CURRENT_ELEMENT} = "standard signals element #$i";
        }
        else
        {
            $self->{CURRENT_ELEMENT} = $diaxdi_a[$i]->{DIAXDI_SIGNALS_SIGNAME}->{content};
        }

        if(defined $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}})
        {
            $self->{CURRENT_ERROR_AP} = $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}}->{error};
        }
        else
        {
            $self->{CURRENT_ERROR_AP} = [];
        }

        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_SIGNAME', 'CheckImplement');
        #$self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_SPECIFICATION', 'CheckImplement');
        #$self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_SIGNALS_SPECIFICATION}, 'DIAXDI_SIGNALS_MESSAGE_DEFINITION', 'CheckImplement');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_SIGNALS_SPECIFICATION}->{DIAXDI_SIGNALS_MESSAGE_DEFINITION}, 'DIAXDI_SIGNALS_MESSAGE_DEFINITION_DATATYPE', 'CheckImplement');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_SIGNALS_SPECIFICATION}->{DIAXDI_SIGNALS_MESSAGE_DEFINITION}, 'DIAXDI_SIGNALS_MESSAGE_DEFINITION_MESSAGENAME', 'CheckImplement');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_SIGNALS_SPECIFICATION}->{DIAXDI_SIGNALS_MESSAGE_DEFINITION}, 'DIAXDI_SIGNALS_CM_TYPE', 'CheckImplement');
        #$self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_SIGNALS_SPECIFICATION}, 'DIAXDI_SIGNALS_PHYS_RANGE', 'CheckImplement');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_SIGNALS_SPECIFICATION}, 'DIAXDI_SIGNALS_OBD_RELEVANCE', 'CheckImplement');
        #$self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_SIGNALS_SPECIFICATION}, 'DIAXDI_SIGNALS_CONV', 'CheckImplement');
        
        if(defined $diaxdi_a[$i]->{DIAXDI_SIGNALS_SPECIFICATION}->{DIAXDI_SIGNALS_CONV})
        {
            #if($self->{CURRENT_ELEMENT} ne 'MyFirstSignal') {next;}
            #gotta scroll thru entire array...
            my $aref = $diaxdi_a[$i]->{DIAXDI_SIGNALS_SPECIFICATION}->{DIAXDI_SIGNALS_CONV};
            my @arr = @$aref;
            for(my $j = 0; $j <= $#arr; $j++)
            {
                #$self->{LIB}->IsMissing($self, $arr[$j], 'DIAXDI_SIGNALS_CONVTYPE', 'CheckImplement');
                
                if(!defined $arr[$j]->{DIAXDI_SIGNALS_SIGNALLENGTH})
                {
                    if(!defined $diaxdi_a[$i]->{DIAXDI_SIGNALS_SPECIFICATION}->{DIAXDI_SIGNALS_OBD_SPECIFICATION}->{DIAXDI_SIGNALS_PID_DATABYTE})
                    {
                        $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_SIGNALLENGTH #$j is missing", 'CheckImplement');
                    }
                }
                #$self->{LIB}->IsMissing($self, $arr[$j], 'DIAXDI_SIGNALS_CONVMETHOD', 'CheckImplement');

                if(defined $arr[$j]->{DIAXDI_SIGNALS_CONVMETHOD} and
                   defined $arr[$j]->{DIAXDI_SIGNALS_CONVMETHOD}->{DIAXDI_SIGNALS_CONVTYPE_DIRECT} and
                   defined $arr[$j]->{DIAXDI_SIGNALS_CONVMETHOD}->{DIAXDI_SIGNALS_CONVTYPE_DIRECT}->{DIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE}
                )
                {
                    if(!defined $arr[$j]->{DIAXDI_SIGNALS_CONVMETHOD}->{DIAXDI_SIGNALS_CONVTYPE_DIRECT}->{DIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE}->{DIAXDI_SIGNALS_CONVTYPE_INTERNAL_RANGE_LIMIT_LOW})
                    {
                        $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "Signal was configured to be converted by a calculated linear conversion by internal limits for conversion type " . $arr[$j]->{DIAXDI_SIGNALS_CONVTYPE}->{content}. " but the lower limit is missing.", 'CheckImplement');
                    }
                    if(!defined $arr[$j]->{DIAXDI_SIGNALS_CONVMETHOD}->{DIAXDI_SIGNALS_CONVTYPE_DIRECT}->{DIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE}->{DIAXDI_SIGNALS_CONVTYPE_INTERNAL_RANGE_LIMIT_HIGH})
                    {
                        $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "Signal was configured to be converted by a calculated linear conversion by internal limits for conversion type " . $arr[$j]->{DIAXDI_SIGNALS_CONVTYPE}->{content}. " but the higher limit is missing.", 'CheckImplement');
                    }                    
                }   
            }
        }  
    }
}
#--------------------------------------------------------------------------------------------------
#Check BitCombiners
# Scan through the input Bitcombiner signal structure and check if certain mandatory elements or 
# its content are missing. Report found errors. 
#---------------------------------------------------------------------------------------------------
sub CheckBitcombiner
{
    my $self        = shift;
    my $diaxdi_ap   = shift; # Array of  bitcombiner signal  configurations

    my @diaxdi_a = @$diaxdi_ap;
    $self->{LIB}->Logprint("CheckBitcombiner..\n");

    for(my $i = 0; $i <= $#diaxdi_a; $i++)
    {
        if($i > $self->{LIB}->{NUMBER}) {next;}    #debug only

        $self->{IN_ROOT_HP}->{FileRef}  = $diaxdi_a[$i]->{FileRef};
        
        
        if(!defined $diaxdi_a[$i]->{DIAXDI_SIGNALS_BITCOMBINER_SIGNAL_NAME} or $diaxdi_a[$i]->{DIAXDI_SIGNALS_BITCOMBINER_SIGNAL_NAME}->{content} eq q{})
		{
            $self->{CURRENT_ELEMENT} = "BitCombiner signals element #$i";
        }
        else
        {
            $self->{CURRENT_ELEMENT} = $diaxdi_a[$i]->{DIAXDI_SIGNALS_BITCOMBINER_SIGNAL_NAME}->{content};
        }

        if(defined $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}})
        {
            $self->{CURRENT_ERROR_AP} = $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}}->{error};
        }
        else
        {
            $self->{CURRENT_ERROR_AP} = [];
        }

        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_BITCOMBINER_SIGNAL_NAME', 'CheckBitcombiner');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_BITCOMBINER_ABSTRACT_EN', 'CheckBitcombiner');
        
		#Since DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_NAME , DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS are inside a array , it's reference
		# is assigned to another array and from that array using it's index , those elements can be accessed.
		if(defined $diaxdi_a[$i]->{DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST}->{DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL})
		{
		   my $ref=$diaxdi_a[$i]->{DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST}->{DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL};
		   my @arr = @$ref ;
		    for(my $j = 0; $j <= $#arr; $j++)
			{
			    if(!defined $arr[$j]->{DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_NAME})
				{
				    $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_NAME #$j is missing", 'CheckBitcombiner');
				}
				$self->{LIB}->IsMissing($self, $arr[$j], 'DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_NAME', 'CheckBitcombiner');
				if(!defined $arr[$j]->{DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS})
				{
				    $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS #$j is missing", 'CheckBitcombiner');
				}
				$self->{LIB}->IsMissing($self, $arr[$j], 'DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS', 'CheckBitcombiner');
			}
		}
		
    }

}
#--------------------------------------------------------------------------------------------------
#Check Array
# Scan through the input Array signal structure and check if certain mandatory elements or 
# its content are missing. Report found errors. 
#---------------------------------------------------------------------------------------------------
sub CheckArray
{
    my $self        = shift;
    my $diaxdi_ap   = shift; # Array of  bitcombiner signal  configurations

    my @diaxdi_a = @$diaxdi_ap;
    $self->{LIB}->Logprint("CheckArray..\n");

    for(my $i = 0; $i <= $#diaxdi_a; $i++)
    {
        if($i > $self->{LIB}->{NUMBER}) {next;}    #debug only

        $self->{IN_ROOT_HP}->{FileRef}  = $diaxdi_a[$i]->{FileRef};
        
        
        if(!defined $diaxdi_a[$i]->{DIAXDI_SIGNALS_ARRAY_SIGNAME} or $diaxdi_a[$i]->{DIAXDI_SIGNALS_ARRAY_SIGNAME}->{content} eq q{})
		{
            $self->{CURRENT_ELEMENT} = "Array signals element #$i";
        }
        else
        {
            $self->{CURRENT_ELEMENT} = $diaxdi_a[$i]->{DIAXDI_SIGNALS_ARRAY_SIGNAME}->{content};
        }

        if(defined $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}})
        {
            $self->{CURRENT_ERROR_AP} = $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}}->{error};
        }
        else
        {
            $self->{CURRENT_ERROR_AP} = [];
        }

        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_ARRAY_SIGNAME', 'CheckArray');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_ARRAY_LENGTH', 'CheckArray');
		$self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_TYPE', 'CheckArray');
		$self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_ARR_DATATYPE', 'CheckArray');
		$self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_ARRAY_ABSTRACT_EN', 'CheckArray');
		$self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_SIGNALS_MESSAGE_NAME', 'CheckArray');
        
    }
}
#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

__END__

# POD Documentation

