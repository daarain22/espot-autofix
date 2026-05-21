#! /usr/bin/perl -w
#
########################################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2013. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
########################################################################################################################
#

package rba_IoExtFscDcdc_Library;

use conf_process;
use strict;
use warnings;
use Data::Dumper;


########################################################################################################################
#
# CfgSetItfFctHelper
#
# This routine is a helper function for the merge of the configuration set interface functions.
#
# \param   [0]  pointer to database
#          [1]  index of current configuration set
#
########################################################################################################################
sub CfgSetItfFctHelper
{
  my $loDb_ph    = $_[0];
  my $loCfgIdx_s = $_[1];

  # determine the strucutre of the current config set
  my @tmpBasicMasterUnits_a = ();
  foreach my $loUnitIdx_s (sort {$a <=> $b} keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}})
  {
    # we only add BASIC/MASTER to the hash
    if ('SLAVE' ne $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode})
    {
      push @tmpBasicMasterUnits_a, $loUnitIdx_s;
    }
  }
  return (BasicMasterUnits => \@tmpBasicMasterUnits_a, ItfParameter => $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{ParameterList});
}

########################################################################################################################
#
# ParameterItfHelper
#
# This routine is a helper function for the merge of the parameter interface functions.
#
# \param   [0]  pointer to database
#          [1]  index of current configuration set
#          [2]  index of current unit
#          [3]  pointer to global parameter hash
#
########################################################################################################################
sub ParameterItfHelper
{
  my $loDb_ph            = $_[0];
  my $loCfgIdx_s         = $_[1];
  my $loUnitIdx_s        = $_[2];

  my %parameterItf_h = ();
  foreach my $locParameter_s (sort { $loDb_ph->{PARAM}{$b}{InitBuf} cmp $loDb_ph->{PARAM}{$a}{InitBuf} ||
                                     $loDb_ph->{PARAM}{$b}{Category} cmp $loDb_ph->{PARAM}{$a}{Category}} keys %{$loDb_ph->{PARAM}})
  {
    if ((!exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s} || !defined $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}) ||
        ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} eq 'SLAVE')
       )
    {
      $parameterItf_h{$locParameter_s} = "xFctPtrTblNOK";
    }
    elsif (exists $loDb_ph->{PARAM}{$locParameter_s}{Internal} && $loDb_ph->{PARAM}{$locParameter_s}{Internal} eq "true")
    {
      if ($locParameter_s eq "DIAG")
      {
        $parameterItf_h{$locParameter_s} = "xFctPtrTblDiag";
      }
      elsif ($loDb_ph->{PARAM}{$locParameter_s}{Category} eq "config")
      {
        $parameterItf_h{$locParameter_s} = "xFctPtrTblConst";
      }
      else
      {
        $parameterItf_h{$locParameter_s} = "xFctPtrTblNOK";
      }
    }
    elsif ( ($loDb_ph->{PARAM}{$locParameter_s}{Category} eq "variable") and (defined $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$locParameter_s}))
    {
      $parameterItf_h{$locParameter_s} = "xFctPtrTblVar";
    }
    elsif ( ($loDb_ph->{PARAM}{$locParameter_s}{Category} eq "constant") and (defined $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$locParameter_s}))
    {
      $parameterItf_h{$locParameter_s} = "xFctPtrTblConst";
    }
    else
    {
      $parameterItf_h{$locParameter_s} = "xFctPtrTblNOK";
    }
  }

  return \%parameterItf_h;
}

