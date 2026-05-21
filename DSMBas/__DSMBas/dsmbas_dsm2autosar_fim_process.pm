#!/tools/perl/5004/bin/perl  -w
#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#    __   __   ___  __
#   /_ / /  / /__  /    /__/
#  /__/ /__/ __ / /__  /  /
#
#  C O R E
#
####################################################################################################



package dsmbas_dsm2autosar_fim_process;
require Exporter;

@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);

use strict;

#global variables
my $gen_dumps_target;   # directory for dumps
my $gen_headers_target; # directory for C-Header-Files
my $errMsg_s = "";      # store all error messages and print them togehter at end of execution
my $genPaVaStTarget;    # Directory for PaVaSt files.

my %FIM_h;              # hash for the dsm2autosar Fim information
my %XDI_h;              # hash to push information to DSM_XDI module
my %inhMtrx_h;          # hash for Fim inhibit matrix transformed to FId view, FId is key
my %fimEventSum_h;      # hash for Fim summarized event information, sumEvent is key

my @bswFidSymbols=();    # array of bsw fids to generate symbol identifiers

# ASAP2 function names pending for SW feature generation.
my %asap2Functions = ();

################################################################################
# data for input checks

my %checkElementName_h = (
                          'DFC'   => {
                                      'PREFIX' => 'DFC_'
                                     },
                          'DFP'   => {
                                      'PREFIX' => 'DFP_'
                                     },
                          'DSQ'   => {
                                      'PREFIX' => 'DSQ_'
                                     },
                          'FID'   => {
                                      'PREFIX' => 'FI[D|d]_'
                                     },
                          'DTR'   => {
                                      'PREFIX' => 'DTR_'
                                     },
                          'DTRG'  => {
                                      'PREFIX' => 'DTRG_'
                                     }
                         );

my %fimInhLimit_h = (
                    'FIM_LAST_FAILED'       => 'Def50_Deb100',
                    'FIM_NOT_TESTED'        => 'NotTested',
                    'FIM_TESTED'            => 'Tested',
                    'FIM_TESTED_AND_FAILED' => 'Def50_Deb100_Tst',
                     );

####################################################################################################
# WhoAmI
####################################################################################################
sub WhoAmI
{
    return "FiM";
}

####################################################################################################
# Register (called by conf_process)
####################################################################################################
sub Register
{
    my $target_path_arr = $_[1];


    &conf_process::Log("\n# start " . &WhoAmI() . " configuration script!\n");

    $gen_headers_target    = $$target_path_arr[1];
    $gen_dumps_target = $$target_path_arr[7];
    $genPaVaStTarget  = $$target_path_arr[14];

    #
    # Push intentions are obsolete in MDG1 because BCT reads the required info from the BAMF file
    #

}

####################################################################################################
# SetGlobals method (called by conf_process)
####################################################################################################
sub SetGlobals
{
}

