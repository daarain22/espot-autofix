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
# This is a collection of useful functions to be used while transforming diaxdi hashes into diaginf.
#

package diaxdi_lib;

#-- pragmas and packages
use strict;
use warnings;
our $VERSION = 1.14;

#-- functions and procedures

##################################################
## the object constructor                       ##
##################################################
sub new {
    my $class = shift;
    my $self  = {};

    #all variables needs to be stored, are going into $self hash
    $self->{PRINT_AVAILABLE}    = undef;
    $self->{SPACE}              = undef;
    $self->{ELEMENT_RESULT}     = undef;    #undef=0, applied=1, error=2
    $self->{CURR_ELEMENT_NAME}  = undef;
    $self->{NUMBER}             = 99999;    #for debugging

    bless ($self, $class);
    return $self;
}

#---------------------------------------------------------------------------------------------------
# ScanRecursive
#
# Goes through supplied diaxdi array and starts iteration for each element, creates
# corresponing diaginf element.
#
# Input parameters:
# ref:          reference to object in use (diaxdi_NAME_diaginf)
# diaxdi_ap:    reference to diaxdi array, which is to be scanned
# count:        count the supplied compumethods
#---------------------------------------------------------------------------------------------------
sub ScanRecursive
{
    my $self        = shift;    #lib itself
    my $ref         = shift;    #ref to object in use
    my $diaxdi_ap   = shift;    #ref to array to scan
    my $count       = shift;    #this is used only in diaxdi_signals_diaginf for compumethods
  
    $ref->{COUNT_ELEMENTS} = 0;

    if(defined $count) #this will be defined after pavast_methods only
    {
        $ref->{COUNT_ELEMENTS} = $count;
    }

    my $id =  $ref->{RULES}->WhoAmI();

    for my $diaxdi_element (@$diaxdi_ap)
    {
        #$self->{NUMBER} = 39;                                 #debug only
        if($ref->{COUNT_ELEMENTS} > $self->{NUMBER}) { next;}  #debug only

        $self->Logprint( "[" . $ref->{COUNT_ELEMENTS} . "]");

        my $cname = $ref->{RULES}->SetCurrentElement($diaxdi_element); #element name (string)

        #lets prepare in case this element is faulty
        if(defined $ref->{ERRORS}->{errors}->{$cname})
        {
            $ref->{RULES}->{CURRENT_ERROR_AP} = $ref->{ERRORS}->{errors}->{$cname}->{error};
        }
        else
        {
            $ref->{RULES}->{CURRENT_ERROR_AP} = [];
        }

        #if the element already has warnings - use its array, otherwise make new
        if(defined $ref->{ERRORS}->{warnings}->{$cname})
        {
            $ref->{RULES}->{CURRENT_WARN_AP} = $ref->{ERRORS}->{warnings}->{$cname}->{warning};
        }
        else
        {
            $ref->{RULES}->{CURRENT_WARN_AP} = [];
        }


        #if the element already has info - use its array, otherwise make new
        if(defined $ref->{ERRORS}->{infos}->{$cname})
        {
            $ref->{RULES}->{CURRENT_INFO_AP} = $ref->{ERRORS}->{infos}->{$cname}->{info};
        }
        else
        {
            $ref->{RULES}->{CURRENT_INFO_AP} = [];
        }


        $ref->{ELEMENT_RESULT} = 0; #at start result is 0(undef)

        @{$ref->{OUT_ROOT_AP}}[$ref->{COUNT_ELEMENTS}] = {};    #add new element into output hash

        $ref->{RULES}->{IN_ROOT_HP} = $diaxdi_element;          #set ref to root in output hash

        $ref->{RULES}->{ELEMENT_NUMBER} = $ref->{COUNT_ELEMENTS};   #set count for elements in array
		
        $self->IterateHash($diaxdi_element, $ref);              #start iteration
		
        $self->UnsetCurrentElement($ref);

        $ref->{COUNT_ELEMENTS}++;
    }
    return;
}

#---------------------------------------------------------------------------------------------------
# UnsetCurrentElement
#
# Unset $ref->{RULES}->{CURRENT_ELEMENT} variable.
#
# Input parameters:
# ref:  reference to rules object in use (diaxdi_NAME_rules)
#---------------------------------------------------------------------------------------------------
sub UnsetCurrentElement
{
    my $self    = shift;
    my $ref     = shift;

    $ref->{RULES}->{CURRENT_ELEMENT} = undef;

    return;
}

