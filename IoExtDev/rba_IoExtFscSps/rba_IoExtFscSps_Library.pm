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
package rba_IoExtFscSps_Library;

# Exporter provides an easy way for exporting functions
# everything in @EXPORT will be exported by default to the importers namespace
# everything in @EXPORT_OK must be requested explicitly
# %EXPORT_TAGS can define sets of exports that can be selected via a key
use base qw(Exporter);
use Data::Dumper;

# export some basic functions by default
our @EXPORT =
qw
(
  pushConf
  exitError
  getContainers
  getEcuContent
  getEcuValue
  checkUnique
  getObj
  getObjList
  getKeyList
);


our @EXPORT_OK   = ();                              # Currently nothing exported only on request
our %EXPORT_TAGS = (ALL => [@EXPORT, @EXPORT_OK]);  # provide standard tag to import everything

use strict;
use warnings;



########################################################################################################################
#
# pushConf
#
# push configuration data
#
#
# \param   [0]  Error message
#
########################################################################################################################
sub pushConf
{
    my $pushSRC_s  = $_[0];
    my $pushDST_pa = $_[1];
    my $hash_ph    = $_[2];
    my $def_s      = $_[3];
    my $Dir_s      = $_[4];

    my $pushfile_s = $Dir_s.'rba_IoExtFscSps_Push.txt';
    my $dumper;

    open (DUMP, ">>" . $pushfile_s) or conf_process::Exit("Cannot create ".$pushfile_s);
    $dumper = Data::Dumper->new([\%{$hash_ph}], ["*Var"]);
    $dumper->Sortkeys(1);
    $dumper->Indent(3);

    print DUMP "#"."*" x (150)."\n";
    print DUMP "#SRC :".$pushSRC_s."\n";
    print DUMP "#DST :".join(",",@{$pushDST_pa})."\n";
    print DUMP "#DEF :".$def_s."\n";
    print DUMP "#DAT :\n".$dumper->Dump;
    close DUMP;

    conf_process::Push($pushSRC_s, $pushDST_pa, $hash_ph, $def_s );
}

########################################################################################################################
#
# exitError
#
# Break configuration processing and print an error message
#
#
# \param   [0]  Error message
#
########################################################################################################################
sub exitError
{
    my $string_s = $_[0];
    conf_process::Exit("ERROR:\n\n".$string_s."\n\n");
}


########################################################################################################################
#
# getEcuContent
#
# Extract a single ecu value from a perl hash coming from BCT
#
#
# \param   [0]  Ecuc values
#          [1]  Key name
#          [2]  Tag mandatory or not (1|0)
#
########################################################################################################################
sub getEcuValue
{
    my $ecuc_ph   = $_[0];
    my $key_s     = $_[1];
    my $default_s = $_[2];

    my $retVal_s;

    if( exists( $ecuc_ph->{$key_s} ) )
    {
        $retVal_s = $ecuc_ph->{$key_s};
    }
    elsif( defined $default_s )
    {
        # key is not available but it is an optional tag -> return the default value
        $retVal_s = $default_s ;
    }
    else
    {
        exitError("getEcuValue: Mandatory param ".$key_s." is not defined.");
    }

    return($retVal_s);
}


########################################################################################################################
#
# getEcuContent
#
# Extract a single ecu content from a perl hash coming from BCT
#
# e.g.:    hash{
#                'tag1name' => {
#                                'content' => 'tag2value'
#                              },
#                'tag2name' => {
#                                'content' => 'tag2value'
#                              }
#              }
#
# \param   [0]  hashptr   -  pointer to hash
#          [1]  hash key  -  selected key of this hash
#          [2]  default   -  default value for optional tag ( used if the tag is not defined )
#
########################################################################################################################
sub getEcuContent
{
    my $ecuc_ph   = $_[0];
    my $key_s     = $_[1];
    my $default_s = $_[2];

    my $retVal_s;

    if( defined( $ecuc_ph->{$key_s} ) )
    {
        # key is available ->  return the configured value
        $retVal_s = $ecuc_ph->{$key_s}->{content};
    }
    elsif( defined $default_s )
    {
        # key is not available but it is an optional tag -> return the default value
        $retVal_s = $default_s ;
    }
    else
    {
        exitError("getEcuContent : Mandatory configuration tag ".$key_s." is not defined.");
    }

    return($retVal_s);
}


########################################################################################################################
#
# getContainers
#
# Extract a container from BCT.
# Also sort the incoming data, this safes a lot of sorts in the rest of the code.
#
# \param   [0]  Ecuc values
#          [1]  Container name
#          [2]  Container mandatory or not (1|0)
#
########################################################################################################################
sub getContainers
{
    my $ecucValues_ph = $_[0];
    my $ctrName_s     = $_[1];
    my $mandatory_s   = $_[2];

    my @result_a = ();
    if( defined( $ecucValues_ph->{$ctrName_s} ) )
    {
        if( ref($ecucValues_ph->{$ctrName_s}) =~ m/ARRAY/i )
        {
            @result_a = @{ $ecucValues_ph->{$ctrName_s} };

            # sort the array if the elements hold a key element
            my $key = $ctrName_s."__KEY";
            if( exists $result_a[0]->{$key} )
            {
                @result_a = sort(
                                  { getEcuContent($a, $key ) cmp getEcuContent($b, $key ) }
                                  @result_a
                                );
            }
        }
        else
        {
            push(@result_a, $ecucValues_ph->{$ctrName_s}); # Make sure always an array is returned
        }
    }
    elsif($mandatory_s)
    {
        exitError("getContainers : Mandatory container '$ctrName_s' is not defined.");
    }
    else
    {
        # Nothing to do
    }

    return(@result_a);
}


