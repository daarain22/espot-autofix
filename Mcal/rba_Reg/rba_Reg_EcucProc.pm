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

####################################################################################################
# rba_Reg - Configuration
#
# Author: Shanmuga Velan Nagarathinam (RBEI/EAR4Z)
####################################################################################################

package rba_Reg_EcucProc;

use strict;
use conf_process;
use warnings;
####################################################################################################
# Subroutine Name   : Forward
#
# Description       : This routine pushes base addresses of all modules of currently active machine
#                     to BDOM.
# Parameters        : $_[2] Path of the same file passed by process step
#
####################################################################################################
sub Forward
{
    my $Self_Directory_s = $_[2]; #Path of rba_Reg_EcucProc.pm file

    #Variables to be used for forming file name(Machine type specific files).
    my $Variant_File_s;
    my @Variants_a;

    #Variable to hold machine type info
    my $ecucCpuType_s = GetCpuInfo();

    #base address container
    my $BaseAddr_ph = {};

    #Forming perl package name from machine type.
    #For example "rba_Reg_Ifx_Dev3_Pre" is perl Package for IFX_DEV3_PRE
    $Variant_File_s = $ecucCpuType_s;
    $Variant_File_s =~ s/^MCU_RB_//;
    $Variant_File_s =~ s/_UC1//;
    $Variant_File_s = lc($Variant_File_s);
    @Variants_a     = split(/_/, $Variant_File_s);
    $Variant_File_s = join("_", map (ucfirst($_), @Variants_a));
    $Variant_File_s = 'rba_Reg_' . $Variant_File_s;

    #Loading perl package for currently active machine type
    require $Self_Directory_s . "\\" . $Variant_File_s . '.pm';

    #Collecting base address info via GetBaseAddress API.
    $BaseAddr_ph = $Variant_File_s->GetBaseAddress();

    #Converting base address container to pushable format.
    $BaseAddr_ph = ConvertHash($BaseAddr_ph);

    #push base address info to BDOM
    conf_process::Push("rba_Reg",
                       ["rba_Reg"],
                       $BaseAddr_ph,
                       '/RB/RBA/rba_Reg/EcucModuleDefs');
}

####################################################################################################
# Subroutine Name   : ConvertHash
#
# Description       : This routine converts the base adddress database details to pushable format.
#                     Rules have been defined in paramdef file and based on the rules, structure has to be modified.
# Parameters        : $_[0] Perl Structure to be converted
#
####################################################################################################
sub ConvertHash
{
    my $TobeConverted_ph = $_[0]; #Hash to be converted
    my $ReturnHash_ph = {};       #Hash to be updated with push content
    my @Content_a;

    if((exists $TobeConverted_ph->{'BaseAddr'}) && ref $TobeConverted_ph->{'BaseAddr'} eq "ARRAY" )
    {
        foreach my $Parent_s (@{$TobeConverted_ph->{'BaseAddr'}})
        {
            my @Parent_a = keys (%{$Parent_s});
            foreach my $Element_s (@{$Parent_s->{$Parent_a[0]}})
            {
                my @Module_a = each(%{$Element_s});
                push(@Content_a, { "rba_Reg_Module__KEY"     => { "content" => $Module_a[0] },
                                   "rba_Reg_Module_BaseAddr" => { "content" => $Module_a[1] } });
            }

        }
    }
    else
    {
        conf_process::Exit("No Perl Package or Configuration exists for currently active Machine Type");
    }

    $ReturnHash_ph = { "rba_Reg__KEY"   => { "content" => "rba_Reg" },
                       "rba_Reg_Module" => \@Content_a };

    return $ReturnHash_ph;
}

####################################################################################################
# Subroutine Name   : GetCpuInfo
#
# Description       : This routine reads and returns the machine type info from Mcu Configuration.
#
# Parameters        : None
#
####################################################################################################
sub GetCpuInfo
{
    my $machine_type_s;
    my $ecucMcu_ph = conf_process::Pop('Mcu');

    if(exists $ecucMcu_ph->{McuRbCpuInformation})
    {
        $machine_type_s = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content};
    }
    else
    {
        conf_process::Exit("No MachineType Info found in configuration")
    }

    return $machine_type_s;
}

{
    1;
}