#---------------------------------------------------------------------------------------------------
# IsANSI
#
# Is the string ANSI conform?
#
# returns 1 if yes and 0 if not.
#---------------------------------------------------------------------------------------------------
sub IsANSI
{
    my $self    = shift;
    my $str     = shift;

    $str =~ s/^[\ ]//g; #remove leading
    $str =~ s/[\ ]$//g; #and trailing spaces

    if($str =~ /[^0-9a-zA-Z\_\]\[]/ or $str =~ /^[0-9]/)
    {
        return 0;
    }

    return 1;
}
#---------------------------------------------------------------------------------------------------
# IsNumber
#
# Is number?
#
# returns 1 if yes and 0 if not.
#---------------------------------------------------------------------------------------------------
sub IsNumber
{
    my $self    = shift;
    my $str     = shift;

    if($str =~ /[^0-9\-\.]/)
    {
        return 0;
    }

    return 1;
}
#---------------------------------------------------------------------------------------------------
# IsAvailable
#
# Is the key present in hash?
#
# returns 1 if present and 0 if not.
#---------------------------------------------------------------------------------------------------
sub IsAvailable
{
    my $self = shift;
    my $hash_hp = shift;
    my $key = shift;

    if(exists($$hash_hp{$key}))
    {
        return 1;
    }

    return 0;
}

#help function
# used to show current output hash
sub show
{
    my $self = shift;

    $self->iterateHashShow(shift);
    $self->Logprint("\n");

    return;
}

#help function
# "show" version on iteration through hash
sub iterateHashShow
{
    my $self = shift;
    my $hash_hp = shift;

    $self->{SPACE} .= q{  };

    my $count = 0;

    $self->Logprint("\n");

    while ( my ($key, $value) = each %$hash_hp)
    {
        $self->Logprint($self->{SPACE} . $count++ . ")" . $key . " => ");         #TAG

        if($value =~ /HASH/)
        {
            $self->iterateHashShow($value);
        }
        elsif($value =~ /ARRAY/)
        {
            $self->iterateArrayShow($value);
        }
        else
        {
            $self->Logprint($self->chompIt($value) . "\n");    #value of the TAG
        }
    }

    chop $self->{SPACE};
    chop $self->{SPACE};

    return;
}
#help function
#"show" version of iterate through array function
sub iterateArrayShow
{
    my $self = shift;
    my $array_pa = shift;

    $self->{SPACE} .= q{  };
    my $count = 0;
    $self->Logprint("\n");

    for my $element (@$array_pa)
    {
       $self->Logprint($self->{SPACE} . "[" . $count++ . "]");
       if($element =~ /HASH/)
       {
           $self->iterateHashShow($element);
       }
       elsif($element =~ /ARRAY/)
       {
           $self->iterateArrayShow($element);
       }
       else
       {
            $self->Logprint("no hash and no array = " . $element . " -> no good.\n");
       }
    }
    chop $self->{SPACE};
    chop $self->{SPACE};

    return;
}

#---------------------------------------------------------------------------------------------------
# IterateHash
#
# in: ref to hash to spy in
# in: ref to object with ""rules""
#---------------------------------------------------------------------------------------------------
sub IterateHash
{
    my $self    = shift;    #lib itself
    my $hash_hp = shift;    #ref on hash to be used
    my $ref     = shift;    #ref to object in use, it contains ref to rules and such.
                            #for detailed info look into diaxdi_???_diaginf.pm file

    $self->{SPACE} .= "  ";  #this variable used just for fine print

    my $count = 0;  #this variable used just to count elements inside hash

    $self->Logprint("\n");
    while ( my ($key, $value) = each %$hash_hp)
    {
        $self->Logprint($self->{SPACE} . $count++ . ")" . $key . " => ");         #TAG
        $ref->{CURRENT_KEY} = $key;
        unless($key eq 'content' or $key eq 'FileRef' or $key eq 'Module')  #to check if mandatory elemens present
        {
            push @{$ref->{ALL_INPUT_KEYS}}, $key;
        }
        	       
        $self->{ELEMENT_RESULT} = $ref->{RULES}->Apply($key, $hash_hp, @{$ref->{OUT_ROOT_AP}}[$ref->{COUNT_ELEMENTS}]);   #main call to rules

        if($self->{ELEMENT_RESULT} == 2)
        {
            $self->Logprint(".\n");
            $self->Logprint($self->{SPACE} . ".\n");
            last;
        }

        #below is standard recursion schema
        if(ref($value) =~ /HASH/) 
        {
            $self->IterateHash($value, $ref);
            if($self->{ELEMENT_RESULT} == 2)
            {
                $self->Logprint($self->{SPACE} . ".\n");
                last;
            }
        }
		# There are some cases where "ARRAY" is given as a value to a tag , in that case iteratearray subroutine is called on string "ARRAY"
		#which may lead to build crash , so ref() function is used to avoid such case.
        elsif(ref($value) =~ /ARRAY/) 
        {
            $self->IterateArray($value, $ref);
        }
        else
        {
            $self->Logprint($self->chompIt($value) . "\n");    #value of the TAG
        }
    }

    chop $self->{SPACE};
    chop $self->{SPACE};

    return;
}

