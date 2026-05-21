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
#
package dsmbas_core_plausibility;

use strict; #forces every variable to be defined with my
use File::Spec::Functions;
use Data::Dumper;

####################################################################################################
#constants
####################################################################################################
use constant SCRIPT   => 'DSM_PLAUSIBILITY';
use constant DUMP     => 'dsm_plausibility_dump.txt';

#constants for the internal data structure
use constant DFPS                           => 'DFPS';
use constant FILE_REF                       => 'FILE_REF';
use constant MODULE                         => 'MODULE';
use constant SFS                            => 'SFS';
use constant SFS_BQ                         => 'SFS_BQ';
use constant ADMINISTRATION                 => 'ADMINISTRATION';
use constant ADMIN_ACTIVATION               => 'ACTIVATION';
use constant ADMIN_MAKE_ABORTION            => 'MAKE_ABORTION';

####################################################################################################
#modul local variables
####################################################################################################
my $dumpFile_s;        #Link of the dump file
my %data_h;            #internal data structure

####################################################################################################
# "main" function
####################################################################################################

#---------------------------------------------------------------------------------------------------
# "main" function of this module, will be called by dsm_process
#---------------------------------------------------------------------------------------------------
sub checkPlausibility
{
    my $DSM_ph                 = $_[0]; #pointer to the dsm hash
    my $gen_dumps_target_s     = $_[1]; #path for dump files

    #initialization
    $dumpFile_s = catfile($gen_dumps_target_s, DUMP);

    #add options to hash
    my $dsmActivation_s = 1;
    if (exists $DSM_ph->{DSM}->{DSM_CONF}->{DSM_PLAUSIBILITY_ACTIVATE_CHECK})
    {
        my $value_s = &dsmbas_process::trim($DSM_ph->{DSM}->{DSM_CONF}->{DSM_PLAUSIBILITY_ACTIVATE_CHECK}->{content});
        if ($value_s =~ m/\d+/)
        {
            $dsmActivation_s = $value_s;
        }
    }
    $data_h{&ADMINISTRATION}->{&ADMIN_ACTIVATION} = $dsmActivation_s;
    
    my $dsmMakeAbortion_s = 1;
    if (exists $DSM_ph->{DSM}->{DSM_CONF}->{DSM_PLAUSIBILITY_ABORT_ON_ERRORS})
    {
        my $value_s = &dsmbas_process::trim($DSM_ph->{DSM}->{DSM_CONF}->{DSM_PLAUSIBILITY_ABORT_ON_ERRORS}->{content});
        if ($value_s =~ m/\d+/)
        {
            $dsmMakeAbortion_s = $value_s;
        }
    }
    $data_h{&ADMINISTRATION}->{&ADMIN_MAKE_ABORTION} = $dsmMakeAbortion_s;

    #execute plausibility if activated
    #deactivation is only allowed, if make should not break in case of errors
    if (($dsmMakeAbortion_s > 0) || ($dsmActivation_s > 0))
    {
        #create data structure
        &CreateDataStructure ($DSM_ph);
    }

    #write dump file
    &WriteDump();
}

####################################################################################################
# service functions
####################################################################################################

#---------------------------------------------------------------------------------------------------
# writes the hash dump
#---------------------------------------------------------------------------------------------------
sub WriteDump
{
    open (DUMPFILE, ">". $dumpFile_s) or conf_process::Exit("Can´t create dumper file $dumpFile_s");
    my $dumper = Data::Dumper->new([\%data_h], ['*'.SCRIPT]);
    $dumper->Sortkeys(1);
    $dumper->Indent(3);
    my $dump_s = $dumper->Dump;
    print DUMPFILE $dump_s;
    close DUMPFILE;
}

####################################################################################################
# create data structure
####################################################################################################

#---------------------------------------------------------------------------------------------------
# filters and reorganizes the data of the DSM-Hash
#---------------------------------------------------------------------------------------------------
sub CreateDataStructure
{
    my $DSM_ph = $_[0];

    #process the DFP elements
    foreach my $nameDFP_s (keys %{$DSM_ph->{Out}->{ALL_DFP}})
    {
        $data_h{&DFPS}->{$nameDFP_s}->{&FILE_REF} = $DSM_ph->{Out}->{ALL_DFP}->{$nameDFP_s}->{FileRef};
        $data_h{&DFPS}->{$nameDFP_s}->{&MODULE} = $DSM_ph->{Out}->{ALL_DFP}->{$nameDFP_s}->{Module};
    }

    #copy sum fault path information
    if (exists $DSM_ph->{Out}->{Subs}->{SumFaultPathDFP})
    {
        %{$data_h{&SFS_BQ}} = %{$DSM_ph->{Out}->{Subs}->{SumFaultPathDFP}}
    }
}

####################################################################################################
# anonymous function
####################################################################################################
{
    1;
}