####################################################################################################
# Forward method (called by conf_process)
####################################################################################################
sub Forward
{

    &conf_process::Log("\n# begin forward phase for " . &WhoAmI() . "\n");

    #copy all DEM related infos
    $FIM_h{FiM} = &conf_process::Pop("FiM"); # the data to pop is specified by AR

    #add FIM to DSM hash if at least one AUTOSAR Fim file exists
    if (defined $FIM_h{FiM})
    {
        #full Fim hash will be pushed later
    }
    else
    {
        # no further processing needed
        return;
    }

    #remove all leading and trailing whitespaces in the hash
    &TrimHash($FIM_h{FiM});

    #######################################################
    # do plausibility checks on AUTOSAR configuration level
    # e.g. consistency:
    # FimMaxTotalLinks > FimMaxSummaryLinks

    #####################################################################################
    # push complete Fim configuration to DSM, DSM will check versus MEDC17 configuration
    # BCT does not allow push of unspecified data, maybe check here vs MEDC17 config
    # &conf_process::Push( &WhoAmI(), ["DSM", "Fim"], $FIM_h{Fim});

    # Is more than one FiMConfigSet configured?
    if (safeExists(\%FIM_h, ['FiM', 'FiMConfigSet']) &&
        1 < scalar(@{$FIM_h{FiM}->{FiMConfigSet}}))
    {
        # Yes, collect FiMConfigSet names.
        my @fimConfigSets = ();
        my $buffer = '';

        foreach my $fimConfigSet (@{$FIM_h{FiM}->{FiMConfigSet}})
        {
            push @fimConfigSets,
                $fimConfigSet->{FiMConfigSet__KEY}->{content};
        }

        $buffer = join(', ', @fimConfigSets);
        $buffer =~ s/, (\w+)$/ and $1/;

        # Emit an ULF warning that only first FiMConfigSet
        # will be processed.
        Warning('DSM_Gen_FeatureNotSupported', "FiMConfigSets $buffer are " .
                "configured; only FiMConfigSet $fimConfigSets[0] will be " .
                "processed", '', '');
    }

    ###################################################
    # process Fim InhibitMatrix configuration
    &TransformInhibitMatrix;
    ###################################################
    # push AUTOSAR EventSummary as VDFC elements to XDI
    &ConvertFimEventSummary2VDFC;
    ###################################################
    # push AUTOSAR FIDs as FID elements to XDI
    &ConvertFimFid2DSMFid;



    #only for testing
    #open (DUMPFILE, ">". "c:\\temp\\debug.dump") or conf_process::Exit("Can´t create dumper file dfp.dump");
    #print "\n\n\n!!!Test file generation activated!!!\n\n\n";
    #my $dumper = Data::Dumper->new([\%fimEventSum_h], ['*'.'printHash']);
    #$dumper->Sortkeys(1);
    #$dumper->Indent(3);
    #my $dump_s = $dumper->Dump;
    #print DUMPFILE $dump_s;
    #close DUMPFILE;



    # create the dump file of the FIM-Hash
    &conf_process::CreateDumpFile("$gen_dumps_target/parse.txt_fim", &WhoAmI());

    # exit in case of errors
    if ($errMsg_s ne "")
    {
        &conf_process::Exit("Errors in FiM :\n" . $errMsg_s);
    }
}

####################################################################################################
# generate method (called by conf_process)
####################################################################################################
sub Generate
{
    &conf_process::Log("\n# begin generate phase for " . &WhoAmI() . "\n");

    &generateBswFidHeader();

    # Generate ShiftView PaVaSt file.
    generateShiftViewPaVaSt();
}

####################################################################################################
# local functions
####################################################################################################

sub Trim
{
    my $i = $_[0];

    $i =~ s/^\s+//; # leading whitespaces deleted
    $i =~ s/\s+$//; # trailing whitespaces deleted
    return $i;
}

#remove all leading and trailing whitespaces in the input hash
#scalar values are only expected in the form 'content' => 'scalar value'
sub TrimHash
{
    #remove all leading and trailing whitespaces in the array
    sub TrimArray
    {
        my $array_pa = $_[0];

        foreach my $element_p (@$array_pa)
        {
            if (ref($element_p) eq 'HASH')
            {
                &TrimHash($element_p);
            }
            elsif (ref($element_p) eq 'ARRAY')
            {
                &TrimArray($element_p);
            }
            else
            {
                #scalar => is not possible in input hash
            }
        }
    }

    my $hash_ph = $_[0];

    foreach my $key_s (keys %$hash_ph)
    {
        if (ref($hash_ph->{$key_s}) eq 'HASH')
        {
            &TrimHash($hash_ph->{$key_s});
        }
        elsif (ref($hash_ph->{$key_s}) eq 'ARRAY')
        {
            &TrimArray($hash_ph->{$key_s});
        }
        else
        {
            #scalar => Trim
            $hash_ph->{$key_s} = &Trim($hash_ph->{$key_s});
        }
    }
}

# stores the error messages
# EXIT will be performed at end of forward phase
sub Error
{
    my $id_s     = $_[0];
    my $msg_s    = $_[1];
    my $file_s   = $_[2];
    my $module_s = $_[3];

    my $err_s = &dsmbas_xdi_ulf_process::Log('FATAL',$id_s, $msg_s, &WhoAmI(), $file_s, $module_s);

    # for error handling at end of forward phase
    $errMsg_s .= $err_s;
}

# stores the warning messages
sub Warning
{
    my $id_s     = $_[0];
    my $msg_s    = $_[1];
    my $file_s   = $_[2];
    my $module_s = $_[3];

    &dsmbas_xdi_ulf_process::Log('WARN',$id_s, $msg_s, &WhoAmI(), $file_s, $module_s);
}

# stores the info messages
sub Info
{
    my $id_s     = $_[0];
    my $msg_s    = $_[1];
    my $file_s   = $_[2];
    my $module_s = $_[3];

    &dsmbas_xdi_ulf_process::Log('INFO',$id_s, $msg_s, &WhoAmI(), $file_s, $module_s);
}