#---------------------------------------------------------------------------------------------------
# IterateArray
#
# in: ref to array to spy in
# in: ref to object with ""rules""
#---------------------------------------------------------------------------------------------------
sub IterateArray
{
    my $self        = shift;    #lib itself
    my $array_pa    = shift;    #ref to array
    my $ref         = shift;    #ref to object in use, it contains ref to rules and such.
                                #for detailed info look into diaxdi_???_diaginf.pm file
	

    $self->{SPACE} .= "  ";
    my $count = 0;
    $self->Logprint("\n");
    my $key = $ref->{CURRENT_KEY};
   
    for my $element (@$array_pa)
    {
	    
        $ref->{RULES}->UpdatePairs($key, $count);                #

        $self->Logprint($self->{SPACE} . "[" . $count++ . "]");

       if($element =~ /HASH/)
       {
            $self->IterateHash($element, $ref);
            if($self->{ELEMENT_RESULT} == 2)
            {
                $self->Logprint("+++++ element is errored, breaking from array\n");
                last;
            }
       }
       elsif($element =~ /ARRAY/)
       {
           $self->IterateArray($element, $ref);
       }
       else
       {
            $self->Logprint("no hash and no array = " . $element . " -> no good.\n");
       }
    }
    chop $self->{SPACE};
    chop $self->{SPACE};

    return;
}

#---------------------------------------------------------------------------------------------------
# chompIt
#
# local implementation of chomp
#
# in: scalar to be chomped
# returns chomped scalar
#---------------------------------------------------------------------------------------------------
sub chompIt
{
    my $self = shift;
    my $value = shift;

    $value =~ s/\n//g;  #remove carriage return
    $value =~ s/\ //g;  #remove empty spaces

    return $value;
}

#---------------------------------------------------------------------------------------------------
# PrintErrorsAndWarnings
#
# Print currently known errors and warnings in the convinient way.
#
# in: reference to errors and warnings hash
#---------------------------------------------------------------------------------------------------
sub PrintErrorsAndWarnings
{
    my $self = shift;
    my $errors_hp = shift;

    $self->Logprint("############ errors and warnings ##############\n");

    foreach my $entry (keys %$errors_hp)
    {
        $self->Logprint($entry . ":\n");
        foreach my $error (sort keys %{$errors_hp->{$entry}})
        {
            $self->Logprint("  " . $error . ":\n");
            my $href = $errors_hp->{$entry}->{$error};
            foreach my $subkey (keys %$href)
            {
                if($subkey eq 'fileref') {next;}

                for my $err (@{$href->{$subkey}})
                {
                    $self->Logprint("\t\t\t" . $subkey . " => " . $err->{message} . ' :: ' . $err->{debug} . "\n");
                }
            }
        }
    }
}

#help function to turn on or off print functionality for debugging
sub PrintAvailable
{
    my $self = shift;
    if (@_) { $self->{PRINT_AVAILABLE} = shift }
    return $self->{PRINT_AVAILABLE};
}

#help function to print or not to print, that is the question
sub Logprint
{
    my $self = shift;

    if($self->{PRINT_AVAILABLE})
    {
        print @_;
    }
}

#help function to save the hash into file
sub DumpHRef
{
    my $self = shift;
    my $href = shift;   #href to hash
    my $file = shift;   #file to save into

    if(open(FILE, ">", $file))
    {
        print FILE Dumper($href);
        close(FILE);
        $self->Logprint($file . " is written\n");
    }
    return;
}

