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

package rba_IoExtFscSps_EcucProc;

use conf_process;
use strict;
use warnings;
use Data::Dumper;
use Storable qw(dclone);

########################################################################################################################
#
# ForwardDevInfo
#
# Validate all passed ECUC values
# Register this module at rba_IoSigDio/Pwm and rba_IoDiagPs
#
########################################################################################################################
sub ForwardDevInfo
{
    my $Dir_ph;
    # Get passed parameters
    $Dir_ph->{source} = $_[1][0];
    $Dir_ph->{header} = $_[1][1];
    $Dir_ph->{dump}   = $_[1][7];
    $Dir_ph->{script} = $_[2];

    # Require all modules
    _requireAll($Dir_ph->{script});

    # Get configuration data from the global perl hash
    my $ECUC_ph = conf_process::Pop('rba_IoExtFscSps');

    # Dump input data hash
    conf_process::GenerateFile($Dir_ph->{dump}.'rba_IoExtFscSps_Pop.txt' , Data::Dumper->Dump([$ECUC_ph]));

    # parse and validate the complete configuration
    my $DB_obj = rba_IoExtFscSps_DB->new( datPtr => $ECUC_ph, dirPtr => $Dir_ph );

    # Dump the internal data
    $DB_obj->dumpToFile();

    # forward data to other components
    $DB_obj->forwardDevInfo();
}

########################################################################################################################
#
# Prepare
#
# Validate all passed ECUC values
# Forward data to other modules.
# Generate C files, report and log files.
#
########################################################################################################################
sub Prepare
{
    my $Dir_ph;
    # Get passed parameters
    $Dir_ph->{source} = $_[1][0];
    $Dir_ph->{header} = $_[1][1];
    $Dir_ph->{dump}   = $_[1][7];
    $Dir_ph->{script} = $_[2];

    # Require all modules
    _requireAll($Dir_ph->{script});

    # Get configuration data from the global perl hash
    my $ECUC_ph = conf_process::Pop('rba_IoExtFscSps');

    # Dump input data hash
    conf_process::GenerateFile($Dir_ph->{dump}.'rba_IoExtFscSps_Pop.txt' , Data::Dumper->Dump([$ECUC_ph]));

    # Generate always he file which hold push data to other modules
    conf_process::GenerateFile($Dir_ph->{dump}.'rba_IoExtFscSps_Push.txt' , " - - - - - - - \n");

    # parse and validate the complete configuration
    my $DB_obj = rba_IoExtFscSps_DB->new( datPtr => $ECUC_ph, dirPtr => $Dir_ph );

    # Dump the internal data
    $DB_obj->dumpToFile();

    # forward data to other components
    $DB_obj->forwardConfigData();

    # generate c/h files
    $DB_obj->generateFiles();

}

########################################################################################################################
#
# _requireAll
#
# This function must be executed on the beginning of each build action
# Otherwise it is not possible to split the perl run into several processes
#
# The artefacts which are expected must be setup in the bamf file
#
# \param  [0]  Directory to the perl modules
#
########################################################################################################################
sub _requireAll
{
    my $dirScript_s = $_[0];

    # Provide own script path in the include array, necessary to be able to include in other libs
    push(@INC, $dirScript_s);

    require rba_IoExtFscSps_DB;
    require rba_IoExtFscSps_Library;
    rba_IoExtFscSps_Library->import(); # import is only needed on the library, rest is object oriented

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
{
  1;
}