########################################################################################################################
#
# CfgSetParameterItfHelper
#
# This routine is a helper function for the merge of the logical config set interface functions.
#
# \param   [0]  index of logical configuration set interface function
#          [1]  pointer to logical configuration set interface function
#          [2]  pointer to global parameter hash
#
########################################################################################################################
sub CfgSetParameterItfHelper
{
  my $loDb_ph             = $_[0];
  my $loCfgSetItfFctIdx_s = $_[1];
  my $loCfgSetItfFct_ph   = $_[2];

  my %parameterItf_h = ();
  foreach my $locParameter_s (sort { $loDb_ph->{PARAM}{$b}{InitBuf} cmp $loDb_ph->{PARAM}{$a}{InitBuf} ||
                                     $loDb_ph->{PARAM}{$b}{Category} cmp $loDb_ph->{PARAM}{$a}{Category}} keys %{$loDb_ph->{PARAM}})
  {
    if (exists $loCfgSetItfFct_ph->{ItfFct}{ItfParameter}{$locParameter_s} and
        $loCfgSetItfFct_ph->{ItfFct}{ItfParameter}{$locParameter_s} eq $locParameter_s
       )
    {
      if ((exists $loDb_ph->{PARAM}{$locParameter_s}{Internal} && $loDb_ph->{PARAM}{$locParameter_s}{Internal} eq "true"))
      {
        if ($locParameter_s eq "DIAG")
        {
          $parameterItf_h{$locParameter_s} = "LC".$loCfgSetItfFctIdx_s."_xFctPtrTblDiag";
        }
        elsif ($loDb_ph->{PARAM}{$locParameter_s}{Category} eq "config")
        {
          $parameterItf_h{$locParameter_s} = "LC".$loCfgSetItfFctIdx_s."_xFctPtrTblConst";
        }
        else
        {
          $parameterItf_h{$locParameter_s} = "xFctPtrTblNOK";
        }
      }
      elsif ( $loDb_ph->{PARAM}{$locParameter_s}{Category} eq "variable")
      {
        $parameterItf_h{$locParameter_s} = "LC".$loCfgSetItfFctIdx_s."_xFctPtrTblVar";
      }
      elsif ( $loDb_ph->{PARAM}{$locParameter_s}{Category} eq "constant")
      {
        $parameterItf_h{$locParameter_s} = "LC".$loCfgSetItfFctIdx_s."_xFctPtrTblConst";
      }
    }
    else
    {
      $parameterItf_h{$locParameter_s} = "xFctPtrTblNOK";
    }
  }

  return \%parameterItf_h;
}