# dereference an configuration reference to another AUTOSAR element
# usually AUTOSAR references are full qualified pathes like /AUTOSAR/DemRefConfig/DemConfigSet/Monitoring_05
# at DGS we reference just by main, so only the last element (here Monitoring_05) is required
sub DeRefArElement
{
    my $idRef_s     = $_[0];
    my $id_s = $idRef_s;

       if ($id_s =~ m/\/(\w+)$/)
       {
        $id_s = $1;
    }

    return $id_s;
}



################################################################################################
# converting functions
################################################################################################
# push rather to XDI hash than to DSM hash in order to get all XDI checks

# create FId based view on inhibit matrix from Fim
sub TransformInhibitMatrix
{
    %inhMtrx_h =();

       # there are multiple FiMConfigSet in an array element, but we process only the first one (as CDG Dem)
       # loop over all FiMConfigSets is also possible
    if (safeExists(\%FIM_h, ['FiM', 'FiMConfigSet']) &&
        (exists $FIM_h{FiM}->{FiMConfigSet}[0]) &&
        (exists $FIM_h{FiM}->{FiMConfigSet}[0]->{FiMInhibitionConfiguration}))
    {
        foreach my $curPtr_ph (@{$FIM_h{FiM}->{FiMConfigSet}[0]->{FiMInhibitionConfiguration}})
        {
            my $inhFimFidName_s = "";
            my $inhEventName_s = "";
            my @inhEvent_a = ();
            my $inhMsk_s = "";

            if (&ExistsRequiredTag($curPtr_ph,'FiMInhFunctionIdRef',$curPtr_ph->{FiMInhFunctionIdRef__KEY}->{content},$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $inhFimFidName_s = $curPtr_ph->{FiMInhFunctionIdRef}->{content};
                $inhFimFidName_s = &DeRefArElement($inhFimFidName_s);
            }

            if (&ExistsRequiredTag($curPtr_ph,'FiMInhInhibitionMask',$curPtr_ph->{FiMInhInhibitionMask__KEY}->{content},$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $inhMsk_s = $curPtr_ph->{FiMInhInhibitionMask}->{content};
            }

            if (&ExistsRequiredTag($curPtr_ph,'FiMInhEventId',$curPtr_ph->{FiMInhEventId__KEY}->{content},$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                # default value for debugging
                $inhEventName_s = $curPtr_ph->{FiMInhEventId}->{FiMInhEventId__KEY}->{content};

                # the event is either a demEvent or a SumEvent
                if (safeExists($curPtr_ph, ['FiMInhEventId', 'FiMInhRefChoice', 'FiMInhChoiceDemRef', 'FiMInhEventRef']))
                {
                    $inhEventName_s =     $curPtr_ph->{FiMInhEventId}->{FiMInhRefChoice}->{FiMInhChoiceDemRef}->{FiMInhEventRef}->{content};
                    # reduce the full qualified path like /AUTOSAR/DemRefConfig/DemConfigSet/Monitoring_03
                    $inhEventName_s = &DeRefArElement($inhEventName_s);
                    push (@inhEvent_a , $inhEventName_s);
                }
                elsif (safeExists($curPtr_ph, ['FiMInhEventId', 'FiMInhRefChoice', 'FiMInhChoiceSumRef', 'FiMInhSumRef']))

                {
                    # by AUTOSAR paramdef here could be an array of FiMInhSumRef, so multiple inhEvents --> multiple inhibit relations
                    foreach my $curPtrArray_ph (@{$curPtr_ph->{FiMInhEventId}->{FiMInhRefChoice}->{FiMInhChoiceSumRef}->{FiMInhSumRef}})
                    {
                        $inhEventName_s =     $curPtrArray_ph->{content};
                        # reduce the full qualified path like /AUTOSAR/DemRefConfig/DemConfigSet/Monitoring_03
                        $inhEventName_s = &DeRefArElement($inhEventName_s);
                        push (@inhEvent_a , $inhEventName_s);
                    }
                }
            }

            foreach my $inhibitEvent (@inhEvent_a)
            {
                my %singleFidInhibit_h =(
                    'inhEvent'  => $inhibitEvent,
                    'inhMsk'    => $inhMsk_s
                );
                 # add single inhibit relation to all inhibit relations of FID
                push (@{$inhMtrx_h{$inhFimFidName_s}}, \%singleFidInhibit_h);
            }
        }
    }
}


sub TransformInhibitMask
{
    my $input_s       = $_[0]; # AUTOSAR Fim inhibit mask

    return $fimInhLimit_h{$input_s};
}


sub ConvertFimEventSummary2VDFC
{
    my %VDFC_h = ();
    my $fileRef_s ="";
    my $module_s  ="";

    %fimEventSum_h =();

    # Currently we parse only FiMEventSummary elements and we create a VDFC out of FiMEventSummary/FiMOutputSumEventRef.
    # We do not check the FiMOutputSumEventRef against the referred FiMSummaryEventId elements
    if (safeExists(\%FIM_h, ['FiM', 'FiMConfigSet']) &&
        (exists $FIM_h{FiM}->{FiMConfigSet}[0]) &&
        (exists $FIM_h{FiM}->{FiMConfigSet}[0]->{FiMEventSummary}))
    {
        # create data hash with sumEvent as key
        foreach my $curPtr_ph (@{$FIM_h{FiM}->{FiMConfigSet}[0]->{FiMEventSummary}})
        {
            my $sumEventName_s = "";

            if (&ExistsRequiredTag($curPtr_ph,'FiMOutputSumEventRef',$curPtr_ph->{FiMOutputSumEventRef__KEY}->{content},$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                # FiMOutputSumEventRef points to a /FimSummaryEventId/FiMSummaryEventId__KEY with full qualified path like AUTOSAR/FiM/FiMConfigSet_0/sum1
                # the FiMSummaryEventId/FiMSummaryEventId__KEY is also referenced at FiMInhibitionConfiguration/FiMInhEventId/FiMInhRefChoice/FiMInhChoiceSumRef/FiMInhSumRef/
                # so it is ok to use it as name for VDFC.
                $sumEventName_s = $curPtr_ph->{FiMOutputSumEventRef}->{content};
                $sumEventName_s = &DeRefArElement($sumEventName_s);
            }

            # FiMInputSumEventRef is an array element
            foreach my $curPtrLoopB_ph (@{$curPtr_ph->{FiMInputSumEventRef}})
            {
                my $contributorEventName_s = $curPtrLoopB_ph->{content};

                # $contributorEventName_s is a full qualified path like /AUTOSAR/DemRefConfig/DemConfigSet/Monitoring_05
                $contributorEventName_s = &DeRefArElement($contributorEventName_s);

                push @{$fimEventSum_h{$sumEventName_s}}, $contributorEventName_s;

            }

            # this is only correct as long as all splinter elements are from the same file
            if ($fileRef_s eq "")
            {
                $fileRef_s = $curPtr_ph->{FileRef};
            }
            if ($module_s eq "")
            {
                $module_s = $curPtr_ph->{Module};
            }
        }

        # process all sumEvents
        foreach my $sumEvent_s (keys %fimEventSum_h)
        {
            my %singleVDFC_h = ();

            $singleVDFC_h{DSM_XDI_VDFC_NAME}->{content} = dsmbas_dsm2autosar_dem_process::EventName2DfcName($sumEvent_s);

            foreach my $contributor_s (@{$fimEventSum_h{$sumEvent_s}})
            {
                my %contributor_h = (
                    'content' => dsmbas_dsm2autosar_dem_process::EventName2DfcName($contributor_s),
                );
                push @{$singleVDFC_h{DSM_XDI_VDFC_CONTRIBUTOR}}, \%contributor_h;
            }
            $singleVDFC_h{FileRef} = $fileRef_s;
            $singleVDFC_h{Module} = $module_s;

            # add single VDFC
            push @{$VDFC_h{DSM_XDI}->{DSM_XDI_VDFC}}, \%singleVDFC_h;
        }

        # push the converted VDFC information to the DSM_XDI module
        &conf_process::Push( &WhoAmI(), ["DSM_XDI", "DSM_XDI_VDFC"], \@{$VDFC_h{DSM_XDI}->{DSM_XDI_VDFC}});
    }
}


sub ConvertFimFid2DSMFid
{
    if (safeExists(\%FIM_h, ['FiM', 'FiMConfigSet']) &&
        (exists $FIM_h{FiM}->{FiMConfigSet}[0]) &&
        (exists $FIM_h{FiM}->{FiMConfigSet}[0]->{FiMFID}))
    {
        foreach my $curPtr_ph (@{$FIM_h{FiM}->{FiMConfigSet}[0]->{FiMFID}})
        {
            my %FID_h = ();
            my $fimFidName_s = "";
            my $fidName_s = "";

            # DSM_XDI_FID_NAME
            if (&ExistsRequiredTag($curPtr_ph,'FiMFID__KEY',$fimFidName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $fimFidName_s = $curPtr_ph->{FiMFID__KEY}->{content};
                $fidName_s = &FimFidName2DsmFidName($fimFidName_s);
                $FID_h{DSM_XDI_FID_NAME}->{content} = $fidName_s;
            }

            # DSM_XDI_FID_PROVIDING_DFC, fix to empty
            # required field, might be missing due to system constants => no error when missing
            my %singleProvidingDfc_h = (
                'content' => ''
            );
            my @providingDfc_a = (\%singleProvidingDfc_h);
            $FID_h{DSM_XDI_FID_PROVIDING_DFC} = \@providingDfc_a;


            # DSM_XDI_FID_INHIBITED_BY_DFC, one element foreach inhibit relation
            if (safeExists(\%inhMtrx_h, [$fimFidName_s]))
            {
                my @fidInhibits_a = ();

                foreach my $inh_ph (@{$inhMtrx_h{$fimFidName_s}})
                {
                    my $element_s = "";
                    my $inhLim_s = "";
                    my $inhCat_s = "";

                    $element_s = $inh_ph->{inhEvent};
                    $element_s = dsmbas_dsm2autosar_dem_process::EventName2DfcName($element_s);
                    $inhLim_s  = &TransformInhibitMask($inh_ph->{inhMsk});
                    $inhCat_s  = 'ENFORCED';

                    my %singleInhibitByDfc_h = (
                        'DSM_XDI_FID_INHIBITED_BY_DFC_NAME' =>
                        {
                            'content' => $element_s
                        },
                        'DSM_XDI_FID_INHIBITED_BY_DFC_LIMIT' =>
                        {
                            'content' => $inhLim_s

                        },
                        'DSM_XDI_FID_INHIBITED_BY_DFC_CATEGORY' =>
                        {
                            'content' => $inhCat_s
                        }
                    );

                    push @fidInhibits_a, \%singleInhibitByDfc_h;
                }
                $FID_h{DSM_XDI_FID_INHIBITED_BY_DFC} = \@fidInhibits_a;
            }


            # DSM_XDI_FID_DECENTRAL_VAL set to 'no'
            $FID_h{DSM_XDI_FID_DECENTRAL_VAL}->{content} = 'no';

            # DSM_XDI_FID_SCHED_MODE set to 'INHIBIT_ONLY'
            $FID_h{DSM_XDI_FID_SCHED_MODE}->{content} = 'INHIBIT_ONLY';


            # DSM_XDI_FID_IUMPR\DSM_XDI_FID_IUMPR_VARIANT set to 'NoIUMPR'
            # IUMPR is not configured in Dem314
            # required field, might be missing due to system constants => no error when missing
            my %iumpr_h = (
                'DSM_XDI_FID_IUMPR_VARIANT' =>
                    {
                        'content' => 'NoIUMPR',
                    },
            );
            $FID_h{DSM_XDI_FID_IUMPR} = \%iumpr_h;

            # copy FileRef and Module
            $FID_h{FileRef} = $curPtr_ph->{FileRef};
            $FID_h{Module} = $curPtr_ph->{Module};

            # Is ShiftView enabled for this FiM FId?
            if (!isEmpty($curPtr_ph, ['FiMShiftView', 'content']))
            {
                # Yes.
                my $shiftView = ($curPtr_ph->{FiMShiftView}->{content});

                # Use ShiftView value as module name.
                $FID_h{Module} = $shiftView;

                # Set a marker that a SW feature needs to be generated for
                # this ASAP2 function.
                $asap2Functions{$shiftView} = 1;
            }

            # add FID
            push @{$XDI_h{DSM_XDI}->{DSM_XDI_FID}}, \%FID_h;

            my %fidSymbol = (
                                'fimFidName' => $fimFidName_s,
                                'dgsFidName' => $fidName_s
                                );
            push @bswFidSymbols, \%fidSymbol;
        }

        # push the converted FID information to the DSM_XDI module
        &conf_process::Push( &WhoAmI(), ["DSM_XDI", "DSM_XDI_FID"], \@{$XDI_h{DSM_XDI}->{DSM_XDI_FID}});
    }
}

# create valid XDI FId name
sub FimFidName2DsmFidName
{
    my $input_s       = $_[0]; # AUTOSAR event name

    # add prefix "FId_"
    return "FId_".$input_s;
}

sub generateBswFidHeader
{
    my $headerFile =
      "/*********************************************************************************************\n"
    . " *   This is an automatically generated file! D o  n o t   e d i t ! \n"
    . " *   \n"
    . " *   The file is created by the dsm2autosar_fim scripts based on the information given by the\n"
    . " *   ECUC definition files.\n"
    . " *  \n"
    . " *********************************************************************************************/\n\n";

    # Open double-include protection
    $headerFile = $headerFile
      ."#ifndef _FIM_CFG_H\n"
      ."#define _FIM_CFG_H\n\n\n";

    my $arIdPrefix = "FiMConf_FiMFID_";

    foreach my $fidSymbol_ph (@bswFidSymbols)
    {
        my $fimFidName_s    = $fidSymbol_ph->{fimFidName};
        my $dgsFidName_s    = $fidSymbol_ph->{dgsFidName};

        $headerFile = $headerFile
          ."#define $arIdPrefix$fimFidName_s  $arIdPrefix$dgsFidName_s \n"
      # symbolic #define of dgsFidName assumed here must match to output of dsmbas_out_pl.dump -> dsm2autosar_fim_cfg.h
    }


    # Close double-include protection
    $headerFile = $headerFile . "\n#endif\n\n";

    conf_process::GenerateFile($gen_headers_target . "fim_cfg.h",
                                   $headerFile);
}

# Function to generate the PaVaSt file for ShiftView.
sub generateShiftViewPaVaSt
{
    my $header = <<END;
<?xml version="1.0" encoding="ISO-8859-1"?>
<!DOCTYPE MSRSW PUBLIC "-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN" "msrsw_v222_rb17.xml.dtd">
<MSRSW>
  <CATEGORY>PaVaSt</CATEGORY>
  <SW-SYSTEMS>
    <SW-SYSTEM>
      <SHORT-NAME>MEDC17</SHORT-NAME>
      <SW-COMPONENT-SPEC>
        <SW-COMPONENTS>
END
    my $swFeatureTemplate = <<END;
          <SW-FEATURE>
            <SHORT-NAME>%0</SHORT-NAME>
            <CATEGORY>FCT</CATEGORY>
          </SW-FEATURE>
END
    my $footer = <<END;
        </SW-COMPONENTS>
      </SW-COMPONENT-SPEC>
    </SW-SYSTEM>
  </SW-SYSTEMS>
</MSRSW>
END
    my $buffer = $header;
    my $swFeature;

    # Iterate over ASAP2 function names.
    foreach my $asap2Function (sort keys %asap2Functions)
    {
        $swFeature = $swFeatureTemplate;
        $swFeature =~ s/%0/$asap2Function/;

        # Add SW feature to XML tree.
        $buffer .= $swFeature;
    }

    $buffer .= $footer;

    # Write the file.
    conf_process::GenerateFile($genPaVaStTarget .
                               "dsm2autosar_fim_shiftview_pavast.xml",
                               $buffer);
}

################################################################################
# functions to check the input
################################################################################

#check if a required tag exists
sub ExistsRequiredTag
{
    my $data_ph       = $_[0];
    my $tag_s         = $_[1];
    my $elementName_s = $_[2]; # empty string, if name not known
    my $file_s        = $_[3];
    my $module_s      = $_[4];

    if (exists $data_ph->{$tag_s})
    {
        return 1;
    }
    else
    {
        my $msg_s = "Required tag $tag_s missing";
        if ($elementName_s ne "")
        {
            $msg_s .= " in definition of $elementName_s";
        }
        Error('DSM_Gen_ReqTagMis', $msg_s, $file_s, $module_s);
        return 0;
    }
}

# Function to check if given value is empty.
sub isEmpty
{
    my $current = $_[0];
    my @keys = @{$_[1]};

    foreach my $key (@keys)
    {
        if (!exists $current->{$key})
        {
            return 1;
        }

        $current = $current->{$key};
    }

    return $current eq '';
}

# Function to check if key exists in hash, avoiding autovivification.
sub safeExists
{
    my $current = $_[0];
    my @keys = @{$_[1]};

    foreach my $key (@keys)
    {
        if (!exists $current->{$key})
        {
            return 0;
        }

        $current = $current->{$key};
    }

    return 1;
}

# anonymous function
{
  1;
}