#---------------------------------------------------------------------------------------------------
# PushInfo
#
# Put found info into the infos hash
#
# in: reference to the "diaxdi_NAME_diaginf" object, where info hash is stored
# in: message to be stored as an info
# in: debug information to this message, usually the name of the reporting function
#---------------------------------------------------------------------------------------------------
sub PushInfo
{
    my $self    = shift;
    my $tiInfo  = shift;
    my $ref     = shift;
    my $str     = shift;
    my $debug   = shift;

    if(!defined $debug) {$debug = q{};}

    push @{$ref->{CURRENT_INFO_AP}}, {
        'message'  =>  $str,
        'debug'    =>  $debug
    };
    $ref->{ERRORS}->{infos}->{$ref->{CURRENT_ELEMENT}} = {
        'info'      =>  $ref->{CURRENT_INFO_AP},
        'fileref'   =>  $ref->{IN_ROOT_HP}->{FileRef},
        'module'    =>  $ref->{IN_ROOT_HP}->{Module},
        'ti'        =>  $tiInfo,
        'element'   =>  $ref->{CURRENT_ELEMENT},
    };
}


#---------------------------------------------------------------------------------------------------
# PushError
#
# Put found error into the errors hash
#
# in: reference to the "diaxdi_NAME_diaginf" object, where errors hash is stored
# in: message to be stored as an error
# in: debug information to this message, usually the name of the reporting function
#---------------------------------------------------------------------------------------------------
sub PushError
{
    my $self    = shift;
    my $tiInfo  = shift;
    my $ref     = shift;
    my $str     = shift;
    my $debug   = shift;

    if(!defined $debug) {$debug = q{};}

    push @{$ref->{CURRENT_ERROR_AP}}, {
        'message'  =>  $str,
        'debug'    =>  $debug
    };
    $ref->{ERRORS}->{errors}->{$ref->{CURRENT_ELEMENT}} = {
        'error'     =>  $ref->{CURRENT_ERROR_AP},
        'fileref'   =>  $ref->{IN_ROOT_HP}->{FileRef},
        'module'    =>  $ref->{IN_ROOT_HP}->{Module},
        'ti'        =>  $tiInfo,
        'element'   =>  $ref->{CURRENT_ELEMENT},
    };
}



#---------------------------------------------------------------------------------------------------
# PushWarn
#
# Put found warning into the warnings hash
#
# in: reference to the "diaxdi_NAME_diaginf" object, where errors hash is stored
# in: message to be stored as an warnings
# in: debug information to this message, usually the name of the reporting function
#---------------------------------------------------------------------------------------------------
sub PushWarn
{
    my $self    = shift;
    my $tiInfo  = shift;
    my $ref     = shift;
    my $str     = shift;
    my $debug   = shift;

    if(!defined $debug) {$debug = q{};}

    push @{$ref->{CURRENT_WARN_AP}}, {
        'message'  =>  $str,
        'debug'    =>  $debug
    };

    $ref->{ERRORS}->{warnings}->{$ref->{CURRENT_ELEMENT}} = {
        'warning'   =>  $ref->{CURRENT_WARN_AP},
        'fileref'   =>  $ref->{IN_ROOT_HP}->{FileRef},
        'module'    =>  $ref->{IN_ROOT_HP}->{Module},
        'ti'        =>  $tiInfo,
        'element'   =>  $ref->{CURRENT_ELEMENT},
    };
}

#---------------------------------------------------------------------------------------------------
# IsMissing
#
# Check if the supplied tag exists in the supplied hash or its contents are missing. Report
# found tags.
#
# in: reference to the "diaxdi_NAME_diaginf" object, where errors hash is stored
# in: reference to hash to be checked
# in: element (tag) to be checked in the supplied hash
# in: debug information to this message, usually the name of the reporting function
#---------------------------------------------------------------------------------------------------
sub IsMissing
{
    my $self    = shift;
    my $ref     = shift;
    my $hash_hp = shift;
    my $element = shift;
    my $debug   = shift;

    my $in_file = q{};
   
    if($element =~ /NAME/ and defined $hash_hp->{FileRef})
    {
        $in_file = " in \"" . $hash_hp->{FileRef} . "\"";
    }

    if(!defined $hash_hp->{$element})
    {
        $self->PushError("DIAXDI_ELM_MISS", $ref, "$element is missing$in_file", $debug);
    }

    if(!defined $hash_hp->{$element}) {return;}

    if($hash_hp->{$element} =~ /ARRAY/) {return;}

    if(defined $hash_hp->{$element} and $hash_hp->{$element}->{content} eq q{})
    {
        $self->PushError("DIAXDI_ELM_MISS", $ref, "$element content is missing$in_file", $debug);
    }

    return;
}

sub getContent
{
  my $self = shift;
  my $href = shift;
  my $tag = shift;

  if(!exists $href->{$tag} or !exists $href->{$tag}->{content} or $href->{$tag}->{content} eq q{})
  {
    return undef;
  }

  return $href->{$tag}->{content};
}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

__END__

# POD Documentation
