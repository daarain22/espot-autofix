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



package dsmbas_xdd_process;
require Exporter;

@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);


use Getopt::Long;

use strict;
use Data::Dumper;
use File::Spec::Functions;


# local test parameters
my $gen_test_dumps = 0;     # 0 - no dumps; else: generate dumps
my $debug_log_level = 0;    # 0 - no message/print
                            # 1 - print all inserted/pushed elements
                            # 2 - overview of all elements
                            # >2  logging of all actions (debuging)

# only during testing (could be set via test-script)
#$gen_test_dumps = 1;
#$debug_log_level = 3;

my $gen_dumps_target;   # global - directory for dumps
my %XDDHash = ();       # global - root of all xdd Data


my $err_msg = "";       # collect serious faults (make abort with more than one detected fault...)



####################################################################################################
# WhoAmI (called by conf_process?)
####################################################################################################
sub WhoAmI
{
    return "XDD";
}

####################################################################################################
# Register (called by conf_process)
####################################################################################################
sub Register
{
    &conf_process::Log("\n# start " . &WhoAmI() . " configuration script!\n");
    # push intention for DSM
    # merge and transform all elements under {CONF}{XDD}{DSM} to {CONF}{DSM}

    my $target_path_arr = $_[1];
    $gen_dumps_target = $$target_path_arr[7];

    &cond_print( 3, " info XDD: Target directory $gen_dumps_target ");

    #
    # Push intentions are obsolete in MDG1 because BCT reads the required info from the BAMF file
    #
}