########################################################################################################################
#
# MergeFctPtrTables
#
# This routine merges the elements for the function pointer tables. This is done for ressource optimization.
#
# \param   [0]  pointer to database
#          [1]  pointer to global parameter hash
#
########################################################################################################################
sub MergeFctPtrTables
{
  my $loDb_ph  = $_[0];

  foreach my $loCfgIdx_s (sort {$a <=> $b} keys %{$loDb_ph->{CfgSets}})
  {
    # For each config set the strucutre is checked. A configset is identical regarding the interface functions
    # if the device types, indices and parameter are matching. Possible types are BASIC/MASTER or SLAVE.

    my $found_s = 0; # variable to track if the strucutre of configset is already inside the configset interface function hash
    my $loLogCfgSetItfFct_s = -1;

    # check if configset strucuture is already inside configset interface function hash
    foreach my $loCfgSetItfFct_ph (@{$loDb_ph->{FctPtrTbl}{CfgSetItfFct}})
    {
      $loLogCfgSetItfFct_s++;
      my %tmpCfgItf_h = CfgSetItfFctHelper($loDb_ph, $loCfgIdx_s);

      # compare the current config set to the already exisiting configuration sets
      if(Compare(\%tmpCfgItf_h, $loCfgSetItfFct_ph->{ItfFct}))
      {
        # current config set structure already inside configset interface function hash
        $found_s = 1;
        $loCfgSetItfFct_ph->{Comment} .= "C".$loCfgIdx_s.", ";
        last;
      }
    }

    if ($found_s == 0)
    {
      # structure not in configset interface function hash
      my %tmpCfgItf_h = CfgSetItfFctHelper($loDb_ph, $loCfgIdx_s);

      # add structure to configset interface function hash
      push @{$loDb_ph->{FctPtrTbl}{CfgSetItfFct}}, {(
        ItfFct => \%tmpCfgItf_h,
        Comment => "C".$loCfgIdx_s.", ",
      )};
      $loLogCfgSetItfFct_s++;
    }
    # Backreference from configuration set to logical cluster
    $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{backRefCfgSetItfFct} = $loLogCfgSetItfFct_s;

    # generation of parameter function pointer tables
    foreach my $loUnitIdx_s (0..$loDb_ph->{maxAllUnit})
    {
      my $found_s = 0; # variable to track if parameter function pointer table already exists
      my $loLogParameter_s = -1;
      # We store the logical clusters in a global structure which we use to
      # compare with the actual signal cluster
      foreach my $loTmpParam_ph (@{$loDb_ph->{FctPtrTbl}{ParameterItf}})
      {
        $loLogParameter_s++;
        my $parameterItf_ph = ParameterItfHelper($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);

        if(Compare($parameterItf_ph, $loTmpParam_ph->{Parameter}))
        {
          # Cluster with same signal configuration already exists
          $found_s = 1;
          $loTmpParam_ph->{Comment} .= "C".$loCfgIdx_s."_D".$loUnitIdx_s.", ";
          last;
        }
      }

      if ($found_s == 0)
      {
        # Signal configuration is new, therefore add it to the array of logical clusters
        my $parameterItf_ph = ParameterItfHelper($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);

        push @{$loDb_ph->{FctPtrTbl}{ParameterItf}}, {(
          Parameter => $parameterItf_ph,
          Comment  => "C".$loCfgIdx_s."_D".$loUnitIdx_s.", ",
        )};
        $loLogParameter_s++;
      }
      # Backreference from configuration set / device to logical cluster
      $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{backRefParamSet} = $loLogParameter_s;
    }
  }

  my $loCfgSetItfFctIdx_s = 0;
  foreach my $loCfgSetItfFct_ph (@{$loDb_ph->{FctPtrTbl}{CfgSetItfFct}})
  {
    my $found_s = 0;
    my $loLogParameter_s = -1;
    # We store the logical clusters in a global structure which we use to
    # compare with the actual signal cluster
    foreach my $loTmpParam_ph (@{$loDb_ph->{FctPtrTbl}{ParameterItf}})
    {
      $loLogParameter_s++;
      my $parameterItf_ph = CfgSetParameterItfHelper($loDb_ph, $loCfgSetItfFctIdx_s, $loCfgSetItfFct_ph);

      if(Compare($parameterItf_ph, $loTmpParam_ph->{Parameter}))
      {
        # Cluster with same signal configuration already exists
        $found_s = 1;
        $loTmpParam_ph->{Comment} .= "LC".$loCfgSetItfFctIdx_s.", ";
        last;
      }
    }

    if ($found_s == 0)
    {
      # Signal configuration is new, therefore add it to the array of logical clusters
      my $parameterItf_ph = CfgSetParameterItfHelper($loDb_ph, $loCfgSetItfFctIdx_s, $loCfgSetItfFct_ph);

      push @{$loDb_ph->{FctPtrTbl}{ParameterItf}}, {(
        Parameter => $parameterItf_ph,
        Comment  => "LC".$loCfgSetItfFctIdx_s.", ",
      )};
      $loLogParameter_s++;
    }
      # Backreference from configuration set / device to logical cluster
    $loDb_ph->{FctPtrTbl}{CfgSetItfFct}[$loCfgSetItfFctIdx_s]{backRefParamSet} = $loLogParameter_s;
    $loCfgSetItfFctIdx_s++;
  }
}

########################################################################################################################
#
# MergeSignals
#
# This routine merges the parameter configuration for all signals. Two signals are identical if all constant parameters,
# the initial values of all variable parameters and all callbacks are identical. This is done for ressource optimization.
#
# \param   [0]  pointer to database
#          [1]  pointer to global parameter hash
#
########################################################################################################################
sub MergeSignals
{
  my $loDb_ph  = $_[0];

  foreach my $loCfgIdx_s (sort {$a <=> $b} keys %{$loDb_ph->{CfgSets}})
  {
    my $loLogSigCfgCnt_s = 0;
    foreach my $loUnitIdx_s (sort {$a <=> $b} keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}})
    {
      # Merge signal clusters into logical clusters to reduce ressource consumption
      if (exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter})
      {
        my $loParam_ph = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter};

        my $found_s = 0;
        my $loLogSignal_s = -1;
        # We store the logical clusters in a global structure which we use to
        # compare with the actual signal cluster
        foreach my $loTmpParam_ph (@{$loDb_ph->{Parameter}})
        {
          $loLogSignal_s++;
          if(Compare($loParam_ph, $loTmpParam_ph->{Signals}))
          {
            # Cluster with same signal configuration already exists
            $found_s = 1;
            $loTmpParam_ph->{Comment} .= "C".$loCfgIdx_s."_D".$loUnitIdx_s.", ";
            last;
          }
        }

        if ($found_s == 0)
        {
          # Signal configuration is new, therefore add it to the array of logical clusters
          push @{$loDb_ph->{Parameter}}, {(
            Signals => $loParam_ph,
            Comment  => "C".$loCfgIdx_s."_D".$loUnitIdx_s.", ",
          )};
          $loLogSignal_s++;
          $loLogSigCfgCnt_s++;
        }
        # Backreference from configuration set / device to logical cluster
        $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{backRefSignalSet} = $loLogSignal_s;
      }
    }
  }
}

