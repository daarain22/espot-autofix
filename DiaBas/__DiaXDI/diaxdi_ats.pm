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

package DIAXDI_ATS;

#-- pragmas and packages
use strict;
use warnings;

our $VERSION = 1.06;

#-- global variables
my $lib             = undef;    
my $rules           = undef;
my $diaxdi2diaginf  = undef;
my $path            = undef;

=for nobody
MAIN:
{
	use diaxdi_testdata;
	my $data = diaxdi_testdata->new();
    ReqLib();

    my $lib             = diaxdi_lib        ->new();    
    my $rules           = diaxdi_ats_rules  ->new($lib);
    my $diaxdi2diaginf  = diaxdi_ats_diaginf->new($lib, $rules);

    $lib->PrintAvailable(1);   #allow calls to "print" function
    
    my $out_hp = $diaxdi2diaginf->Start($data->getAtsOkHref());

    $lib->Logprint("################ final ########################");
    $lib->show($out_hp);
    
    $lib->DumpHRef($out_hp, "C:\\xdi_work\\workspace\\Xdi2DigInf\\ats_dump.txt");

    #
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
    return qw(ATS);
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
    $path    = shift;

    ReqLib();

    $lib             = diaxdi_lib           ->new();    
    $rules           = diaxdi_ats_rules     ->new($lib);
    $diaxdi2diaginf  = diaxdi_ats_diaginf   ->new($lib, $rules);

    return $diaxdi2diaginf->Start($hash_hp);
}

sub ReqLib
{
    unless(defined $path)
    {
        $path = q{};
    }

    require $path . 'diaxdi_ats_diaginf.pm';
    require $path . 'diaxdi_ats_rules.pm';
    require $path . 'diaxdi_lib.pm';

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