####################################################################################################
# Forward method (called by conf_process)
####################################################################################################
sub Forward
{

    &conf_process::Log("\n# begin forward phase for " . WhoAmI() . "\n");

    my $curPtr;
    my $curPtr2;
    my $txt;
    my $i;
    my $ii;
    my $count_elem= 0;
    my $col_list;
    my %locDFPcont;
    my $cur_name;
    my $buffer;
    my $log_msg;

    my $XDDHash;
    my $DFP_expand;         # DFP data can be used to define DFCs


    $XDDHash{XDD} = &conf_process::Pop(&WhoAmI());

    %$XDDHash= ();      # release memory

#
# Start XDD transformation to DSM syntax
#

    # copy all BQ related infos
    $XDDHash{XDD} = &conf_process::Pop(&WhoAmI());

    if ($gen_test_dumps > 0)
    {
        $i = $gen_dumps_target . "xdd_in_data.dmp";
        &cond_print( 3, " info XDD: XDD-Conf-Tree dumped under  $i ");
        $ii = Data::Dumper->new([ $XDDHash{XDD} ], ["XDD_In"]);
        $txt = $ii->Dump;
        &conf_process::GenerateFile( $i, $txt);
    }

    # module and filenames need not to be changed!!
    # only the generated DFCs must get these references/copies?
    # 'Module'  => xxx
    # 'FileRef' => xxx

    my %nativ_DFC = ();

    # *** DFC ***
    #  handle DFC first - all DFCs, which are not declared must be declared via DFP !!
    # handle DSM_DFC with tag <DSM_DFC_ELEMENT_NAME>    (as indication of BQ format)
    if (exists $XDDHash{XDD}->{DSM}->{DSM_DFC})
    {
        #ö print " DFCs werden bearbeitet \n";
        foreach $curPtr (@{$XDDHash{XDD}->{DSM}->{DSM_DFC}})
        {
            $count_elem++;
            #ö print " $count_elem. bearbeiten \n";
            if (exists $$curPtr{DSM_DFC_ELEMENT_NAME})
            {
                # transform DFC Element to regular form
                #ö print "     DFC-Element-Name \n";

                # DSM/DSM_DFC/ELEMENT_NAME::         << DSM_DFC_ELEMENT_NAME
                $cur_name = &trim( $$curPtr{DSM_DFC_ELEMENT_NAME}->{'content'} );
                $$curPtr{ELEMENT_NAME}->{'content'} = $cur_name;
                if ($cur_name eq "")
                {
                    $err_msg .= &dsmbas_xdi_ulf_process::Log('FATAL', 'DSM_Gen_Name', 
                                     "empty DFC-Name",
                                     &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
                }
                else
                {
                    $nativ_DFC{uc($cur_name)} = $cur_name;
                }
                delete $$curPtr{DSM_DFC_ELEMENT_NAME};
                # DSM/DSM_DFC/DESC ::               << DSM_DFC_DESC || DSM_DFC_DESC_ENG
                $txt = "";
                if (exists $$curPtr{DSM_DFC_DESC})
                {
                    #ö print "     DFC-Descr \n";
                    $txt = &trim( $$curPtr{DSM_DFC_DESC}->{'content'} );
                    $$curPtr{DESC_GERMAN}->{'content'} = $txt;
                    delete $$curPtr{DSM_DFC_DESC};
                }
                if (exists $$curPtr{DSM_DFC_DESC_ENG})
                {
                    #ö print "     DFC-Descr(englisch) \n";
                    $i = &trim( $$curPtr{DSM_DFC_DESC_ENG}->{'content'} );
                    $txt = $i unless ($i eq "");
                    $$curPtr{DESC}->{'content'} = $txt;
                    delete $$curPtr{DSM_DFC_DESC_ENG};
                }
                # DSM/DSM_DFC/DSM_DEB_METHOD(string) ::         << DSM_DFC_DEB_METHOD (numeric)
                if (exists $$curPtr{DSM_DFC_DEB_METHOD})
                {
                    #ö print "     DFC-DEB-METHOD\n";
                    $i = int( &trim($$curPtr{DSM_DFC_DEB_METHOD}->{'content'}));
                    $$curPtr{DSM_DEB_METHOD}->{'content'} = &getEncode("DEB_METHOD", $i);
                    delete $$curPtr{DSM_DFC_DEB_METHOD};
                }
                else
                {
                    $$curPtr{DSM_DEB_METHOD}->{'content'} = "";
                }
                # DSM/DSM_DFC/DSM_CAL_PAR::   << DSM_DFC_DEB_PARAM
                if (exists $$curPtr{DSM_DFC_DEB_PARAM})
                {
                    #ö print "     DFC-DSM_CAL_PAR \n";
                    $$curPtr{DSM_CAL_PAR} = $$curPtr{DSM_DFC_DEB_PARAM};
                    delete $$curPtr{DSM_DFC_DEB_PARAM};
                }
                # DSM/DSM_DFC/DSM_ELEMENT_COUNT::   << DSM_DFC_ELEMENT_COUNT
                if (exists $$curPtr{DSM_DFC_ELEMENT_COUNT})
                {
                    #ö print "     DFC-Count \n";
                    $$curPtr{DSM_ELEMENT_COUNT} = $$curPtr{DSM_DFC_ELEMENT_COUNT};
                    delete $$curPtr{DSM_DFC_ELEMENT_COUNT};
                }
                # DSM/DSM_DFC/DSM_ROOT_CAUSE_DFCS::   << DSM_DFC_MASTER +
                # ?? currently ignored ??
                if (exists $$curPtr{DSM_DFC_MASTER})
                {
                    #ö print "     DFC- MASTER ignored \n";
                    delete $$curPtr{DSM_DFC_MASTER};
                }
                # DSM/DSM_DFC/DSM_LOCAL_INHIBIT::   << DSM_DFC_LOC_INHIBIT +
                # ?? content transformation according current "verbal conversion" ??
                if (exists $$curPtr{DSM_DFC_LOC_INHIBIT})
                {
                    #ö print "     DFC-local inhibit \n";
                    $col_list = "";
                    #
                    #  loc Inhibit format ...
                    #
                    foreach $curPtr2 (@{$$curPtr{DSM_DFC_LOC_INHIBIT}})
                    {
                        if ($col_list eq "")
                        {
                            $col_list = &getInhibDFC( $$curPtr2{'content'});
                        }
                        else
                        {
                            $col_list = $col_list . "," . &getInhibDFC( $$curPtr2{'content'});
                        }
                    }
                    $$curPtr{DSM_LOCAL_INHIBIT}->{'content'} =  $col_list;
                    delete $$curPtr{DSM_DFC_LOC_INHIBIT};
                }
                else
                {
                    $$curPtr{DSM_LOCAL_INHIBIT}->{'content'} = "";
                }
                # DSM/DSM_DFC/DSM_REQUESTED_FIDS::   << DSM_DFC_REQ_FID +
                # ?? currently ignored ??
                if (exists $$curPtr{DSM_DFC_REQ_FID})
                {
                    #ö print "     DFC- REQUESTED_FIDs ignored \n";
                    delete $$curPtr{DSM_DFC_REQ_FID};
                }
                # DSM/DSM_DFC/DSM_SAME_TEST_COND::   << DSM_DFC_SIMILAR_COND
                # ?? currently ignored!! ??
                if (exists $$curPtr{DSM_DFC_SIMILAR_COND})
                {
                    #ö print "     DFC- DSM_DFC_SIMILAR_COND  ignored \n";
                    delete $$curPtr{DSM_DFC_SIMILAR_COND};
                }
                # DSM/DSM_DFC/DSM_MIL::   << DSM_DFC_MIL
                if (exists $$curPtr{DSM_DFC_MIL})
                {
                    #ö print "     DFC-MIL \n";
                    $$curPtr{DSM_MIL} = $$curPtr{DSM_DFC_MIL};
                    delete $$curPtr{DSM_DFC_MIL};
                }
                # DSM/DSM_DFC/DSM_SAME_TEST_COND (ungefähr)::   << DSM_DFC_FLCTRIG ?
                if (exists $$curPtr{DSM_DFC_FLCTRIG})
                {
                    #ö print "     DFC-MIL \n";
                    $$curPtr{DSM_SAME_TEST_COND} = $$curPtr{DSM_DFC_FLCTRIG};
                    delete $$curPtr{DSM_DFC_FLCTRIG};
                }
                # DSM/DSM_DFC/- ::   << DSM_DFC_HLCTRIG ?
                # ?? currently ignored!! ??
                if (exists $$curPtr{DSM_DFC_HLCTRIG})
                {
                    #ö print "     DFC- DSM_DFC_HLCTRIG   ignored \n";
                    delete $$curPtr{DSM_DFC_HLCTRIG};
                }
                # DSM/DSM_DFC/DSM_MAXNUM_CYCL_TST ::   << DSM_DFC_DCY_Z
                # ?? currently ignored!! ??
                if (exists $$curPtr{DSM_DFC_DCY_Z})
                {
                    #ö print "     DFC- DSM_DFC_DCY_Z   ignored \n";
                    delete $$curPtr{DSM_DFC_DCY_Z};
                }
                # DSM/DSM_DFC/DSM_ENG_SHUT_OFF::   << DSM_DFC_SHUT_OFF
                if (exists $$curPtr{DSM_DFC_SHUT_OFF})
                {
                    #ö print "     DFC-DSM_DFC_SHUT_OFF \n";
                    $$curPtr{DSM_ENG_SHUT_OFF} = $$curPtr{DSM_DFC_SHUT_OFF};
                    delete $$curPtr{DSM_DFC_SHUT_OFF};
                }
                # DSM/DSM_DFC/DSM_RESET_AT_INIT::   << DSM_DFC_INIT_E0
                if (exists $$curPtr{DSM_DFC_INIT_E0})
                {
                    #ö print "     DFC-DSM_DFC_INIT_E0 \n";
                    $$curPtr{DSM_RESET_AT_INIT} = $$curPtr{DSM_DFC_INIT_E0};
                    delete $$curPtr{DSM_DFC_INIT_E0};
                }
                # DSM/DSM_DFC/DSM_RESET_AT_CANC_AFTERR::   << DSM_DFC_CANC_E0
                if (exists $$curPtr{DSM_DFC_CANC_E0})
                {
                    #ö print "     DFC-DSM_DFC_INIT_E0 \n";
                    $$curPtr{DSM_RESET_AT_CANC_AFTERR} = $$curPtr{DSM_DFC_CANC_E0};
                    delete $$curPtr{DSM_DFC_CANC_E0};
                }
                # DSM/DSM_DFC/- ::   << DSM_DFC_IUMPR_GRP ?
                # ?? currently ignored
                if (exists $$curPtr{DSM_DFC_IUMPR_GRP})
                {
                    #ö print "     DFC- DSM_DFC_IUMPR_GRP   ignored \n";
                    delete $$curPtr{DSM_DFC_IUMPR_GRP};
                }
                # DSM/DSM_DFC/- ::   << DSM_DFC_READY_GRP
                if (exists $$curPtr{DSM_DFC_READY_GRP})
                {
                    #ö print "     DFC- DSM_DFC_READY_GRP   ignored \n";
                    $$curPtr{DSM_READY_GRP} = $$curPtr{DSM_DFC_READY_GRP};
                    delete $$curPtr{DSM_DFC_READY_GRP};
                }
                # DSM/DSM_DFC/DSM_DFC_GRP_REP::   << DSM_DFC_GRP_REP ?      same - no action
            }
            else
            {
                &dsmbas_xdi_ulf_process::Log('WARN', 'DSM_Gen_ReqTagMis',
                    "DSM_DFC without ELEMENT_NAME",
                    &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
            }
        }
    }
    # pushed only after DFC generated via DFP declaration added
    #&conf_process::Push( WhoAmI(), ["DSM", "DSM_DFC"], \@{$XDDHash{XDD}->{DSM}->{DSM_DFC}});


    # *** DFP ***
    #  try to generate/decare all DFC, which are not defined up to now
    # handle DSM_DFP with tag <DSM_DFP_ELEMENT_NAME>    (as indication of BQ format)
    #  push generated DFC information defined by DFP    fif "old DFP" - computed via DFP !!!
    if (exists $XDDHash{XDD}->{DSM}->{DSM_DFP})
    {
        #ö print " DFPs werden bearbeitet \n";
        foreach $curPtr (@{$XDDHash{XDD}->{DSM}->{DSM_DFP}})
        {
            $count_elem++;
            $DFP_expand = 0;
            #ö print " $count_elem. bearbeiten \n";
            if (exists $$curPtr{DSM_DFP_ELEMENT_NAME})
            {
                # transform DFP Element to regular form
                my @locGenDFC = ();
                my @locGenDFCTyp = ();
                %locDFPcont = ();
                #ö print "     DFP-Element-Name \n";

                # DSM/DSM_DFP/ELEMENT_NAME::         << DSM_DFP_ELEMENT_NAME
                $cur_name = &trim( $$curPtr{DSM_DFP_ELEMENT_NAME}->{'content'} );
                if ($cur_name eq "")
                {
                    $err_msg .= &dsmbas_xdi_ulf_process::Log('FATAL', 'DSM_Gen_Name', 
                                    "empty DFP-Name",
                                    &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
                }
                $$curPtr{ELEMENT_NAME}->{'content'} = $cur_name;
                # not deleted - name needed later on for DFC generation
                # DSM/DSM_DFP/DESC ::               << DSM_DFP_DESC || DSM_DFP_DESC_ENG
                $txt = "";
                if (exists $$curPtr{DSM_DFP_DESC})
                {
                    #ö print "     DFP-Descr \n";
                    $txt = &trim( $$curPtr{DSM_DFP_DESC}->{'content'} );
                    $$curPtr{DESC_GERMAN}->{'content'} = $txt;
                    $locDFPcont{DESC_GERMAN} = $txt;
                    delete $$curPtr{DSM_DFP_DESC};
                }
                if (exists $$curPtr{DSM_DFP_DESC_ENG})
                {
                    #ö print "     DFP-Descr(englisch) \n";
                    $i = &trim( $$curPtr{DSM_DFP_DESC_ENG}->{'content'} );
                    $txt = $i unless ($i eq "");
                    $$curPtr{DESC}->{'content'} = $txt;
                    $locDFPcont{DESC} = $txt;
                    delete $$curPtr{DSM_DFP_DESC_ENG};
                }
                # DSM/DSM_DFP/DSM_MAX                 ::         << DSM_DFP_MAX
                $i = "";
                if (exists $$curPtr{DSM_DFP_MAX})
                {
                    #ö print "     DSM_DFP_MAX stored \n";
                    $i = &trim($$curPtr{DSM_DFP_MAX}->{'content'});
                    if ($i ne "")
                    {
                        $$curPtr{DSM_MAX}->{'content'} = $i;
                    }
                    delete $$curPtr{DSM_DFP_MAX};
                }
                push @locGenDFC, $i ;
                push @locGenDFCTyp, 'MAX';
                # DSM/DSM_DFP/DSM_MIN                 ::         << DSM_DFP_MIN
                $i = "";
                if (exists $$curPtr{DSM_DFP_MIN})
                {
                    #ö print "     DSM_DFP_MIN stored \n";
                    $i = &trim($$curPtr{DSM_DFP_MIN}->{'content'});
                    if ($i ne "")
                    {
                        $$curPtr{DSM_MIN}->{'content'} = $i;
                    }
                    delete $$curPtr{DSM_DFP_MIN};
                }
                push @locGenDFC,  $i ;
                push @locGenDFCTyp, 'MIN';
                # DSM/DSM_DFP/DSM_SIG                 ::         << DSM_DFP_SIG
                $i = "";
                if (exists $$curPtr{DSM_DFP_SIG})
                {
                    #ö print "     DSM_DFP_SIG stored \n";
                    $i = &trim($$curPtr{DSM_DFP_SIG}->{'content'});
                    if ($i ne "")
                    {
                        $$curPtr{DSM_SIG}->{'content'} = $i;
                    }
                    delete $$curPtr{DSM_DFP_SIG};
                }
                push @locGenDFC, $i ;
                push @locGenDFCTyp, 'SIG';
                # DSM/DSM_DFP/DSM_NPL                 ::         << DSM_DFP_NPL
                $i = "";
                if (exists $$curPtr{DSM_DFP_NPL})
                {
                    #ö print "     DSM_DFP_NPL stored \n";
                    $i = &trim($$curPtr{DSM_DFP_NPL}->{'content'});
                    if ($i ne "")
                    {
                        $$curPtr{DSM_NPL}->{'content'} = $i;
                    }
                    delete $$curPtr{DSM_DFP_NPL};
                }
                push @locGenDFC,  $i ;
                push @locGenDFCTyp, 'NPL';
                # DSM/DSM_DFP/DSM_DFP_SUM                 ::         << DSM_DFP_SUM
                if (exists $$curPtr{DSM_DFP_SUM})
                {
                    #ö print "     DSM_DFP_SUM stored \n";
                    #nothing to do, because tag structure will be kept
                }

# note: following DFP attributes expanded to DFC;
#       ->{'content'} part inserted at expansion time !!! (difference to DFC treatment)

                # DSM/DSM_DFC/DSM_ROOT_CAUSE_DFCS::       << DSM_DFP_MASTER +
                # ?? currently ignored ??
                if (exists $$curPtr{DSM_DFP_MASTER})
                {
                    #ö print "     DFP- MASTER ignored \n";
                    delete $$curPtr{DSM_DFP_MASTER};
                }
                # DSM/DSM_DFC/DSM_LOCAL_INHIBIT::         << DSM_DFP_LOC_INHIBIT +
                # ?? content transformation according current "verbal conversion" ??
                if (exists $$curPtr{DSM_DFP_LOC_INHIBIT})
                {
                    #ö print "     DFP-local inhibit \n";
                    $col_list = "";
                    foreach $curPtr2 (@{$$curPtr{DSM_DFP_LOC_INHIBIT}})
                    {
                        if ($col_list eq "")
                        {
                            $col_list = &getInhibDFP( $$curPtr2{'content'}, $cur_name, $$curPtr{'FileRef'}, $$curPtr{'Module'});
                        }
                        else
                        {
                            $col_list = $col_list . "," . &getInhibDFP( $$curPtr2{'content'}, $cur_name, $$curPtr{'FileRef'}, $$curPtr{'Module'});
                        }
                    }
                    $locDFPcont{DSM_LOCAL_INHIBIT} = $col_list;
                    delete $$curPtr{DSM_DFP_LOC_INHIBIT};
                }
                else
                {
                    $$curPtr{DSM_LOCAL_INHIBIT} = "";
                }
                # DSM/DSM_DFP/DSM_REQUESTED_FIDS::   << DSM_DFP_REQ_FID +
                # ?? currently ignored ??
                if (exists $$curPtr{DSM_DFP_REQ_FID})
                {
                    #ö print "     DFP- REQUESTED_FIDs ignored \n";
                    delete $$curPtr{DSM_DFP_REQ_FID};
                }
                # DSM/DSM_DFP/DSM_SAME_TEST_COND::   << DSM_DFP_SIMILAR_COND
                # ?? currently ignored!! ??
                if (exists $$curPtr{DSM_DFP_SIMILAR_COND})
                {
                    #ö print "     DFP- DSM_DFP_SIMILAR_COND  ignored \n";
                    delete $$curPtr{DSM_DFP_SIMILAR_COND};
                }
                # DSM/DSM_DFC/DSM_MIL::   << DSM_DFP_MIL
                if (exists $$curPtr{DSM_DFP_MIL})
                {
                    #ö print "     DFP-MIL \n";
                    $DFP_expand = 1;                            # = work around!!
                    $locDFPcont{DSM_MIL} = $$curPtr{DSM_DFP_MIL}->{'content'};
                    delete $$curPtr{DSM_DFP_MIL};
                }
                # DSM/DSM_DFP/DSM_SAME_TEST_COND (ungefähr)::   << DSM_DFP_FLCTRIG ?
                if (exists $$curPtr{DSM_DFP_FLCTRIG})
                {
                    #ö print "     DSM_SAME_TEST_COND - ignored \n";
                    #$locDFPcont{DSM_SAME_TEST_COND} = $$curPtr{DSM_DFP_FLCTRIG}->{'content'};
                    delete $$curPtr{DSM_DFP_FLCTRIG};
                }
                # DSM/DSM_DFP/- ::   << DSM_DFP_HLCTRIG ?
                # ?? currently ignored!! ??
                if (exists $$curPtr{DSM_DFP_HLCTRIG})
                {
                    #ö print "     DFP- DSM_DFP_HLCTRIG   ignored \n";
                    delete $$curPtr{DSM_DFP_HLCTRIG};
                }
                # DSM/DSM_DFP/DSM_MAXNUM_CYCL_TST ::   << DSM_DFP_DCY_Z
                # ?? currently ignored!! ??
                if (exists $$curPtr{DSM_DFP_DCY_Z})
                {
                    #ö print "     DFP- DSM_DFP_DCY_Z   ignored \n";
                    delete $$curPtr{DSM_DFP_DCY_Z};
                }
                # DSM/DSM_DFP/DSM_ENG_SHUT_OFF::   << DSM_DFP_SHUT_OFF
                if (exists $$curPtr{DSM_DFP_SHUT_OFF})
                {
                    #ö print "     DFP-DSM_DFP_SHUT_OFF \n";
                    $locDFPcont{DSM_ENG_SHUT_OFF} = $$curPtr{DSM_DFP_SHUT_OFF}->{'content'};
                    delete $$curPtr{DSM_DFP_SHUT_OFF};
                }
                # DSM/DSM_DFP/DSM_RESET_AT_INIT::   << DSM_DFP_INIT_E0
                if (exists $$curPtr{DSM_DFP_INIT_E0})
                {
                    #ö print "     DFP-DSM_DFP_INIT_E0 \n";
                    $DFP_expand = 1;                            # = work around!!
                    $locDFPcont{DSM_RESET_AT_INIT} = $$curPtr{DSM_DFP_INIT_E0}->{'content'};
                    delete $$curPtr{DSM_DFP_INIT_E0};
                }
                # DSM/DSM_DFP/DSM_RESET_AT_CANC_AFTERR::   << DSM_DFP_CANC_E0
                if (exists $$curPtr{DSM_DFP_CANC_E0})
                {
                    #ö print "     DFP-DSM_DFP_INIT_E0 \n";
                    $locDFPcont{DSM_RESET_AT_CANC_AFTERR} = $$curPtr{DSM_DFP_CANC_E0}->{'content'};
                    delete $$curPtr{DSM_DFP_CANC_E0};
                }
                # DSM/DSM_DFP/- ::   << DSM_DFP_IUMPR_GRP ?
                # ?? currently ignored
                if (exists $$curPtr{DSM_DFP_IUMPR_GRP})
                {
                    #ö print "     DFP- DSM_DFP_IUMPR_GRP   ignored \n";
                    delete $$curPtr{DSM_DFP_IUMPR_GRP};
                }
                # DSM/DSM_DFP/- ::   << DSM_DFP_READY_GRP
                if (exists $$curPtr{DSM_DFP_READY_GRP})
                {
                    #ö print "     DFP- DSM_DFP_READY_GRP   ignored \n";
                    $locDFPcont{DSM_READY_GRP} = $$curPtr{DSM_DFP_READY_GRP}->{'content'};
                    delete $$curPtr{DSM_DFP_READY_GRP};
                }
                # currently no support of DSM_DFP_GRP_REP by VENUS ...

                #hints for the descriptions of the DFCs
                my %hintDescEnglish = (
                                        'MAX' => 'Max error of',
                                        'MIN' => 'Min error of',
                                        'SIG' => 'Signal error of',
                                        'NPL' => 'Not plausible error of'
                                      );
                my %hintDescGerman =  (
                                        'MAX' => 'Max-Fehler des',
                                        'MIN' => 'Min-Fehler des',
                                        'SIG' => 'Signalfehler des',
                                        'NPL' => 'Nicht-Plausibel-Fehler des'
                                      );
                for (my $i = 0; $i < @locGenDFC; $i++)
                {
                    my $dfc = $locGenDFC[$i];
                    my $typ = $locGenDFCTyp[$i];
                    if ( ($dfc ne "") and ($DFP_expand > 0) and not(exists($nativ_DFC{uc($dfc)})) )
                    {
                        my %DFC_gen = ();
                        $DFC_gen{'Module'} = $$curPtr{'Module'};
                        $DFC_gen{'FileRef'} = $$curPtr{'FileRef'};
                        $DFC_gen{'ELEMENT_NAME'}->{'content'} = $dfc;
                        $DFC_gen{'DSM_DEB_METHOD'}->{'content'} = "NATIVE";
                        foreach $ii (keys(%locDFPcont))
                        {
                            if ($ii eq "DESC")
                            {
                                $DFC_gen{$ii}->{'content'} = $hintDescEnglish{$typ} . " " . 
                                               $$curPtr{DSM_DFP_ELEMENT_NAME}->{'content'}. ": " .
                                               $locDFPcont{$ii};
                            }
                            elsif ($ii eq "DESC_GERMAN")
                            {
                                $DFC_gen{$ii}->{'content'} = $hintDescGerman{$typ} . " " . 
                                               $$curPtr{DSM_DFP_ELEMENT_NAME}->{'content'}. ": " .
                                               $locDFPcont{$ii};
                            }
                            else
                            {
                                $DFC_gen{$ii}->{'content'} = $locDFPcont{$ii};
                            }
                        }
                        push @{$XDDHash{XDD}->{DSM}->{DSM_DFC}}, \%DFC_gen;
                    }
                }
                delete $$curPtr{DSM_DFP_ELEMENT_NAME};      # at last
            }
            else
            {
                &dsmbas_xdi_ulf_process::Log('WARN', 'DSM_Gen_ReqTagMis',
                    "DSM_DFP without ELEMENT_NAME",
                    &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
            }
        }
    }
    &conf_process::Push( WhoAmI(), ["DSM", "DSM_DFP"], \@{$XDDHash{XDD}->{DSM}->{DSM_DFP}});
    &conf_process::Push( WhoAmI(), ["DSM", "DSM_DFC"], \@{$XDDHash{XDD}->{DSM}->{DSM_DFC}});


    # handle XDD_DSM_VIRTUAL_DFC
    if (exists $XDDHash{XDD}->{DSM}->{XDD_DSM_VIRTUAL_DFC})
    {
        #ö print " VDFCs werden bearbeitet \n";
        foreach $curPtr (@{$XDDHash{XDD}->{DSM}->{XDD_DSM_VIRTUAL_DFC}})
        {
            $count_elem++;
            #ö print " $count_elem. bearbeiten \n";
            if (exists $$curPtr{XDD_DSM_VIRTUAL_DFC_ELEMENT_NAME})
            {
                # transform VDFC Element to regular form
                #ö print "     VDFC-Element-Name \n";

                # DSM/DSM_VIRTUALDFC/ELEMENT_NAME::         << XDD_DSM_VIRTUAL_DFC_ELEMENT_NAME
                $cur_name = &trim( $$curPtr{XDD_DSM_VIRTUAL_DFC_ELEMENT_NAME}->{'content'} );
                $$curPtr{ELEMENT_NAME}->{'content'} = $cur_name;
                if ($cur_name eq "")
                {
                    $err_msg .= &dsmbas_xdi_ulf_process::Log('FATAL', 'DSM_Gen_Name', 
                                    "empty VirtualDFC-Name",
                                    &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
                }
                delete $$curPtr{XDD_DSM_VIRTUAL_DFC_ELEMENT_NAME};
                # DSM/DSM_VIRTUALDFC/DESC ::               << XDD_DSM_VIRTUAL_DFC_DESC || XDD_DSM_VIRTUAL_DFC_DESC_ENG
                $txt = "";
                if (exists $$curPtr{XDD_DSM_VIRTUAL_DFC_DESC})
                {
                    #ö print "     VDFC-Descr \n";
                    $txt = &trim( $$curPtr{XDD_DSM_VIRTUAL_DFC_DESC}->{'content'} );
                    $$curPtr{DESC_GERMAN}->{'content'} = $txt;
                    delete $$curPtr{XDD_DSM_VIRTUAL_DFC_DESC};
                }
                if (exists $$curPtr{XDD_DSM_VIRTUAL_DFC_DESC_ENG})
                {
                    #ö print "     VDFC-Descr(englisch) \n";
                    $i = &trim( $$curPtr{XDD_DSM_VIRTUAL_DFC_DESC_ENG}->{'content'} );
                    $txt = $i unless ($i eq "");
                    $$curPtr{DESC}->{'content'} = $txt;
                    delete $$curPtr{XDD_DSM_VIRTUAL_DFC_DESC_ENG};
                }
                # DSM/DSM_VIRTUALDFC/DSM_VIRTUALDFC_CONTRIBUTORS::         << XDD_DSM_VIRTUAL_DFC_CONTRIBUTOR*
                if (exists $$curPtr{XDD_DSM_VIRTUAL_DFC_CONTRIBUTOR})
                {
                    #ö print "     DSM_VIRTUALDFC_CONTRIBUTORS\n";
                    foreach my $contributor (@{$$curPtr{XDD_DSM_VIRTUAL_DFC_CONTRIBUTOR}})
                    {
                        if (!exists $$curPtr{DSM_VIRTUALDFC_CONTRIBUTORS})
                        {
                            $$curPtr{DSM_VIRTUALDFC_CONTRIBUTORS}->{DSM_VIRTUALDFC_CONTRIBUTOR} = [];
                        }
                        push @{$$curPtr{DSM_VIRTUALDFC_CONTRIBUTORS}->{DSM_VIRTUALDFC_CONTRIBUTOR}}, $contributor
                    }
                    delete $$curPtr{XDD_DSM_VIRTUAL_DFC_CONTRIBUTOR};
                }

            }
            else
            {
                &dsmbas_xdi_ulf_process::Log('WARN', 'DSM_Gen_ReqTagMis',
                    "XDD_DSM_VIRTUAL_DFC without ELEMENT_NAME",
                    &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
            }
        }
    }
    &conf_process::Push( WhoAmI(), ["DSM", "DSM_VIRTUALDFC"], \@{$XDDHash{XDD}->{DSM}->{XDD_DSM_VIRTUAL_DFC}});

    # handle DSM_DSQ with tag <DSM_DSQ_ELEMENT_NAME>    (as indication of BQ format)
    if (exists $XDDHash{XDD}->{DSM}->{DSM_DSQ})
    {
        #ö print " DSQs werden bearbeitet \n";
        foreach $curPtr (@{$XDDHash{XDD}->{DSM}->{DSM_DSQ}})
        {
            $count_elem++;
            #ö print " $count_elem. bearbeiten \n";
            if (exists $$curPtr{DSM_DSQ_ELEMENT_NAME})
            {
                # transform DSQ Element to regular form
                #ö print "     DSQ-Element-Name \n";

                # DSM/DSM_DSQ/ELEMENT_NAME::         << DSM_DSQ_ELEMENT_NAME
                $cur_name = &trim( $$curPtr{DSM_DSQ_ELEMENT_NAME}->{'content'} );
                $$curPtr{ELEMENT_NAME}->{'content'} = $cur_name;
                if ($cur_name eq "")
                {
                    $err_msg .= &dsmbas_xdi_ulf_process::Log('FATAL', 'DSM_Gen_Name', 
                                    "empty DSQ-Name",
                                    &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
                }
                delete $$curPtr{DSM_DSQ_ELEMENT_NAME};
                # DSM/DSM_DSQ/DESC ::               << DSM_DSQ_DESC || DSM_DSQ_DESC_ENG
                $txt = "";
                if (exists $$curPtr{DSM_DSQ_DESC})
                {
                    #ö print "     DSQ-Descr \n";
                    $txt = &trim( $$curPtr{DSM_DSQ_DESC}->{'content'} );
                    $$curPtr{DESC_GERMAN}->{'content'} = $txt;
                    delete $$curPtr{DSM_DSQ_DESC};
                }
                if (exists $$curPtr{DSM_DSQ_DESC_ENG})
                {
                    #ö print "     DSQ-Descr(englisch) \n";
                    $i = &trim( $$curPtr{DSM_DSQ_DESC_ENG}->{'content'} );
                    $txt = $i unless ($i eq "");
                    $$curPtr{DESC}->{'content'} = $txt;
                    delete $$curPtr{DSM_DSQ_DESC_ENG};
                }
                # DSM/DSM_DSQ/DSM_MESSAGE::         << DSM_DSQ_MESSAGE
                if (exists $$curPtr{DSM_DSQ_MESSAGE})
                {
                    #ö print "     DSQ-Message\n";
                    $$curPtr{DSM_MESSAGE} = $$curPtr{DSM_DSQ_MESSAGE};
                    delete $$curPtr{DSM_DSQ_MESSAGE};
                }
                else
                {
                    $$curPtr{DSM_MESSAGE}->{'content'} = "";
                }
                # DSM/DSM_DSQ/DSM_ELEMENT_COUNT::   << DSM_DSQ_ELEMENT_COUNT
                if (exists $$curPtr{DSM_DSQ_ELEMENT_COUNT})
                {
                    #ö print "     DSQ-Count \n";
                    $$curPtr{DSM_ELEMENT_COUNT} = $$curPtr{DSM_DSQ_ELEMENT_COUNT};
                    delete $$curPtr{DSM_DSQ_ELEMENT_COUNT};
                }
                else
                {
                    $$curPtr{DSM_ELEMENT_COUNT} = "1";
                }
                # DSM/DSM_DSQ/DSM_LOCAL_INHIBIT::   << DSM_DSQ_LOC_INHIBIT
                # ?? content transformation according current "verbal conversion" ??
                if (exists $$curPtr{DSM_DSQ_LOC_INHIBIT})
                {
                    #ö print "     DSQ-local inhibit \n";
                    $col_list = "";
                    foreach $curPtr2 (@{$$curPtr{DSM_DSQ_LOC_INHIBIT}})
                    {
                        if ($col_list eq "")
                        {
                            $col_list = &trim( $$curPtr2{'content'});
                        }
                        else
                        {
                            $col_list = $col_list . "," . &trim( $$curPtr2{'content'});
                        }
                    }
                    $$curPtr{DSM_LOCAL_INHIBIT}->{'content'} =  $col_list;
                    delete $$curPtr{DSM_DSQ_LOC_INHIBIT};
                }
                else
                {
                    $$curPtr{DSM_LOCAL_INHIBIT}->{'content'} = "";
                }

            }
            else
            {
                &dsmbas_xdi_ulf_process::Log('WARN', 'DSM_Gen_ReqTagMis',
                    "DSM_DSQ without ELEMENT_NAME",
                    &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
            }
        }
    }
    &conf_process::Push( WhoAmI(), ["DSM", "DSM_DSQ"], \@{$XDDHash{XDD}->{DSM}->{DSM_DSQ}});


    # handle DSM_FID with tag <DSM_FID_ELEMENT_NAME>    (as indication of BQ format)
    #  push generated DFC information defined by FID
    if (exists $XDDHash{XDD}->{DSM}->{DSM_FID})
    {
        #ö print " FIDs werden bearbeitet \n";
        foreach $curPtr (@{$XDDHash{XDD}->{DSM}->{DSM_FID}})
        {
            $count_elem++;
            #ö print " $count_elem. bearbeiten \n";
            if (exists $$curPtr{DSM_FID_ELEMENT_NAME})
            {
                # transform FID Element to regular form
                #ö print "     FID-Element-Name \n";

                # DSM/DSM_FID/ELEMENT_NAME::         << DSM_FID_ELEMENT_NAME
                $cur_name = &trim( $$curPtr{DSM_FID_ELEMENT_NAME}->{'content'} );
                if ($cur_name eq "")
                {
                    $err_msg .= &dsmbas_xdi_ulf_process::Log('FATAL', 'DSM_Gen_Name', 
                                    "empty FID-Name",
                                    &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
                }
                $$curPtr{ELEMENT_NAME}->{'content'} = $cur_name;
                delete $$curPtr{DSM_FID_ELEMENT_NAME};
                # DSM/DSM_FID/DESC ::               << DSM_FID_DESC || DSM_FID_DESC_ENG
                $txt = "";
                if (exists $$curPtr{DSM_FID_DESC})
                {
                    #ö print "     FID-Descr \n";
                    $txt = &trim( $$curPtr{DSM_FID_DESC}->{'content'} );
                    $$curPtr{DESC_GERMAN}->{'content'} = $txt;
                    delete $$curPtr{DSM_FID_DESC};
                }
                if (exists $$curPtr{DSM_FID_DESC_ENG})
                {
                    #ö print "     FID-Descr(englisch) \n";
                    $i = &trim( $$curPtr{DSM_FID_DESC_ENG}->{'content'} );
                    $txt = $i unless ($i eq "");
                    $$curPtr{DESC}->{'content'} = $txt;
                    delete $$curPtr{DSM_FID_DESC_ENG};
                }
                # DSM/DSM_FID/DSM_PROVIDING ::         << DSM_FID_PROVIDING
                # if (hopefully intentionally) left blank -> insert "None"
                #   (content checked in dsm_process.pm; no case sensitive check)
                if (exists $$curPtr{DSM_FID_PROVIDING})
                {
                    #ö print "     DSM_FID_PROVIDING stored \n";
                    $$curPtr{DSM_PROVIDING}->{'content'} = trim($$curPtr{DSM_FID_PROVIDING}->{'content'});
                    delete $$curPtr{DSM_FID_PROVIDING};
                    if ($$curPtr{DSM_PROVIDING}->{'content'} eq "")
                    {
                        $$curPtr{DSM_PROVIDING}->{'content'} = "None";    
                    }
                }
                else
                {
                    $$curPtr{DSM_PROVIDING}->{'content'} = "None";    
                }
                # DSM/DSM_DFC/DSM_IS_INHIBITED_BY::         << DSM_FID_INHIBITED_DFP*
                # ?? collect all inhibit elements in list ??
                # add verbal conversion ???
                $col_list = "";
                if (exists $$curPtr{DSM_FID_INHIBITED_DFP})
                {
                    #ö print "     FID-DFP inhibit \n";
                    foreach $curPtr2 (@{$$curPtr{DSM_FID_INHIBITED_DFP}})
                    {
                        $buffer = &trim( $$curPtr2{'content'});
                        $buffer = &getInhibDFP( $buffer, $cur_name, $$curPtr{'FileRef'}, $$curPtr{'Module'});
                        if ($col_list eq "")
                        {

                            $col_list = $buffer;
                        }
                        else
                        {
                            $col_list = $col_list . "," . $buffer;
                        }
                    }
                    delete $$curPtr{DSM_FID_INHIBITED_DFP};
                }
                # DSM/DSM_DFC/DSM_IS_INHIBITED_BY::         << DSM_FID_INHIBITED_DFC*
                # ?? collect all inhibit elements in list ??
                # add verbal conversion ???
                if (exists $$curPtr{DSM_FID_INHIBITED_DFC})
                {
                    #ö print "     FID-DFC inhibit \n";
                    foreach $curPtr2 (@{$$curPtr{DSM_FID_INHIBITED_DFC}})
                    {
                        $buffer = &trim( $$curPtr2{'content'});
                        $buffer = &getInhibDFC( $buffer);
                        if ($col_list eq "")
                        {
                            $col_list = $buffer;
                        }
                        else
                        {
                            $col_list = $col_list . "," . $buffer;
                        }
                    }
                    delete $$curPtr{DSM_FID_INHIBITED_DFC};
                }
                # DSM/DSM_DFC/DSM_IS_INHIBITED_BY::         << DSM_FID_INHIBITED_DSQ*
                # ?? collect all inhibit elements in list ??
                # add verbal conversion ???
                if (exists $$curPtr{DSM_FID_INHIBITED_DSQ})
                {
                    #ö print "     FID-DSQ inhibit \n";
                    foreach $curPtr2 (@{$$curPtr{DSM_FID_INHIBITED_DSQ}})
                    {
                        $buffer = &trim( $$curPtr2{'content'});
                        $buffer = &getInhibDSQ( $buffer);
                        if ($col_list eq "")
                        {
                            $col_list = $buffer;
                        }
                        else
                        {
                            $col_list = $col_list . "," . $buffer;
                        }
                    }
                    delete $$curPtr{DSM_FID_INHIBITED_DSQ};
                }
                $$curPtr{DSM_IS_INHIBITED_BY}->{'content'} = $col_list;

                # DSM/DSM_FID/DSM_FID_SCHEDULING/DSM_SCHEDULING_MODE   << DSM_FID_SCHED_MODE
                if (exists $$curPtr{DSM_FID_SCHED_MODE})
                {
                    #ö print "     DSM_FID_SCHED_MODE done \n";
                    $i = &getEncode( "FID_MODE", int(&trim($$curPtr{DSM_FID_SCHED_MODE}->{'content'})));
                    if ($i ne "")
                    {
                        $$curPtr{DSM_FID_SCHEDULING}->{DSM_SCHEDULING_MODE}->{'content'} = $i;
                    }   # frage nie einen Fehler ab, wenn du nicht weißt was bei Entdeckung tun??
                    delete $$curPtr{DSM_FID_SCHED_MODE};
                }
                # DSM/DSM_FID/DSM_FID_SCHEDULING/DSM_FID_LOCKED    << DSM_FID_LOCKED
                if (exists $$curPtr{DSM_FID_LOCKED})
                {
                    #ö print "     DSM_FID_LOCKED done \n";
                    $$curPtr{DSM_FID_SCHEDULING}->{DSM_FID_LOCKED} = $$curPtr{DSM_FID_LOCKED};
                    delete $$curPtr{DSM_FID_LOCKED};
                }
                # DSM/DSM_FID/DSM_FID_SCHEDULING/DSM_ON_TESTER_DEMAND   << DSM_FID_SWIFT
                if (exists $$curPtr{DSM_FID_SWIFT})
                {
                    #ö print "     DSM_FID_SWIFT done \n";
                    $i = &getEncode( "FID_SWIFT", int(&trim($$curPtr{DSM_FID_SWIFT}->{'content'})));
                    #$$curPtr{DSM_FID_SCHEDULING}->{DSM_ON_TESTER_DEMAND} = $$curPtr{DSM_FID_SWIFT};
                    $$curPtr{DSM_FID_SCHEDULING}->{DSM_ON_TESTER_DEMAND}->{'content'} = $i;
                    delete $$curPtr{DSM_FID_SWIFT};
                }
                # DDSM/DSM_FID/DSM_FID_SCHEDULING/DSM_ENGINE_MODES   << DSM_FID_ENGINE_MODE
                # ?? content transformation according current "verbal conversion" ??
                if (exists $$curPtr{DSM_FID_ENGINE_MODE})
                {
                    #ö print "     DSM_ENGINE_MODES done \n";
                    $col_list = "";
                    foreach $curPtr2 (@{$$curPtr{DSM_FID_ENGINE_MODE}})
                    {
                        my %locFID_BA = ();
                        $locFID_BA {DSM_ENGINE_MODE} = $curPtr2;
                        push @{$$curPtr{DSM_FID_SCHEDULING}->{DSM_ENGINE_MODES}}, \%locFID_BA;
                        #$$curPtr{DSM_FID_SCHEDULING}->{DSM_ENGINE_MODES}->{DSM_ENGINE_MODE}->{'content'} =
                        #                $$curPtr2{'content'};
                    }
                    delete $$curPtr{DSM_FID_ENGINE_MODE};
                }
                # DDSM/DSM_FID/DSM_FID_SCHEDULING/DSM_EXCLUSIV_FIDS    << DSM_FID_EXCLUSIVE_FID
                # ?? content transformation according current "verbal conversion" ??
                if (exists $$curPtr{DSM_FID_EXCLUSIVE_FID})
                {
                    #ö print "     DSM_EXCLUSIV_FIDS done \n";
                    foreach $curPtr2 (@{$$curPtr{DSM_FID_EXCLUSIVE_FID}})
                    {
                        my %locFIDcont = ();
                        if (exists $$curPtr2{DSM_FID_EXCLUSION})
                        {
                            $locFIDcont{DSM_EXCLUSIV_FID} = $$curPtr2{DSM_FID_EXCLUSION};
                        }
                        if (exists $$curPtr2{DSM_FID_EXCLU_REASON})
                        {
                            $locFIDcont{DSM_EXCLU_REASON} = $$curPtr2{DSM_FID_EXCLU_REASON};
                        }
                        if (exists $$curPtr2{DSM_FID_PRIO_HINT})
                        {
                            $locFIDcont{DSM_PRIO_HINT} = $$curPtr2{DSM_FID_PRIO_HINT};
                        }
                        push @{$$curPtr{DSM_FID_SCHEDULING}->{DSM_EXCLUSIV_FIDS}}, \%locFIDcont;
                    }
                    delete $$curPtr{DSM_FID_EXCLUSIVE_FID};
                }
                # DDSM/DSM_FID/DSM_FID_SCHEDULING/DSM_PRIO_TIME_TABLE_ENTRY    << DSM_FID_PRIO_TIME_TABLE_ENTRY
                # ?? content transformation according current "verbal conversion" ??
                if (exists $$curPtr{DSM_FID_PRIO_TIME_TABLE_ENTRY})
                {
                    #ö print "     DSM_FID_PRIO_TIME_TABLE_ENTRY done \n";
                    foreach $curPtr2 (@{$$curPtr{DSM_FID_PRIO_TIME_TABLE_ENTRY}})
                    {
                        my %locPRIOcont = ();
                        #if (exists $$curPtr2{DSM_PRIO_NUMBER})
                        #{
                        #    $locPRIOcont{DSM_EXCLUSIV_FID} = $$curPtr2{DSM_PRIO_NUMBER};
                        #}
                        if (exists $$curPtr2{DSM_PRIO_RAISE_START})
                        {
                            $locPRIOcont{DSM_PRIO_RAISE_START} = $$curPtr2{DSM_PRIO_RAISE_START};
                        }
                        if (exists $$curPtr2{DSM_PRIO_RAISE_END})
                        {
                            $locPRIOcont{DSM_PRIO_RAISE_END} = $$curPtr2{DSM_PRIO_RAISE_END};
                        }
                        if (exists $$curPtr2{DSM_PRIO_RAISE_CONDITION})
                        {
                            $locPRIOcont{DSM_RAISE_CONDITION} = $$curPtr2{DSM_PRIO_RAISE_CONDITION};
                        }
                        push @{$$curPtr{DSM_FID_SCHEDULING}->{DSM_PRIO_TIME_TABLE_ENTRY}}, \%locPRIOcont;
                    }
                    delete $$curPtr{DSM_FID_PRIO_TIME_TABLE_ENTRY};
                }
                # DSM/DSM_FID/DSM_FID_IUMPR/DSM_IUMPR_GROUP::   << DSM_FID_IUMPR_GROUP?
                if (exists $$curPtr{DSM_FID_IUMPR_GROUP})
                {
                    #ö print "     DSM_FID_IUMPR_GROUP done \n";
                    $txt = &trim ($$curPtr{DSM_FID_IUMPR_GROUP}->{'content'});
                    # no IUMPR FID if group "KEINE" is requested
                    if ($txt ne "KEINE")
                    {
                        $txt = &getTxtEncode( "IUMPR_GROUP", $txt);
                        $$curPtr{DSM_FID_IUMPR}->{DSM_IUMPR_GROUP}->{'content'} = $txt;
                        $$curPtr{DSM_FID_IUMPR}->{DSM_NUM_RELEASE}->{'content'} = "API";
                        $$curPtr{DSM_FID_IUMPR}->{'content'} = "via XDD";       # otherwise no check

                        # without group - no IUMPR-Record at all (required element in VENUS)
                        # DSM/DSM_FID/DSM_FID_IUMPR/DSM_DENOM_PHYRLS:: << DSM_FID_IUMPR_DENOM_PHYRLS?
                        # ?? currently ignored ??
                        if (exists $$curPtr{DSM_FID_IUMPR_DENOM_PHYRLS})
                        {
                            if (($$curPtr{DSM_FID_IUMPR_DENOM_PHYRLS}->{content} < 0) ||
                                ($$curPtr{DSM_FID_IUMPR_DENOM_PHYRLS}->{content} > 1))
                            {
                                # Invalid selection
                                $log_msg = &dsmbas_xdi_ulf_process::Log('FATAL', 'DSM_Gen_InvContent',
                                   'FID ' . $cur_name 
                                   . ': Invalid content of tag DSM_FID_IUMPR_DENOM_PHYRLS',
                                   &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
                                    
                                &conf_process::Exit($log_msg);  
                            }
                            
                            #ö print "     DSM_FID_IUMPR_DENOM_PHYRLS done \n";
                            if (exists $$curPtr{DSM_FID_IUMPR_DENOM_ADDCOND})
                            {
                                # check if conditions are enabeled
                                if ($$curPtr{DSM_FID_IUMPR_DENOM_PHYRLS}->{content} == 0)
                                {
                                    # if not raise error
                                    
                                    $log_msg = &dsmbas_xdi_ulf_process::Log('FATAL', 'DSM_Gen_InvContent',
                                       'FID ' . $cur_name 
                                       . ': Selection of additional denominator condition found in'
                                       . ' DSM_FID_IUMPR_DENOM_ADDCOND, but additional conditions'
                                       . ' disabled by DSM_FID_IUMPR_DENOM_PHYRLS.',
                                      &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
                                    
                                    &conf_process::Exit($log_msg);
                                }
                                
                                if (($$curPtr{DSM_FID_IUMPR_DENOM_ADDCOND}->{content} < 2) ||
                                    ($$curPtr{DSM_FID_IUMPR_DENOM_ADDCOND}->{content} > 3))
                                {
                                    # Invalid selection
                                    $log_msg = &dsmbas_xdi_ulf_process::Log('FATAL', 'DSM_Gen_InvContent',
                                       'FID ' . $cur_name 
                                       . ': Invalid content of tag DSM_FID_IUMPR_DENOM_ADDCOND',
                                      &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
                                    
                                    &conf_process::Exit($log_msg);  
                                }
                                
                                # Values comply to confdata values. So just pass the tag-content
                                $$curPtr{DSM_FID_IUMPR}->{DSM_DENOM_PHYRLS} = $$curPtr{DSM_FID_IUMPR_DENOM_ADDCOND};
                                
                                delete $$curPtr{DSM_FID_IUMPR_DENOM_ADDCOND};
                            }
                            else
                            {
                                $$curPtr{DSM_FID_IUMPR}->{DSM_DENOM_PHYRLS} = $$curPtr{DSM_FID_IUMPR_DENOM_PHYRLS};
                            }
                            $$curPtr{DSM_FID_IUMPR}->{DSM_NUM_RELEASE}->{'content'} = "API";   # GS DIUMPR!!
                            $$curPtr{DSM_FID_IUMPR}->{'content'} = "via XDD";       # otherwise no check !!!!
                            delete $$curPtr{DSM_FID_IUMPR_DENOM_PHYRLS};
                        }
                    }
                    delete $$curPtr{DSM_FID_IUMPR_GROUP};
                    if (exists $$curPtr{DSM_FID_IUMPR_DENOM_PHYRLS})
                    {
                        delete $$curPtr{DSM_FID_IUMPR_DENOM_PHYRLS};
                    }
                }
            }
            else
            {
                &dsmbas_xdi_ulf_process::Log('WARN', 'DSM_Gen_ReqTagMis',
                    "DSM_FID without ELEMENT_NAME",
                    &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
            }
        }
    }
    &conf_process::Push( WhoAmI(), ["DSM", "DSM_FID"], \@{$XDDHash{XDD}->{DSM}->{DSM_FID}});

    # handle DSM_DTR with tag <DSM_DTR_ELEMENT_NAME>    (as indication of BQ format)
    if (exists $XDDHash{XDD}->{DSM}->{DSM_DTR})
    {
        #ö print " DTRs werden bearbeitet \n";
        foreach $curPtr (@{$XDDHash{XDD}->{DSM}->{DSM_DTR}})
        {
            $count_elem++;
            #ö print " $count_elem. bearbeiten \n";
            if (exists $$curPtr{DSM_DTR_ELEMENT_NAME})
            {
                # transform DTR Element to regular form
                #ö print "     DTR-Element-Name \n";

                # DSM/DSM_DTR/ELEMENT_NAME::         << DSM_DTR_ELEMENT_NAME
                $cur_name = &trim( $$curPtr{DSM_DTR_ELEMENT_NAME}->{'content'} );
                if ($cur_name eq "")
                {
                    $err_msg .= &dsmbas_xdi_ulf_process::Log('FATAL', 'DSM_Gen_Name', 
                                    "empty DTR-Name",
                                    &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
                }
                $$curPtr{ELEMENT_NAME}->{'content'} = $cur_name;
                delete $$curPtr{DSM_DTR_ELEMENT_NAME};
                # DSM/DSM_DTR/DESC ::               << DSM_DTR_DESC || DSM_DTR_DESC_ENG
                $txt = "";
                if (exists $$curPtr{DSM_DTR_DESC})
                {
                    #ö print "     DTR-Descr \n";
                    $txt = &trim( $$curPtr{DSM_DTR_DESC}->{'content'} );
                    $$curPtr{DESC_GERMAN}->{'content'} = $txt;
                    delete $$curPtr{DSM_DTR_DESC};
                }
                if (exists $$curPtr{DSM_DTR_DESC_ENG})
                {
                    #ö print "     DTR-Descr(englisch) \n";
                    $i = &trim( $$curPtr{DSM_DTR_DESC_ENG}->{'content'} );
                    $txt = $i unless ($i eq "");
                    $$curPtr{DESC}->{'content'} = $txt;
                    delete $$curPtr{DSM_DTR_DESC_ENG};
                }
                # DSM/DSM_DTR/DSM_DTR_CHECK::         << DSM_DTR_DCHECK
                if (exists $$curPtr{DSM_DTR_DCHECK})
                {
                    #ö print "     DTR-Prüfung/check (DFP??)\n";
                    $txt = &trim($$curPtr{DSM_DTR_DCHECK}->{'content'});
                    if ($txt eq "")
                    {
                        #no check given:
                        $txt = "none";
                    }
                    $$curPtr{DSM_DTR_CHECK}->{'content'} = $txt;
                    delete $$curPtr{DSM_DTR_DCHECK};
                }
                else
                {
                    $$curPtr{DSM_DTR_CHECK}->{'content'} = "";
                }
                # DSM/DSM_DTR/DSM_ELEMENT_COUNT::   << DSM_DTR_ELEMENT_COUNT
                if (exists $$curPtr{DSM_DTR_ELEMENT_COUNT})
                {
                    #ö print "     DTR-Count \n";
                    $$curPtr{DSM_ELEMENT_COUNT} = $$curPtr{DSM_DTR_ELEMENT_COUNT};
                    delete $$curPtr{DSM_DTR_ELEMENT_COUNT};
                }
                else
                {
                    $$curPtr{DSM_ELEMENT_COUNT}->{'content'} = "1";         # default value
                }
                # DSM/DSM_DTR/DSM_DTR_COMP_INT_REF::   << DSM_DTR_COMP_INT_REF          no change !!
                # DSM/DSM_DTR/DSM_DTRM6GS_ARRAY::   << DSM_DTR_DTRM6GS_ARRAY
                # ?? content transformation according current "verbal conversion" ??
                if (exists $$curPtr{DSM_DTR_DTRM6GS_ARRAY})
                {
                    #ö print "     DTR-legacy adapter \n";
                    $$curPtr{DSM_DTRM6GS_ARRAY} = $$curPtr{DSM_DTR_DTRM6GS_ARRAY};
                    delete $$curPtr{DSM_DTR_DTRM6GS_ARRAY};
                }
            }
            else
            {
                &dsmbas_xdi_ulf_process::Log('WARN', 'DSM_Gen_ReqTagMis',
                    "DSM_DTR without ELEMENT_NAME",
                    &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
            }
        }
    }
    &conf_process::Push( WhoAmI(), ["DSM", "DSM_DTR"], \@{$XDDHash{XDD}->{DSM}->{DSM_DTR}});


    # handle DSM_DTRG with tag <DSM_DTRG_ELEMENT_NAME>    (as indication of BQ format)
    if (exists $XDDHash{XDD}->{DSM}->{DSM_DTRG})
    {
        #ö print " DTRGs werden bearbeitet \n";
        foreach $curPtr (@{$XDDHash{XDD}->{DSM}->{DSM_DTRG}})
        {
            $count_elem++;
            #ö print " $count_elem. bearbeiten \n";
            if (exists $$curPtr{DSM_DTRG_ELEMENT_NAME})
            {
                # transform DTRG Element to regular form
                #ö print "     DTRG-Element-Name \n";

                # DSM/DSM_DTRG/ELEMENT_NAME::         << DSM_DTRG_ELEMENT_NAME
                $cur_name = &trim( $$curPtr{DSM_DTRG_ELEMENT_NAME}->{'content'} );
                if ($cur_name eq "")
                {
                    $err_msg .= &dsmbas_xdi_ulf_process::Log('FATAL', 'DSM_Gen_Name', 
                                    "empty DTRG-Name",
                                    &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
                }
                $$curPtr{ELEMENT_NAME}->{'content'} = $cur_name;
                delete $$curPtr{DSM_DTRG_ELEMENT_NAME};
                # DSM/DSM_DTRG/DESC ::               << DSM_DTRG_DESC || DSM_DTRG_DESC_ENG
                $txt = "";
                if (exists $$curPtr{DSM_DTRG_DESC})
                {
                    #ö print "     DTRG-Descr \n";
                    $txt = &trim( $$curPtr{DSM_DTRG_DESC}->{'content'} );
                    $$curPtr{DESC_GERMAN}->{'content'} = $txt;
                    delete $$curPtr{DSM_DTRG_DESC};
                }
                if (exists $$curPtr{DSM_DTRG_DESC_ENG})
                {
                    #ö print "     DTRG-Descr(englisch) \n";
                    $i = &trim( $$curPtr{DSM_DTRG_DESC_ENG}->{'content'} );
                    $txt = $i unless ($i eq "");
                    $$curPtr{DESC}->{'content'} = $txt;
                    delete $$curPtr{DSM_DTRG_DESC_ENG};
                }
            }
            else
            {
                &dsmbas_xdi_ulf_process::Log('WARN', 'DSM_Gen_ReqTagMis',
                    "DSM_DTRG without ELEMENT_NAME",
                    &WhoAmI(), $$curPtr{'FileRef'}, $$curPtr{'Module'});
            }
        }
    }

    &conf_process::Push( WhoAmI(), ["DSM", "DSM_DTRG"], \@{$XDDHash{XDD}->{DSM}->{DSM_DTRG}});




# start XDD signals --------------------------------------------------------------------------------
    my @ECUvarArray = ();
    my @ImplementArray = ();
    my $counter = 0;
    
    %$XDDHash= ();      # release memory
    $XDDHash{XDD} = &conf_process::Pop(&WhoAmI());          # temp. miss used for DSM informations...
    if ((exists $XDDHash{XDD}->{XDD_SIGNALS}) && (exists $XDDHash{XDD}->{XDD_SIGNALS}->{XDD_SIGNAL}))
    {

        foreach $curPtr (@{$XDDHash{XDD}->{XDD_SIGNALS}->{XDD_SIGNAL}})
        {
           
            if (exists $$curPtr{XDD_SIGNAL_SIGNAME})
            {
                my %ECUvarHash = ();      #signalname wird in ecu variable
                my %ImplementHash = ();   # und in implementation benötigt
                my @standardarr = ();

                $cur_name = "";
                $cur_name = &trim( $$curPtr{XDD_SIGNAL_SIGNAME}->{'content'} ); #Signalname kopieren
                if ($cur_name eq "")
                {
                    $err_msg = $err_msg . "\n Error: empty XDD_SIGNAME in file: \n " .
                                $$curPtr{'FileRef'} . " (Module = " . $$curPtr{'Module'} . ")";
                }        

                $ECUvarHash{SIGNALS_SIGNAME}->{'content'} = $cur_name;      #signalname wird in ecu variable
                $ImplementHash{SIGNALS_SIGNAME}->{'content'} = $cur_name;   # und in implementation benötigt
                $ECUvarHash{'FileRef'} = $$curPtr{'FileRef'};
                $ECUvarHash{'Module'} = $$curPtr{'Module'};
                $ImplementHash{'FileRef'} = $$curPtr{'FileRef'};
                $ImplementHash{'Module'} = $$curPtr{'Module'};
        
                $txt = "";
                if (exists $$curPtr{XDD_SIGNAL_LABEL})
                {
                    $txt = &trim( $$curPtr{XDD_SIGNAL_LABEL}->{'content'} );
                    $ECUvarHash{SIGNALS_LABEL}->{'content'} = $txt;
                }
                if (exists $$curPtr{XDD_SIGNAL_DATATYPE})
                {
                    $txt = &trim( $$curPtr{XDD_SIGNAL_DATATYPE}->{'content'} );
                    $ECUvarHash{SIGNALS_DATATYPE}->{'content'} = $txt;
                }
                if ((exists $$curPtr{XDD_SIGNAL_DESC})||(exists $$curPtr{XDD_SIGNAL_DESC_ENG}))
                {
                    $txt = "";                   
                    if (exists $$curPtr{XDD_SIGNAL_DESC_ENG})
                    {   
                        $txt = &trim( $$curPtr{XDD_SIGNAL_DESC_ENG}->{'content'} );
                    }
                    else
                    {   
                        $txt = &trim( $$curPtr{XDD_SIGNAL_DESC}->{'content'} );
                    }
                    $ECUvarHash{DESC}->{'content'} = $txt;
                }
                if (exists $$curPtr{XDD_SIGNAL_SUPPORTSIGNEDVALUES})
                {
                    $txt = &trim( $$curPtr{XDD_SIGNAL_SUPPORTSIGNEDVALUES}->{'content'} );
                    $ImplementHash{SIGNALS_SUPPORTSIGNEDVALUES}->{'content'} = $txt;
                }
                if (exists $$curPtr{XDD_SIGNAL_SIGNUM_EXT})
                {
                    $txt = &trim( $$curPtr{XDD_SIGNAL_SIGNUM_EXT}->{'content'} );
                    $ImplementHash{SIGNALS_SIGNUM_EXT}->{'content'} = $txt;
                }
                if (exists $$curPtr{XDD_SIGNAL_PID_IDX})
                {
                    $txt = &trim( $$curPtr{XDD_SIGNAL_PID_IDX}->{'content'} );
                    $ImplementHash{SIGNALS_PID_IDX}->{'content'} = $txt;
                }
                if (exists $$curPtr{XDD_SIGNAL_PID})
                {
                    $txt = &trim( $$curPtr{XDD_SIGNAL_PID}->{'content'} );
                    $ImplementHash{SIGNALS_PID}->{'content'} = $txt;
                }
                if (exists $$curPtr{XDD_SIGNAL_PHY_LIMVAL_MIN})
                {
                    $txt = &trim( $$curPtr{XDD_SIGNAL_PHY_LIMVAL_MIN}->{'content'} );
                    $ImplementHash{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{'content'} = $txt;
                }
                if (exists $$curPtr{XDD_SIGNAL_PHY_LIMVAL_MAX})
                {
                    $txt = &trim( $$curPtr{XDD_SIGNAL_PHY_LIMVAL_MAX}->{'content'} );
                    $ImplementHash{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{'content'} = $txt;
                }                

                my $mode = "CAN";
                if ((exists $$curPtr{XDD_SIGNAL_STD_DIA}) && (exists $$curPtr{XDD_SIGNAL_STD_CAN}))
                {
                    $mode = "BOTH";
                }
                elsif (exists $$curPtr{XDD_SIGNAL_STD_DIA})
                {
                    $mode = "DIA";
                }
                #else
                #{
                #    $mode = "CAN";
                #}                              
#        print "++++++++++++++ $mode\n";
        
                $txt = "";
                if (exists $$curPtr{XDD_SIGNAL_STD_DIA})
                {
                    $standardarr[0]{SIGNALS_STANDARDISATION_TYPE}->{'content'} = "DIA";

                    if (exists $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_OUTPUT_LENGTH_DIA})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_OUTPUT_LENGTH_DIA}->{'content'} );
                        $standardarr[0]{SIGNALS_OUTPUT_LENGTH}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[1]{SIGNALS_OUTPUT_LENGTH}->{'content'} = $txt;} 
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_VALUE_B_DIA})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_VALUE_B_DIA}->{'content'} );
                        $standardarr[0]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_B}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[1]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_B}->{'content'} = $txt;}
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_VALUE_C_DIA})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_VALUE_C_DIA}->{'content'} );
                        $standardarr[0]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_C}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[1]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_C}->{'content'} = $txt;}
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_VALUE_E_DIA})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_VALUE_E_DIA}->{'content'} );
                        $standardarr[0]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_E}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[1]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_E}->{'content'} = $txt;}
                        
                        if (exists $$curPtr{XDD_SIGNAL_AUTO_FILLIN})
                        {
                            $cur_name = &trim( $$curPtr{XDD_SIGNAL_AUTO_FILLIN}->{'content'} );

                            if (($txt ne "0") && ($cur_name eq "1")) #new: create error message
                            {
                                $err_msg = $err_msg . "\n Error: XDD_SIGNAL_VALUE_E_DIA is NOT zero in file " .
                                $$curPtr{'FileRef'} . " (Module = " . $$curPtr{'Module'} . ")";
                            }
                        }
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_VALUE_F_DIA})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_VALUE_F_DIA}->{'content'} );
                        $standardarr[0]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_F}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[1]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_F}->{'content'} = $txt;}
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_EXT_LIMVAL_MIN_DIA})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_EXT_LIMVAL_MIN_DIA}->{'content'} );
                        $standardarr[0]{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[1]{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{'content'} = $txt;}
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_EXT_LIMVAL_MAX_DIA})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_EXT_LIMVAL_MAX_DIA}->{'content'} );
                        $standardarr[0]{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[1]{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{'content'} = $txt;}
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_BITFIELD_STARTPOS_DIA})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_BITFIELD_STARTPOS_DIA}->{'content'} );
                        $standardarr[0]{SIGNALS_CONVERSION_BIN}->{SIGNALS_BITFIELD_STARTPOS}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[1]{SIGNALS_CONVERSION_BIN}->{SIGNALS_BITFIELD_STARTPOS}->{'content'} = $txt;}
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_BITFIELD_LENGTH_DIA})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_DIA}->{XDD_SIGNAL_BITFIELD_LENGTH_DIA}->{'content'} );
                        $standardarr[0]{SIGNALS_CONVERSION_BIN}->{SIGNALS_BITFIELD_LENGTH}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[1]{SIGNALS_CONVERSION_BIN}->{SIGNALS_BITFIELD_LENGTH}->{'content'} = $txt;}
                    }
                }
                else
                {
                    $standardarr[0]{SIGNALS_STANDARDISATION_TYPE}->{'content'} = "DIA";
                }
        
                if (exists $$curPtr{XDD_SIGNAL_STD_CAN})
                {
                    $standardarr[1]{SIGNALS_STANDARDISATION_TYPE}->{'content'} = "CAN";
                    if (exists $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_OUTPUT_LENGTH_CAN})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_OUTPUT_LENGTH_CAN}->{'content'} );
                        $standardarr[1]{SIGNALS_OUTPUT_LENGTH}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[0]{SIGNALS_OUTPUT_LENGTH}->{'content'} = $txt;}
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_VALUE_B_CAN})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_VALUE_B_CAN}->{'content'} );
                        $standardarr[1]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_B}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[0]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_B}->{'content'} = $txt;}
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_VALUE_C_CAN})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_VALUE_C_CAN}->{'content'} );
                        $standardarr[1]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_C}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[0]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_C}->{'content'} = $txt;}
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_VALUE_E_CAN})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_VALUE_E_CAN}->{'content'} );
                        $standardarr[1]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_E}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[0]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_E}->{'content'} = $txt;}

                        if (exists $$curPtr{XDD_SIGNAL_AUTO_FILLIN})
                        {
                            $cur_name = &trim( $$curPtr{XDD_SIGNAL_AUTO_FILLIN}->{'content'} );
                            if (($txt ne "0") && ($cur_name eq "1")) #new: create error message
                            {
                                $err_msg = $err_msg . "\n Error: XDD_SIGNAL_VALUE_E_CAN is NOT zero in file " .
                                $$curPtr{'FileRef'} . " (Module = " . $$curPtr{'Module'} . ")";
                            }
                        }
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_VALUE_F_CAN})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_VALUE_F_CAN}->{'content'} );
                        $standardarr[1]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_F}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[0]{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_F}->{'content'} = $txt;}
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_EXT_LIMVAL_MIN_CAN})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_EXT_LIMVAL_MIN_CAN}->{'content'} );
                        $standardarr[1]{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[0]{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{'content'} = $txt;}
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_EXT_LIMVAL_MAX_CAN})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_EXT_LIMVAL_MAX_CAN}->{'content'} );
                        $standardarr[1]{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[0]{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{'content'} = $txt;}
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_BITFIELD_STARTPOS_CAN})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_BITFIELD_STARTPOS_CAN}->{'content'} );
                        $standardarr[1]{SIGNALS_CONVERSION_BIN}->{SIGNALS_BITFIELD_STARTPOS}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[0]{SIGNALS_CONVERSION_BIN}->{SIGNALS_BITFIELD_STARTPOS}->{'content'} = $txt;}
                    }
                    if (exists $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_BITFIELD_LENGTH_CAN})
                    {
                        $txt = &trim( $$curPtr{XDD_SIGNAL_STD_CAN}->{XDD_SIGNAL_BITFIELD_LENGTH_CAN}->{'content'} );
                        $standardarr[1]{SIGNALS_CONVERSION_BIN}->{SIGNALS_BITFIELD_LENGTH}->{'content'} = $txt;
                        if($mode ne "BOTH") {$standardarr[0]{SIGNALS_CONVERSION_BIN}->{SIGNALS_BITFIELD_LENGTH}->{'content'} = $txt;}
                    }
            
                }
                else
                {
                    $standardarr[1]{SIGNALS_STANDARDISATION_TYPE}->{'content'} = "CAN";
                }
        
                $ImplementHash{SIGNALS_STANDARDISATION} = \@standardarr;   # und in implementation benötigt
        