####################################################################################################
#
# Compare
#
# Compares two given objects. It follows references which must be of the same type. Two references
# are considered as equal if the contents of the referred objects are the same.
# Supported references types are HASH, ARRAY, SCALAR and REF
#
# \param   $_[0] Reference to first object
# \param   $_[1] Reference to second object
#
# \return  [0] Result of comparision (0: different content / 1: same content)
#
####################################################################################################
sub Compare
{
    my $obj1 = $_[0];       # Reference to first object
    my $obj2 = $_[1];       # Reference to second object

    my $result = 1;         # Result of merge
    my $ref1 = ref $obj1;   # Type of first reference
    my $ref2 = ref $obj2;   # Type of second reference

    if(!$ref1 && !$ref2)
    {
        # Both are scalars
        if(defined($obj1) && (defined $obj2))
        {
            # Both are defined
            if($obj1 ne $obj2)
            {
                # ERROR: Different content
                $result = 0;
            }
        }
        elsif(defined($obj1) || defined($obj2))
        {
            # ERROR: One value is defined, whereas the other isn't
            $result = 0;
        }
        # Else: Both are undefined => OK
    }
    elsif($ref1 ne $ref2)
    {
        # Not the same reference type
        if(!defined($obj1))
        {
            $obj1 = 'UNDEF';
        }
        elsif(!defined($obj2))
        {
            $obj2 = 'UNDEF';
        }
        $result = 0;
    }
    # Both are references of same type
    elsif($obj1 == $obj2)
    {
        # Exactly the same reference
    }
    elsif($ref1 eq 'SCALAR' || $ref1 eq 'REF')
    {
        # Reference to scalar or to another reference => recursively compare the referred objects
        $result = Compare(${$obj1}, ${$obj2});
        if(!$result)
        {
            # ERROR: Referred objects are different => prepend referencing arrow '->' to error text
        }
    }
    elsif($ref1 eq 'ARRAY')
    {
        # Compare arrays

        if($#{$obj1} == $#{$obj2})
        {
            # Arrays have the same number of elements

            # Loop through all elements of the arrays
            my $i = 0;
            foreach my $elem1 (@{$obj1})
            {
                # Recursively compare the elements with the same index
                $result = Compare($elem1, $obj2->[$i]);
                if(!$result)
                {
                    # ERROR: Array elements are different => prepend index of failing element '->[x]'
                    last;
                }
                $i++;
            }
        }
        else
        {
            # ERROR: Different number of elements
            $result = 0;
        }
    }
    elsif($ref1 eq 'HASH')
    {
        # Compare hashes

        my @keys1 = keys(%{$obj1});     # List of all keys of first hash
        my @keys2 = keys(%{$obj2});     # List of all keys of second hash

        if(scalar(@keys1) == scalar(@keys2))
        {
            # Same number of keys

            # Loop through all keys of first hash
            foreach my $key (@keys1)
            {
                if(!exists($obj2->{$key}))
                {
                    $result = 0;
                    last;
                }
                # Recursively compare the values with the same key
                $result = Compare($obj1->{$key}, $obj2->{$key});
                if(!$result)
                {
                    # ERROR: Hash values are different => prepend name of failing key '->{x}'
                    last;
                }
            }
        }
        else
        {
            # ERROR: Different number of keys
            $result = 0;
        }
    }

    # Return result of comparison and error text
    return $result;
}

########################################################################################################################
#
# requireLibs
#
# This routine requires necessary artefacts from other modules.
#
########################################################################################################################
sub requireLibs
{
  # get artefacts as defined in BAMF
  my @xGetArtefacts_a = conf_process::GetArtefacts();
  # search for perl libraries in list of artefacts
  foreach my $artefact_s (@xGetArtefacts_a)
  {
    if ( $artefact_s =~ m/rba_IoExtFscSrv_Library\.pm/ )
    {
      # -> multiple requires are not a problem if the require is done with the exact same path
      #    (else a redeclaration warning comes up, this may be caused by exchanging a "\" by "/" in the path)
      # -> multiple requires happen if all build actions with this require command are executed on the same
      #    Perl server, this is the typical scenario for a BCT build
      # -> using the same path is ensured as the require *.pm is always done with the path provided
      #    by conf_process::GetArtefacts()
      require($artefact_s);
    }
  }
}

########################################################################################################################
#
# DumpLocalHash
#
# This routine creates a dump of any hash (referenced by pointer $hashToDump)
# and writes it to the file with name $DumpFile.
#
# \param   [0]  dump-file
#          [1]  hash to dump
#
########################################################################################################################
sub DumpLocalHash
{
  # formal parameters
  my $DumpFile = $_[0];          # file to generate
  my $hashToDump = $_[1];

  # local parameters
  my $dumper;
  my $dump;
  my $openMode = ">"; #write to an empty file

  open (DUMP, $openMode . $DumpFile) or ErrorMsg("# Can't create dump file ".$DumpFile);
  $dumper = Data::Dumper->new([\%{$hashToDump}], ["*Var"]);
  $dumper->Sortkeys(1);
  $dumper->Indent(3);
  $dump = $dumper->Dump;
  print DUMP $dump;
  close DUMP;
}

########################################################################################################################
#
# DumpLocalString
#
# This routine creates a dump of any hash (referenced by pointer $hashToDump)
# and writes it to the file with name $DumpFile.
#
# \param   [0]  dump-file
#          [1]  string to dump
#
########################################################################################################################
sub DumpLocalString
{
  # formal parameters
  my $DumpFile = $_[0];          # file to generate
  my $string = $_[1];

  # local parameters
  my $dump;
  my $openMode = ">"; #write to an empty file

  open (DUMP, $openMode . $DumpFile) or ErrorMsg("# Can´t create dump file ".$DumpFile);
  print DUMP $string;
  close DUMP;
}

########################################################################################################################
#
# AlignText
#
# This routine creates a dump of any hash (referenced by pointer $hashToDump)
# and writes it to the file with name $DumpFile.
#
# \param   [0]  Total length of characters before aligned text
#          [1]  Text in front of alignment spaces
#          [2]  Text in after of alignment spaces
#
########################################################################################################################
sub AlignText
{
  # formal parameters
  my $numChar_s = $_[0];
  my $textBefore_s = $_[1];
  my $textAfter_s = $_[2];
  my $correction_s = $_[3];

  return $textBefore_s . ' ' x ($numChar_s - length($textBefore_s)).$textAfter_s;
}

########################################################################################################################
#
# Report
#
# This routine writes to the global report hash
#
# \param   [0]  Pointer to global report hash
#          [1]  Section to append text
#          [2]  Text
#
########################################################################################################################
sub Report
{
  # formal parameters
  my $loReport_ph = $_[0];
  my $loSection_s = $_[1];
  my $loText_s    = $_[2];
  my $loIntend_s  = $_[3];

  # if section is empty new line will be added only after first report entry
  if ((defined $loReport_ph->{$loSection_s}) && ($loReport_ph->{$loSection_s} ne ""))
  {
    if (defined $loIntend_s)
    {
      $loReport_ph->{$loSection_s} .= "\n"."| "x$loIntend_s.$loText_s;
    }
    else
    {
      $loReport_ph->{$loSection_s} .= "\n| ".$loText_s;
    }
  }
  else
  { # section empty
    if (defined $loIntend_s)
    {
      $loReport_ph->{$loSection_s}  = "| "x$loIntend_s.$loText_s;
    }
    else
    {
      $loReport_ph->{$loSection_s}  = "| ".$loText_s;
    }
  }
}

########################################################################################################################
#
# ReportCfgSet
#
# This routine writes a configuation set formated to the global report hash
#
# \param   [0]  Pointer to global database
#          [1]  Pointer to global report hash
#          [2]  Number of configuration set
#
########################################################################################################################
sub ReportCfgSet
{
  # formal parameters
  my $loDb_ph = $_[0];
  my $loReport_ph   = $_[1];
  my $loCfgIdx_s    = $_[2];

  # print configuration set header
  my $loNumUnit = $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{maxUnit} + 1;
  Report($loReport_ph, "PBCFG_R", "+----------------------------------------------------------------------------------------------------------");
  Report($loReport_ph, "PBCFG_R", "| Postbuild variant $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name}(Internal index: $loCfgIdx_s)");
  Report($loReport_ph, "PBCFG_R", "+----------------------------------------------------------------------------------------------------------");
  Report($loReport_ph, "PBCFG_R", "| Number of units: ".$loNumUnit);
  Report($loReport_ph, "PBCFG_R", "+----------------------------------------------------------------------------------------------------------");

  # print unit specific configuration information
  foreach my $loUnitIdx_s (sort {$a <=> $b} keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}})
  {
    Report($loReport_ph, "PBCFG_R", "| +--------------------------------------------------------------------------------------------------------");
    Report($loReport_ph, "PBCFG_R", "| | Unit $loUnitIdx_s");
    Report($loReport_ph, "PBCFG_R", "| +--------------------------------------------------------------------------------------------------------");
    Report($loReport_ph, "PBCFG_R", "| | Device, channel, sequencer: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{DevChSeq});
    Report($loReport_ph, "PBCFG_R", "| | Low side fet: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{LsFet});
    Report($loReport_ph, "PBCFG_R", "| | Sense input: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Sense});
    Report($loReport_ph, "PBCFG_R", "| | Enable pin: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{EnaPin});
    Report($loReport_ph, "PBCFG_R", "| | Mode: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode});
    Report($loReport_ph, "PBCFG_R", "| +--------------------------------------------------------------------------------------------------------");

    # print parameters for basic or master units
    if (exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter})
    {
      foreach my $loPara_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}})
      {
        Report($loReport_ph, "PBCFG_R", "| | ".$loPara_s);
        Report($loReport_ph, "PBCFG_R", "| | Physical value: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$loPara_s}{PhyVal});
        Report($loReport_ph, "PBCFG_R", "| | Category: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$loPara_s}{Category});
        Report($loReport_ph, "PBCFG_R", "| | Callback function: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$loPara_s}{Callback});
        Report($loReport_ph, "PBCFG_R", "| | Callback header file: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$loPara_s}{File});
        Report($loReport_ph, "PBCFG_R", "| +--------------------------------------------------------------------------------------------------------");
      }
    }

    # print parameters for slave units
    if (exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{ParameterSlave})
    {
      foreach my $loPara_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{ParameterSlave}})
      {
        Report($loReport_ph, "PBCFG_R", "| | ".$loPara_s);
        Report($loReport_ph, "PBCFG_R", "| | Physical value: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{ParameterSlave}{$loPara_s}{PhyVal});
        Report($loReport_ph, "PBCFG_R", "| | Category: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{ParameterSlave}{$loPara_s}{Category});
        Report($loReport_ph, "PBCFG_R", "| | Callback function: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{ParameterSlave}{$loPara_s}{Callback});
        Report($loReport_ph, "PBCFG_R", "| | Callback header file: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{ParameterSlave}{$loPara_s}{File});
        Report($loReport_ph, "PBCFG_R", "| +--------------------------------------------------------------------------------------------------------");
      }
    }

    # print current comperator configuration section
    if (exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp})
    {
      Report($loReport_ph, "PBCFG_R", "| | Current comparator");
      Report($loReport_ph, "PBCFG_R", "| | Filter time (ns): ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{TIME}{PhyVal});
      Report($loReport_ph, "PBCFG_R", "| | Filter type: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{TYPE}{PhyVal});
      Report($loReport_ph, "PBCFG_R", "| | Gain: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{GAIN}{PhyVal});
      Report($loReport_ph, "PBCFG_R", "| | Resistance (mOhm): ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{SHUNT}{PhyVal});
      Report($loReport_ph, "PBCFG_R", "| +--------------------------------------------------------------------------------------------------------");
    }

    # print interrupt configuration section
    foreach my $loInterrupt_s (keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}})
    {
      if ((defined $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}{$loInterrupt_s}{Func}) &&
          (defined $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}{$loInterrupt_s}{File})
         )
      {
        Report($loReport_ph, "PBCFG_R", "| | Interrupt configuration for $loInterrupt_s");
        Report($loReport_ph, "PBCFG_R", "| | Callback function: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}{$loInterrupt_s}{Func});
        Report($loReport_ph, "PBCFG_R", "| | Callback header file: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}{$loInterrupt_s}{File});
        Report($loReport_ph, "PBCFG_R", "| +--------------------------------------------------------------------------------------------------------");
      }
    }
    Report($loReport_ph, "PBCFG_R", "|");
  }
}

########################################################################################################################
#
# ReportPushInfo
#
# This routine writes the forwarded information to the global report hash
#
# \param   [0]  Pointer to global database
#          [1]  Pointer to global report hash
#          [2]  Number of configuration set
#
########################################################################################################################
sub ReportPushInfo
{
  # formal parameters
  my $loDb_ph = $_[0];
  my $loReport_ph   = $_[1];
  my $loCfgIdx_s    = $_[2];

  # print configset header
  Report($loReport_ph, "FWD_R", "+----------------------------------------------------------------------------------------------------------");
  Report($loReport_ph, "FWD_R", "| Postbuild variant $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name}(Internal index: $loCfgIdx_s)");
  Report($loReport_ph, "FWD_R", "+----------------------------------------------------------------------------------------------------------");
  Report($loReport_ph, "FWD_R", "| Module: $loDb_ph->{COMP_CC}");
  Report($loReport_ph, "FWD_R", "+----------------------------------------------------------------------------------------------------------");

  # forward information is printed using the ReportHelper function which recursivly goes through the hash with forward information.
  my $startLevel_s = 0;
  Report($loReport_ph, "FWD_R", ReportHelper($loDb_ph->{Fwd2Srv}[$loCfgIdx_s], \$startLevel_s), 0);

}


########################################################################################################################
#
# ReportHelper
#
# This routine is a helper function which is recursively called.
# The forwarded information is processed for report generation.
#
# \param   [0]  Pointer to forward information
#          [1]  Current nesting level
#
# \return  Report string
#
########################################################################################################################
sub ReportHelper
{
  my $input_p = shift;
  my $level_ps = shift;
  my $report_s = '';
  $$level_ps++;

  if (ref($input_p) eq "ARRAY")
  {
    # array elements are split by a horizontal line
    my $split_s = '-' x (104-($$level_ps*2));
    my $simpleType_s = 0;
    foreach my $arrayEl_p (0..$#{$input_p})
    {
      # each array element is one level below therefore we call the ReportHelper function for the array element
      $report_s .= ReportHelper($input_p->[$arrayEl_p], $level_ps);
      if (ref($input_p->[$arrayEl_p]) eq "HASH" and exists $input_p->[$arrayEl_p]{content})
      {
        # add horizontal line after each 'simple/scalar' element
        $report_s .= '| ' x $$level_ps."+".$split_s."\n" if ($#{$input_p} != 0);
        $simpleType_s = 1;
      }
    }
    # add horizontal line after all array elements (array/hash type)
    $report_s .= '| ' x $$level_ps."| +--".$split_s."\n" if ($simpleType_s == 0);
  }
  elsif (ref($input_p) eq "HASH")
  {
    # hash elements contain special keys which are handled in a different way, therefore formating is hashkey dependent.
    # sort order is important as we want the content of the __KEY element to be the first report element.
    foreach my $hashKey_s (sort {($b =~ m/__KEY$/) cmp ($a =~ m/__KEY$/) || $a cmp $b} keys %{$input_p})
    {
      my $split_s = '-' x (104-($$level_ps*2));

      # basic type: just print the content
      if ($hashKey_s eq 'content')
      {
        my $loContent_s = $input_p->{$hashKey_s};
        my $replace_s = '| ' x $$level_ps;
        $loContent_s =~ s/\n/\n$replace_s/g;
        $report_s .= '| ' x $$level_ps.$loContent_s."\n";
      }
      # __KEY: this value is printed as a headline
      elsif (($hashKey_s =~ m/__KEY$/))
      {
        $report_s .= '| ' x $$level_ps."+----".$split_s."\n";
        $report_s .= '| ' x $$level_ps."| $input_p->{$hashKey_s}{content} ($hashKey_s)\n";
        $report_s .= '| ' x $$level_ps."+----".$split_s."\n";
      }
      # keys of type FileRef and Module are not printed
      elsif (($hashKey_s eq 'FileRef') or ($hashKey_s eq 'Module'))
      {

      }
      # if content of a hashkey is a reference to a 'content' hash the hash key and its content is printed.
      # For multiline content a special itendation handling is done
      elsif ((ref($input_p->{$hashKey_s}) eq "HASH") and (exists ($input_p->{$hashKey_s}{content})))
      {
        my $loContent_s = $input_p->{$hashKey_s}{content};
        my $replace_s = '| ' x $$level_ps."| ";
        $loContent_s =~ s/\n/\n$replace_s/g;
        $report_s .= '| ' x $$level_ps."| $hashKey_s: $loContent_s\n";
      }
      # no basic element therefore we either have a array or hash on the next level.
      else
      {
        $report_s .= '| ' x $$level_ps."| +--".$split_s."\n";
        $report_s .= '| ' x $$level_ps."| | $hashKey_s\n";
        $report_s .= '| ' x $$level_ps."| +--".$split_s."\n";
        $report_s .= ReportHelper($input_p->{$hashKey_s}, $level_ps);
        $report_s .= '| ' x $$level_ps."| +--".$split_s."\n";
      }
    }
  }

  $$level_ps--;
  return $report_s;
}

########################################################################################################################
#
# uCodeDefines
#
# This routine formats a microcode define and returns it.
#
# \param   [0]  name of define
#          [1]  value of define
#
########################################################################################################################
sub uCodeDefines
{
  my $loDefineName_s  = $_[0];
  my $loContent_s = $_[1];

  my $loDefine_s;
  if ($loContent_s =~ m/^[0-9]+$/)
  {
    $loDefine_s = sprintf ("#define     %-26s %s;\n",$loDefineName_s.'_HI', $loContent_s >> 8);
    $loDefine_s .= sprintf ("#define     %-26s %s;\n",$loDefineName_s.'_LO', $loContent_s & 0xFF);
  }
  else
  {
    $loDefine_s = sprintf ("#define     %-26s %s;\n",$loDefineName_s, $loContent_s);
  }

  return $loDefine_s;
}

########################################################################################################################
#
# Description
#
# This routine formats a desciption for forwarding.
#
# \param   [0]  name of define
#          [1]  value of define
#
########################################################################################################################
sub Description
{
  my $loUnitIdx_s_s  = $_[0];
  my $loContent_s    = $_[1];
  return sprintf ("[DCDC%s] %s",$loUnitIdx_s_s, $loContent_s);
}

########################################################################################################################
#
# ErrMsg
#
# This routine writes a error message and terminates the script.
#
# \param   [0]  Configuration set index (optional), if not used undef has to be provided
#          [1]  Unit index (optional), if not used undef has to be provided
#          [2..n]  Error description
#
########################################################################################################################
sub ErrMsg
{
  my $loCfgIdx_s    = shift;
  my $loUnitIdx_s_s = shift;
  my @loErrorInfo_a = @_;

  # header of error message
  my $loErrorMsg_s = "# ERROR (rba_IoExtFscDcdc_EcucProc.pm)\n".
                     "# \n";

  # add specific error information which is provided as array.
  # each array element generates a new line.
  foreach my $loErrorInfo_s (@loErrorInfo_a)
  {
    $loErrorMsg_s .= "# ".$loErrorInfo_s."\n";
  }

  # add configuration set information if provided
  if (defined $loCfgIdx_s)
  {
    $loErrorMsg_s .= "# \n".
                     "# CfgSetIdx: ".$loCfgIdx_s."\n";
  }

  # add unit information if provided
  if (defined $loUnitIdx_s_s)
  {
    $loErrorMsg_s .= "# \n".
                     "# DCDC-Unit: ".$loUnitIdx_s_s."\n";
  }

  $loErrorMsg_s   .= "# \n";

  conf_process::Exit($loErrorMsg_s);
}

#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
  return(1);
}

