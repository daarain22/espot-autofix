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

package DIAXDI_SIGNALS;

#-- pragmas and packages
use strict;
use warnings;
our $VERSION = 1.03;

#-- global variables
my $lib               = undef;    
my $rules_variable    = undef;
my $rules_virtuals    = undef;
my $rules_compu       = undef;
my $rules_implement   = undef;
my $rules_bitcombiner = undef;
my $rules_array       = undef;
my $diaxdi2diaginf    = undef;
my $path              = undef;

=for nobody
MAIN:
{
	use diaxdi_testdata;
	my $data = diaxdi_testdata->new();
    ReqLib();

    $lib     = diaxdi_lib      ->new();    
    $rules_variable = diaxdi_signals_rules_variable ->new($lib);
    $rules_virtuals = diaxdi_signals_rules_virtuals ->new($lib);
    $rules_compu    = diaxdi_signals_rules_compu    ->new($lib);
    $rules_implement= diaxdi_signals_rules_implement->new($lib);
    $diaxdi2diaginf = diaxdi_signals_diaginf ->new($lib, $rules_variable, $rules_virtuals, $rules_compu, $rules_implement);

    $lib->PrintAvailable(1);   #allow calls to "print" function

    my $out_hp = $diaxdi2diaginf->Start($data->getSignalsHref());

    $lib->Logprint("################ final ########################");
    #$lib->show($out_hp);

    #$lib->DumpHRef($out_hp, "C:\\xdi_work\\src\\signals_dump.txt");

    $lib->PrintErrorsAndWarnings($diaxdi2diaginf->GetErrors());
    
}

=cut

#-- Interface routines

#---------------------------------------------------------------------------------------------------
# GetReport
#
# Diese Schnittstelle liefert ein Hash zurück, in welchem in einer genau definierten Struktur
# (welche im Folgenden erläutert wird) die Information über die DiaXDI Konfiguration gegeben wird.
#
# returns reference to error and warnings hash
#---------------------------------------------------------------------------------------------------
sub GetReport
{
    return $diaxdi2diaginf->GetErrors();
}

#---------------------------------------------------------------------------------------------------
# GetPushIntention
#
# Hiermit gibt das Skript bekannt, an welche Komponente ("AVS") es die neu erzeugten
# Inhalte pushen möchte.
#
# returns reference to output hash
#---------------------------------------------------------------------------------------------------
sub GetPushIntention
{
    return qw(SIGNALS);
}

#---------------------------------------------------------------------------------------------------
# Exec
#
# Dies ist die Hauptfunktion, die das Bearbeiten der Konfigurationsdaten übernimmt. Sie empfängt
# den für das Skript relevanten Inhalt der Konfiguration, verarbeitet diesen und erstellt daraus
# eine neue Konfigu-ration für DiagInf.
#
# returns reference to output hash
#---------------------------------------------------------------------------------------------------
sub Exec
{
    my $package = shift;
    my $hash_hp = shift;
    $path       = shift;

    ReqLib();

    $lib               = diaxdi_lib                      ->new();    
    $rules_variable    = diaxdi_signals_rules_variable   ->new($lib);
    $rules_virtuals    = diaxdi_signals_rules_virtuals   ->new($lib);
    $rules_compu       = diaxdi_signals_rules_compu      ->new($lib);
    $rules_implement   = diaxdi_signals_rules_implement  ->new($lib);
	$rules_bitcombiner = diaxdi_signals_rules_bitcombiner->new($lib);
	$rules_array       = diaxdi_signals_rules_array      ->new($lib);
    $diaxdi2diaginf    = diaxdi_signals_diaginf          ->new($lib, $rules_variable, $rules_virtuals, $rules_compu, $rules_implement, $rules_bitcombiner,$rules_array);

    return $diaxdi2diaginf->Start($hash_hp);
}

sub ReqLib
{
    unless(defined $path)
    {
        $path = q{};
    }

    require $path . "diaxdi_signals_diaginf.pm";
    require $path . "diaxdi_signals_rules_variable.pm";
    require $path . "diaxdi_signals_rules_virtuals.pm";
    require $path . "diaxdi_signals_rules_compu.pm"; 
    require $path . "diaxdi_signals_rules_implement.pm";
    require $path . "diaxdi_lib.pm";
	require $path . "diaxdi_signals_rules_bitcombiner.pm";
	require $path . "diaxdi_signals_rules_array.pm";

    return;
}


#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

__END__

# POD Documentation