#                conf_process::CreateDumpFileLocalHash($gen_dumps_target . "XX_dump.txt", \%ImplementHash);
#                conf_process::CreateDumpFileLocalHash($gen_dumps_target . "XY_dump.txt", \%ECUvarHash);

                push (@ImplementArray, \%ImplementHash);
                push (@ECUvarArray, \%ECUvarHash);
            }
            else
            {
                conf_process::Log("XDD: XDD_SIGNAME without ELEMENT_NAME at \n" .
                                    "        File  : $$curPtr{'FileRef'}\n" .
                                    "        Module: $$curPtr{'Module'}\n" );
            }
        } # end of foreach $curPtr (@{$XDDHash{XDD}->{XDD_SIGNALS}->{XDD_SIGNAL}})
    } # end of if ((exists $XDDHash{XDD}->{XDD_SIGNALS}) && (exists $XDDHash{XDD}->{XDD_SIGNALS}->{XDD_SIGNAL}))

    &conf_process::Push( "SIGNALS", ["SIGNALS" , "SIGNALS_ECU_VARIABLE"], \@ECUvarArray);   
    &conf_process::Push( "SIGNALS", ["SIGNALS" , "SIGNALS_IMPLEMENT"], \@ImplementArray);

# end XDD signals ----------------------------------------------------------------------------------


    # if error occured - stop
    if ($err_msg ne "")
    {
        conf_process::Exit("\nError in xdd_process: (empty IDs found)\n$err_msg\n");
    }


    # &conf_process::Push( &WhoAmI(), XPath_Array, Data);
    &conf_process::CreateDumpFile("$gen_dumps_target/parse.txt_xdd", &WhoAmI());

    $XDDHash = ();      # release memory
}