########################################################################################################################
#
# getKeyList
#
# return list of unique values
#        which are is selected by the given key
#
# \param   [0]    pointer to array of objects
#          [1]    name of the key
#
########################################################################################################################
sub getKeyList
{
    my ( $lst_pa, $tag_s )  = @_;
    my $getTag_s = "get".$tag_s;
    my @Key_a;
    my %tmp_h;

    # loop over the list of objects
    foreach my $obj_ph ( @{$lst_pa } )
    {
        if(defined $obj_ph->$getTag_s )
        {
            $tmp_h{ $obj_ph->$getTag_s }++;
        }
    }

    #unify the list
    foreach my $key_s ( sort keys %tmp_h )
    {
        push ( @Key_a , $key_s );
    }

    return (@Key_a);
}


########################################################################################################################
#
# getObjList
#
# return list of objects of a given object list
#        which fit to a given key value
#
# \param   [0]    pointer to array of objects
#          [1]    name of the key
#          [2]    optional value
#
########################################################################################################################
sub getObjList
{
    my ($lst_pa, $key_s, $val_s)  = @_;
    my $getKey_s = "get".$key_s;
    my @Obj_a;

    # loop over the list of objects
    foreach my $obj_ph ( @{$lst_pa } )
    {
        #check if the value also should be checked
        if (defined $val_s)
        {
            if (   (defined $obj_ph->$getKey_s  )
                && ($obj_ph->$getKey_s eq $val_s)
               )
            {
                push ( @Obj_a , $obj_ph  );
            }
        }
        else
        {
            #no value check
            push ( @Obj_a , $obj_ph  );
        }
    }

    return (@Obj_a);
}


########################################################################################################################
#
# getObj
#
########################################################################################################################
sub getObj
{
    my ($lst_pa, $key_s, $val_s, $errTxt)  = @_;

    unless ( defined $lst_pa )  { exitError (" GetObj input data error \n".
                                             " first parameter which should hold the array pointer is undefined\n".
                                             "-----------------------------------------------------------------\n".
                                             " list : ".$lst_pa."\n".
                                             " key  : ".$key_s. "\n".
                                             " val  : ".$val_s. "\n".
                                             " info : ".$errTxt."\n"
                                            )
                                }

    my @Obj_a = getObjList( $lst_pa, $key_s, $val_s );

    if ( 1 < scalar @Obj_a) { exitError (" GetObj data error      \n".
                                         " more then one object found in the given list with the given key and the given value \n".
                                         " Number of found objects :".(scalar @Obj_a)."\n".
                                         "-----------------------------------------------------------------\n".
                                         " list : ".$lst_pa."\n".
                                         " key  : ".$key_s. "\n".
                                         " val  : ".$val_s. "\n".
                                         " info : ".$errTxt."\n"
                                        )
                            }

    return ( $Obj_a[0] );
}


########################################################################################################################
#
# checkUnique
#
# check if a array of hashes against the unique usage of a values
# key element can be selected out of the keys of a hash element
# keys are read via there getter function
#
# \param   [0]  key which should hold uique values
#          [1]  array of hash objects which should be checked
#          [2]  additinal erro info from caller
#
########################################################################################################################
sub checkUnique
{
    my $Key_s       =   $_[0];
    my @array_a     = @{$_[1]};  # reference to array of hash which hold this vale
    my $more_info_s =   $_[2];

    $more_info_s .= "\n\n";

    my $getKey_s   = "get".$Key_s;
    my @multiple_a = ();

    my %tmp_h;
    foreach my $obj_s ( @array_a )
    {
        unless ( defined $obj_s->$getKey_s )
        {
            exitError( "checkUnique : element to check ".$Key_s." is not defined             \n".
                       "---------------------------------------------------------------------\n".
                       $more_info_s
                     );
        }
        $tmp_h{ $obj_s->$getKey_s }++;
    }

    # remove the DUMMY elements
    if ( exists( $tmp_h{DUMMY} ) )
    {
        delete $tmp_h{DUMMY};
    }

    # unify the values
    foreach my $key_s ( keys %tmp_h )
    {
        if ($tmp_h{$key_s} > 1 )
        {
            push ( @multiple_a , $key_s );
        }
    }

    if ( 0 != scalar @multiple_a )
    {
        foreach my $multi_s ( @multiple_a )
        {
            $more_info_s .= "    ".$multi_s." is used more then once\n";
        }

        exitError( "checkUnique : ".$Key_s." content is not unique                       \n".
                   "---------------------------------------------------------------------\n".
                   "detail info :                                                        \n".
                   $more_info_s
                 );
    }
}


########################################################################################################################
{
  1;
}