####################################################################################################
# SetGlobals method (called by conf_process)
####################################################################################################
sub SetGlobals
{
}


####################################################################################################
# generate method (called by conf_process)
####################################################################################################
sub Generate
{
    &conf_process::Log("\n# begin generate phase for " . &WhoAmI() . "\n");
}


####################################################################################################
# internally used functions
####################################################################################################

# encoding - verbal conversions (numeric to string
sub getEncode
{
    my $table = $_[0];
    my $value = $_[1];

    # better as global data ??  - verbal conversions | encoding
    my %BQ_encode = (
                    "DEB_METHOD" => [ "", "NATIVE", "NO_DEBOUNCE", "TIME_IN_ROW", "EVENT_IN_ROW",
                    #                 0   1         2              3              4
                                     "TIME_UP_DOWN", "TIME_UP_DOWN_SMALL", "EVENT_UP_DOWN",
                    #                5               6                     7
                                     "EVENT_UP_DOWN_SMALL", "EVENT_IN_ROW_SMALL", "TIME_IN_ROW_SMALL"],
                    #                8                      9                     10
                    "FID_MODE"   => [ "INHIBIT_ONLY", "SCHED_WO_ACK", "SCHED_W_ACK"],
                    #                 0               1               2
                    "FID_SWIFT"  => [ "0", "1", "1"]
                    #                 0    1     2          necessary??
                    );

    my $ret = "";

    if (exists $BQ_encode{$table})
    {
        if ($value <= $#{$BQ_encode{$table}})
        {
            $ret = $BQ_encode{$table}[$value];
        }
        else
        {
            print " Umrechnungswert außerhalb! $value in Tabelle $table \n";
        }
    }
    else
    {
        print "GRR - table $table not found in encoding\n";
        &conf_process::Exit("\n# table $table not found in encoding " . WhoAmI() . "\n");
    }
    return $ret;
}

sub getTxtEncode
{
    my $table = $_[0];
    my $value = $_[1];
    my %BQ_txtEncode = (
                        "IUMPR_GROUP" => {  "CAT1"      =>  "Catalyst_Bank1",
                                            "CAT2"      =>  "Catalyst_Bank2",
                                            "OXS1"      =>  "OxygenSensor_Bank1",
                                            "OXS2"      =>  "OxygenSensor_Bank2",
                                            "EGR"       =>  "EGR_VVT",
                                            "SAIR"      =>  "SecAirSys",
                                            "EVAP"      =>  "EvpSys",
                                            "SECOXS1"   =>  "SecOxySens_Bank1",
                                            "SECOXS2"   =>  "SecOxySens_Bank2",
                                            "NMHCCAT"   =>  "NMHCCatalyst",
                                            "NOXCAT"    =>  "NOxCatalyst",
                                            "NOXADSORB" =>  "NOxAdsorber",
                                            "PMFILTER"  =>  "PMFilter",
                                            "EGSENSOR"  =>  "EGSensor",
                                            "BOOSTPRS"  =>  "BoostPressure",
                                            "FuelSys"   =>  "FuelSys",
                                            "NONE"      =>  "Private",
                                            "KEINE"     =>  "Unused"
                                          }
                        );
    my $ret = "";

    if (exists $BQ_txtEncode {$table})
    {
        if (exists $BQ_txtEncode{$table}->{$value})
        {
            $ret = $BQ_txtEncode{$table}->{$value};
        }
        else
        {
            print " textual conversion fault: unknown $value in table $table \n";
        }
    }
    else
    {
        print "GRR - table $table not found in textual encoding\n";
        &conf_process::Exit("\n# table $table not found in textual encoding " . WhoAmI() . "\n");
    }
    return $ret;

}

sub trim
{
    my $i = $_[0];

    $i =~ s/^\s+//; # leading whitespaces deleted
    $i =~ s/\s+$//; # trailing whitespaces deleted
    return $i;
}

# select/transform DFP entry
# This function checks for the validity of the inhibit limits for a DFP and then converts to a format
# that can be handled by the dsmbas_process.pm (Same format as used in XDI)
sub getInhibDFP
{
    my $buf        = $_[0];
    # parameters for better log messages
    my $elem_ref   = $_[1];
    my $file_ref   = $_[2];
    my $module_ref = $_[3];

    my @inh_rels;
    my $inh_rel;
    my $dfp;
    my $attr_list;
    my %best_vals;
    my $attrZ = 0;
    my $result;
    my %flags = ('Emx' => 0,    # to mark the found fault types in the inhibit limit, set init values to 
                 'Emn' => 0,    # avoid warnings about uninitialized values 
                 'Esg' => 0,
                 'Enp' => 0,
                 '!Z'  => 0,
                 );     
                        

    #remove white spaces
    $buf =~ s/\s//sg;

    # treat easy cases first
    if ($buf eq "")
    {
        return "";
    }                           

    #print " Input: $buf\n";

    #check for valid format
    #valid formats: DFP_XYZ;{Sys_Version}DFP_XYZ(inh_attribut)
    #               DFP_XYZ;{Sys_Version}DFP_XYZ[inh_attribut]sus

    #check for sus
    if ($buf =~ m/\[.*\]sus/)
    {
        my $orgInhibit = $buf;
        #sus not supported
        #remove sus and transform [inh_attribut] to (inh_attribut)
        $buf =~ s/\[(.*)\]sus/\($1\)/g;

        &dsmbas_xdi_ulf_process::Log('WARN', 'DSM_Inh_LimSus',
            "inhibit relation with sus not supported.\n" .
            "$orgInhibit is transformed to $buf\n".
            "Element: $elem_ref",
            &WhoAmI(), $file_ref, $module_ref);
    }

    #check for inh_attribut Z&XXX
    if ($buf =~ m/Z&\(.*\)/)
    {
        #transform to attribute with error
        $buf =~ s/Z&\((.*)\)/$1/g;

        #memorize that the attribute Z was removed
        $attrZ = 1;
    }

    #check if default inhibit or inhibit with attributes is given
    if (
            $buf =~ m/  ^                    #begin 
                        ([^ ;\(\)\{\}]+)     #DFP
                        $                    #end
                     /x
       )
    {
        #only DFP without attributes (default inhibit)
        $best_vals{'DFP'} = $1;
    }
    elsif (
            $buf =~ m/  ^                    #begin 
                        ([^ ;\(\)\{\}]+)?    #default inhibit optional
                        ;
                        ({[^ ;\{\}]*})       #{Sys_Version} ({} is allowed there use * instead of +)
                        ([^ ;\(\)\{\}]+)     #DFP
                        \(([^ ;\(\)\{\}]+)\) #attribute
                        $                    #end
                     /x
       )
    {
        #default inhibit and inhbit with attribute
        $best_vals{'DFP'} = $3;
        $best_vals{'Attr'} = $4;
    }
    else
    {
        #invalid format
        my $msg_s = &dsmbas_xdi_ulf_process::Log('FATAL', 'DSM_Gen_InvContent',
                        "inhibit relation $buf has invalid format.\nElement: $elem_ref",
                        &WhoAmI(), $file_ref, $module_ref);
        conf_process::Exit($msg_s);
        return "";
    }

    $result = "";
    $dfp = $best_vals{"DFP"};

    if (exists($best_vals{'Attr'}))
    {
        $attr_list = $best_vals{'Attr'};

        # split the inhibit limit with | as the separator
        @inh_rels = split /\|/, $attr_list;

        # check for valid attribute value
        for $inh_rel (@inh_rels)
        {
            if($inh_rel eq "Emx")
            {
                $flags{'Emx'} = 1;  # mark that max type was found
            }
            elsif($inh_rel eq "Emn")
            {
                $flags{'Emn'} = 1;  # mark that min type was found
            }
            elsif($inh_rel eq "Esg")
            {
                $flags{'Esg'} = 1;  # mark that sig type was found
            }
            elsif($inh_rel eq "Enp")
            {
                $flags{'Enp'} = 1;  # mark that npl type was found
            }
            elsif($inh_rel eq "!Z")
            {
                $flags{'!Z'} = 1;   # mark that !Z attribute was set
            }
            else
            {
                #print " unknown attribute >$inh_rel<\n";
                my $msg_s = &dsmbas_xdi_ulf_process::Log('FATAL', 'DSM_Gen_InvContent',
                                "Invalid inhibit relation with $dfp found: >$inh_rel< \n".
                                "Element: $elem_ref",
                                &WhoAmI(), $file_ref, $module_ref);
                conf_process::Exit($msg_s);
            }                   
        }


        # !Z attribute must occur on its own, to be valid. If found along with other attributes, 
        # then abort 
        if($flags{'!Z'} == 1)   # no need to check for existence of the hash key since only a local hash
        {
            # any type specific attribute found along with !Z --> Invalid
            if(($flags{'Emx'} == 1) || ($flags{'Emn'} == 1) || ($flags{'Esg'} == 1) || ($flags{'Enp'} == 1))
            {
                #print " unknown attribute >$inh_rel<\n";
                my $msg_s = &dsmbas_xdi_ulf_process::Log('FATAL', 'DSM_Gen_InvContent',
                                "Invalid inhibit relation with $dfp found: >$attr_list< \n".
                                "Element: $elem_ref",
                                &WhoAmI(), $file_ref, $module_ref);

                conf_process::Exit($msg_s);           
            }
            elsif($attrZ == 1)     # !Z attribute used along with Z attribute
            {
                my $msg_s = &dsmbas_xdi_ulf_process::Log('FATAL', 'DSM_Gen_InvContent',
                                "Invalid inhibit relation with $dfp found: >Z&(!Z)< \n".
                                "Element: $elem_ref",
                                &WhoAmI(), $file_ref, $module_ref);

                conf_process::Exit($msg_s);                 
            }
            else
            {
                $result = $dfp . '(!Z)';    
            }
        }
        else
        {        
            # the order of the fault types is very important to be maintained because DSMBas expects this order
            foreach my $type(('Emx', 'Emn', 'Esg', 'Enp'))
            {
                if($flags{$type} == 1)
                {
                    $result .= '|' . $type;                
                }
            }

            # get rid of the | at the beginning, if existing
            $result =~ s/^\|//;

            # To handle special(unexpected) inhibit conditions like DFP_XYZ;{Sys_Version}DFP_XYZ(|) 
            # In the older versions of the script, this was interpreted as if the user expects the 
            # Fid to be inhibited by none of the fault types of the DFP. So, the inhibit was just 
            # ignored completely and no warning/error was thrown. So, the same behaviour is retained 
            # to ensure backward compatibility. 
            if($result =~ m/\S/)
            {
                if($attrZ == 1)
                {
                    $result = 'Z&(' . $result . ')';
                }

                # append the inhibit source
                $result = $dfp . '('. $result . ')';
            }
        }                                                      
    }
    else
    {
        # no attribute - use current DFP based description
        $result = $dfp;
    } 

    #print " Resultat : " . $result . "\n";
    return $result;
}


# select/transform DFC entry
sub getInhibDFC
{
    my $buf = $_[0];
    my $i;

    $i = &trim($buf );
    return $i;
}
# select/transform DSQ entry
sub getInhibDSQ
{
    my $buf = $_[0];
    my $i;

    $i = &trim($buf );
    return $i;
}


sub cond_print
{
    my $level = $_[0];
    my $msg = $_[1];

    if ($level <= $debug_log_level)
    {
        print $msg . "\n";
    }
}


# anonymous function
{
  1;
}
