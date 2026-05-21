#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#
####################################################################################################
#
#   sub Forward      - forward  data to other modules
#   sub Generate     - generate files
#
#   sub Action       - run forward or generate action
#
#   sub Push         - wrapper of conf_process::Push
#
#   sub eval_nonPB   - generate output for non pb dependent data
#   sub eval_glob    - main function generate content for PBcfg.c/.h
#
#   sub DumpLocalHash
#   sub DumpLocalArray
#
#####################################################################################################
package rba_IoExtFscSrv_EcucProc;

use strict;
use warnings;
use conf_process;
use Data::Dumper;
use Storable qw(dclone);        # contains the function for recursive copy of deep data storages


#---------------------------------------------------------------------------------------------------
#  Forward  -  wrapper of action with FORWARD
#---------------------------------------------------------------------------------------------------
sub Forward
{
    # set global action indicator
    Action( $_[0] , $_[1] , $_[2] , "FORWARD" );
}
#---------------------------------------------------------------------------------------------------
#  Generate  -  wrapper of action with GENERATE_FULL
#---------------------------------------------------------------------------------------------------
sub Generate_Full
{
    # set global action indicator to generate files by using full config (-> dram #defines)
    Action( $_[0] , $_[1] , $_[2] , "GENERATE_FULL"  );
}
#---------------------------------------------------------------------------------------------------
#  Generate  -  wrapper of action with GENERATE
#---------------------------------------------------------------------------------------------------
sub Generate
{
    # set global action indicator to generate files by using unique config (all other)
    Action( $_[0] , $_[1] , $_[2] , "GENERATE"  );
}

#---------------------------------------------------------------------------------------------------
#  Push  -  wrapper of conf_process::Push
#---------------------------------------------------------------------------------------------------
sub Push
{
    my $pushSRC_s  = $_[0];
    my $pushDST_pa = $_[1];
    my $hash_ph    = $_[2];
    my $def_s      = $_[3];
    my $Dir_s      = $_[4];

    #-----------------------------------------------
    # first dump the push date into a file
    #-----------------------------------------------
    my $pushfile_s = $Dir_s.'rba_IoExtFscSrv_Push.txt';
    my $dumper;

    open (DUMP, ">>" . $pushfile_s) or conf_process::Exit("Cannot create pushfile : ".$pushfile_s);
    $dumper = Data::Dumper->new([\%{$hash_ph}], ["*Var"]);
    $dumper->Sortkeys(1);
    $dumper->Indent(3);

    print DUMP "#"."*" x (150)."\n";
    print DUMP "#SRC :".$pushSRC_s."\n";
    print DUMP "#DST :".join(",",@{$pushDST_pa})."\n";
    print DUMP "#DEF :".$def_s."\n";
    print DUMP "#DAT :\n".$dumper->Dump;
    close DUMP;
    #-----------------------------------------------
    # second do the real push
    #-----------------------------------------------
    conf_process::Push( $pushSRC_s , $pushDST_pa , $hash_ph ,$def_s );
}

#---------------------------------------------------------------------------------------------------
#  Action
#
# 1 evaluate container rba_IoExtFscSrv_General -> not postbuild dependent
# 2 Make some global stuff ( e.g. device type , device count , clock, diag)
# 3 handle functional abstraction
# 4 Make the Dramblock
# 5 Make the microcode
# 6 Make the registers
# 7 Make the spi stuff (generate spi sequences, provide read/write interfaces)
# 8 generate XML file fore each config set
#
#---------------------------------------------------------------------------------------------------
sub Action
{
    #-------------------------------------------------------------------------------------------
    # setup the database beginning with the path names and the rules
    #-------------------------------------------------------------------------------------------
    my %DB_h =
    (
        action  => $_[3], # current action
        dir =>
        {
            csources        => $_[1][0],
            headers         => $_[1][1],
            logs            => $_[1][5],
            reports         => $_[1][6],
            dumps           => $_[1][7],
            scripts         => $_[2],
        },
        rules =>
        {
            #-------------------------------------------------------------------------------------------
            # DebugCallback = enable - measure the time of the several callbacks of methods,....
            #                          1)need more RAM resources
            #                          2)calculate the current callback time and also the worst callback time
            #-------------------------------------------------------------------------------------------
            DebugCallback   => "disable",
            #-------------------------------------------------------------------------------------------
            # DebugSpi = enable - move all TX/RX SPI buffer into RAM
            #                     1)need extremely more RAM resources
            #                     2)all SPI TX buffer can be changed by debugger
            #                     2)all SPI RX buffer are visible by debugger
            #-------------------------------------------------------------------------------------------
            DebugSpi        => "disable",
            Cipher          => "on",           # on,       off    ( off-> danger - security risk )
            CleanUp         => "full",         # full,     no     ( no -> many report files and temp files available
            ClkMissDrv      => "disable",      # disable,  enable ( enable -> danger driver still active in case of missing clock)
            ClkPllSpread    => "off",          # off,      on
            #-------------------------------------------------------------------------------------------
            # RegLock = off - reduce the security because all registers can be overwritten during runtime
            #                 1)the register LOCK bit will not set
            #                   !! if also the RegMon = disable the register are open for wrong usage
            #                 2)remove jobs which are used to unlock/lock register (e.g. inside tht St1,St2,St3 sequences
            #                 3)provide a #define to adapt the c-code which are access the changes SPI sequences
            #-------------------------------------------------------------------------------------------
            RegLock         => "on",           # on,       off ( off-> danger - security risk )
            #-------------------------------------------------------------------------------------------
            # SpiProtocolMode = B - command byte must be always first byte of a spi channel and the
            #                       the length in the command byte must fit to the transfer length of the spi channel
            #                   A - no check against the spi channel transmission length is done.
            #                       command is complete after number of transmitted words which are given by the command byte
            #                       independent of of the spi channel.
            #                       1)the MODE A will be set
            #                       2)merge all jobs of the STA sequence to one large job (less resources)
            #                       3)create a #define to adapt the c-code which access the changed SPI sequences
            #-------------------------------------------------------------------------------------------
            SpiProtocolMode => "B",            # B,        A ( A -> danger - security risk )
            #-------------------------------------------------------------------------------------------
            # PeriMon = disable - reduce the security
            #                     1)the module did not participate with the Peripheral monitoring
            #                     2)remove all used resources
            #-------------------------------------------------------------------------------------------
            PeriMon         => "enable",       # enable,   disable ( disable -> danger - security risk )
            #-------------------------------------------------------------------------------------------
            # RegMon = disable - reduce the security
            #                    1)the module did not check the register against changes
            #                      !! if also the RegLock = off the register are open for wrong usage
            #                    2)remove all used resources
            #-------------------------------------------------------------------------------------------
            RegMon          => "enable",       # enable,   disable ( disable -> danger - security risk )
            #-------------------------------------------------------------------------------------------
            # Silicon3325 = select which silicon will be supported
            #                    A  - only A silicon is supported ( old chip, cipher 0 )
            #                    C  - only C silicon is supported ( new chip, cipher 3 )
            #                    AC - during a transition period of 12 month it is possible to support both silicon steps in parallel
            #                         During ini phase it will be decided which INIcode and INIregister sequence is used
            #                         This need double FLASH for the INIcode and the INIregister sequences
            #-------------------------------------------------------------------------------------------
            Silicon3325     => "AC",       # A ,AC ,C
        },
        poweruser =>
        {
            # for poweruser there will be some more report files available
            ccl2fe          => "FscSrv",
            jsc1fe          => "FscInjs",
            zam1fe          => "FscDcdc",
            lenzsi          => "FscQcv",
            lad2fe          => "FscInjs",
            tem7si          => "FscDosVlv",
            gnm1fe          => "FscSig",
        },
    );

    my $userid_s = Win32::LoginName;
    $DB_h{userid} = $userid_s;

    if (exists $DB_h{poweruser}{$userid_s})
    {
        $DB_h{rules}{CleanUp} = "no";
    }

    my %xfile_h = ();

    my $hFileCfg_s = "".
                "/*<RBHead>                                                                                           \n".
                " *************************************************************************************************** \n".
                " * COPYRIGHT RESERVED, Robert Bosch GmbH. All rights reserved.                                       \n".
                " * The reproduction, distribution and utilization of this document as well as the communication of   \n".
                " * its contents to others without explicit authorization is prohibited.                              \n".
                " * Offenders will be held liable for the payment of damages.                                         \n".
                " *                                                                                                   \n".
                " * All rights reserved in the event of the grant of a patent, utility model or design.               \n".
                " *                                                                                                   \n".
                " *************************************************************************************************** \n".
                " </RBHead>*/                                                                                         \n".
                "                                                                                                     \n".
                "#ifndef RBA_IOEXTFSCSRV_CFG_H                                                                        \n".
                "#define RBA_IOEXTFSCSRV_CFG_H                                                                        \n".
                "                                                                                                     \n".
                "/*------------------------------------------------------------------------------------------------*/ \n".
                "/* This define enable the driver                                                                  */ \n".
                "/*------------------------------------------------------------------------------------------------*/ \n".
                "#define RBA_IOEXTFSCSRV_ACTIVE                                                                       \n".
                "                                                                                                     \n".
                "                                                                                                     \n".
                "#define RBA_IOEXTFSCSRV_CFG_PERIMON_".(uc $DB_h{rules}{PeriMon})."                                   \n".
                "#define RBA_IOEXTFSCSRV_CFG_REGMON_".(uc $DB_h{rules}{RegMon})."                                     \n".
                "#define RBA_IOEXTFSCSRV_CFG_DEBUG_SPI_".(uc $DB_h{rules}{DebugSpi})."                                \n".
                "#define RBA_IOEXTFSCSRV_CFG_DEBUG_CALLBACK_".(uc $DB_h{rules}{DebugCallback})."                      \n".
                "#define RBA_IOEXTFSCSRV_CFG_REGLOCK_".(uc $DB_h{rules}{RegLock})."                                   \n".
                "#define RBA_IOEXTFSCSRV_CFG_SPIMODE_".(uc $DB_h{rules}{SpiProtocolMode})."                           \n".
                "#define RBA_IOEXTFSCSRV_CFG_SILICON3325_".(uc $DB_h{rules}{Silicon3325})."                           \n".
                "                                                                                                     \n".
                "</NONPB_DEFINES/>                                                                                    \n".
                "                                                                                                     \n".
                "</DRAM_DEFINES/>                                                                                     \n".
                "                                                                                                     \n".
                "/* RBA_IOEXTFSCSRV_CFG_H */                                                                          \n".
                "#endif                                                                                               \n";

    my $hFilePbCfg_s = "".
                "/*<RBHead>                                                                                           \n".
                " *************************************************************************************************** \n".
                " * COPYRIGHT RESERVED, Robert Bosch GmbH. All rights reserved.                                       \n".
                " * The reproduction, distribution and utilization of this document as well as the communication of   \n".
                " * its contents to others without explicit authorization is prohibited.                              \n".
                " * Offenders will be held liable for the payment of damages.                                         \n".
                " *                                                                                                   \n".
                " * All rights reserved in the event of the grant of a patent, utility model or design.               \n".
                " *                                                                                                   \n".
                " *************************************************************************************************** \n".
                " </RBHead>*/                                                                                         \n".
                "                                                                                                     \n".
                "#ifndef RBA_IOEXTFSCSRV_PBCFG_H                                                                      \n".
                "#define RBA_IOEXTFSCSRV_PBCFG_H                                                                      \n".
                "                                                                                                     \n".
                "</GLOBAL_DEFINES/>                                                                                   \n".
                "                                                                                                     \n".
                "</FUNCTIONAL_DEFINES/>                                                                               \n".
                "                                                                                                     \n".
                "</REGISTER_DEFINES/>                                                                                 \n".
                "                                                                                                     \n".
                "</MICROCODE_DEFINES/>                                                                                \n".
                "                                                                                                     \n".
                "</SPI_DEFINES/>                                                                                      \n".
                "                                                                                                     \n".
                "/* RBA_IOEXTFSCSRV_PBCFG_H */                                                                        \n".
                "#endif                                                                                               \n";

    my $cFilePbCfg_s = "".
                "/*<RBHead>                                                                                           \n".
                " *************************************************************************************************** \n".
                " * COPYRIGHT RESERVED, Robert Bosch GmbH. All rights reserved.                                       \n".
                " * The reproduction, distribution and utilization of this document as well as the communication of   \n".
                " * its contents to others without explicit authorization is prohibited.                              \n".
                " * Offenders will be held liable for the payment of damages.                                         \n".
                " *                                                                                                   \n".
                " * All rights reserved in the event of the grant of a patent, utility model or design.               \n".
                " *                                                                                                   \n".
                " *************************************************************************************************** \n".
                " </RBHead>*/                                                                                         \n".
                "                                                                                                     \n".
                "/*                                                                                                   \n".
                " *************************************************************************************************** \n".
                " * Includes                                                                                          \n".
                " *************************************************************************************************** \n".
                " */                                                                                                  \n".
                "                                                                                                     \n".
                "#include \"rba_IoExtFscSrv.h\"                                                                       \n".
                "#include \"rba_IoExtFscSrv_Prv.h\"                                                                   \n".
                "                                                                                                     \n".
                "                                                                                                     \n".
                "/*                                                                                                   \n".
                " *************************************************************************************************** \n".
                " * Variables                                                                                         \n".
                " *************************************************************************************************** \n".
                " */                                                                                                  \n".
                "                                                                                                     \n".
                "</GLOBAL_DECLERATION/>                                                                               \n".
                "                                                                                                     \n".
                "</FUNCTIONAL_DECLERATION/>                                                                           \n".
                "                                                                                                     \n".
                "</DRAM_DECLERATION/>                                                                                 \n".
                "                                                                                                     \n".
                "</MICROCODE_DECLERATION/>                                                                            \n".
                "                                                                                                     \n".
                "</REGISTER_DECLERATION/>                                                                             \n".
                "                                                                                                     \n".
                "</SPI_DECLERATION/>                                                                                  \n".
                "                                                                                                     \n";

    my $rFile_s = " ".
                "/*<RBHead>                                                                                           \n".
                " *************************************************************************************************** \n".
                " * COPYRIGHT RESERVED, Robert Bosch GmbH. All rights reserved.                                       \n".
                " * The reproduction, distribution and utilization of this document as well as the communication of   \n".
                " * its contents to others without explicit authorization is prohibited.                              \n".
                " * Offenders will be held liable for the payment of damages.                                         \n".
                " *                                                                                                   \n".
                " * All rights reserved in the event of the grant of a patent, utility model or design.               \n".
                " *                                                                                                   \n".
                " *************************************************************************************************** \n".
                "                                                                                                     \n".
                " *************************************************************************************************** \n".
                " *  CONTENT:                                                                                         \n".
                " *                                                                                                   \n".
                " *    GLOBAL_REPORT     - show global related configuration                                          \n".
                " *    FUNCTIONAL_REPORT - show function abstraction related configuration                            \n".
                " *     - eval_Seq                                                                                    \n".
                " *     - eval_BoostComp                                                                              \n".
                " *     - eval_CurrComp                                                                               \n".
                " *     - eval_Driver                                                                                 \n".
                " *     - eval_Flag                                                                                   \n".
                " *     - eval_MeasFunc                                                                               \n".
                " *     - eval_Oa                                                                                     \n".
                " *    DRAM_REPORT       - show dram related configuration                                            \n".
                " *    MICROCODE_REPORT  - show microcode related configuration                                       \n".
                " *     - overview                                                                                    \n".
                " *     - source_file_start                                                                           \n".
                " *     - source_file_end                                                                             \n".
                " *    REGISTER_REPORT   - show register related configuration                                        \n".
                " *    SPI_REPORT        - show spi related configuration                                             \n".
                " *     - Method_Configuration                                                                        \n".
                " *                                                                                                   \n".
                " *************************************************************************************************** \n".
                "                                                                                                     \n".
                "-----------------------------------------------------------------------------------------------------\n".
                "  NONPB_REPORT                                                                                       \n".
                "-----------------------------------------------------------------------------------------------------\n".
                "</NONPB_REPORT/>                                                                                     \n".
                "                                                                                                     \n".
                "-----------------------------------------------------------------------------------------------------\n".
                "  GLOBAL_REPORT                                                                                      \n".
                "-----------------------------------------------------------------------------------------------------\n".
                "</GLOBAL_REPORT/>                                                                                    \n".
                "                                                                                                     \n".
                "-----------------------------------------------------------------------------------------------------\n".
                "  FUNCTIONAL_REPORT                                                                                  \n".
                "-----------------------------------------------------------------------------------------------------\n".
                "</FUNCTIONAL_REPORT/>                                                                                \n".
                "                                                                                                     \n".
                "-----------------------------------------------------------------------------------------------------\n".
                " DRAM_REPORT                                                                                         \n".
                "-----------------------------------------------------------------------------------------------------\n".
                "</DRAM_REPORT/>                                                                                      \n".
                "                                                                                                     \n".
                "-----------------------------------------------------------------------------------------------------\n".
                "  MICROCODE_REPORT                                                                                   \n".
                "-----------------------------------------------------------------------------------------------------\n".
                "</MICROCODE_REPORT/>                                                                                 \n".
                "                                                                                                     \n".
                "-----------------------------------------------------------------------------------------------------\n".
                "  REGISTER_REPORT                                                                                    \n".
                "-----------------------------------------------------------------------------------------------------\n".
                "</REGISTER_REPORT/>                                                                                  \n".
                "                                                                                                     \n".
                "-----------------------------------------------------------------------------------------------------\n".
                "  SPI_REPORT                                                                                         \n".
                "-----------------------------------------------------------------------------------------------------\n".
                "</SPI_REPORT/>                                                                                       \n".
                "                                                                                                     \n";
    my $xFile_s = "";

    ####################################################################################################

    #-------------------------------------------------------------------------------------------
    conf_process::Log("Starting rba_IoExtFscSrv_Action[".$DB_h{action}."] ");

    #-------------------------------------------------------------------------------------------
    # Get the ECUC values for this module
    #-------------------------------------------------------------------------------------------
    my $ECUC_ph = conf_process::Pop("rba_IoExtFscSrv");

    #-------------------------------------------------------------------------------------------
    # require all sub perl scripts
    #-------------------------------------------------------------------------------------------
    require($DB_h{dir}{scripts}.'rba_IoExtFscSrv_Functional.pm');
    require($DB_h{dir}{scripts}.'rba_IoExtFscSrv_Microcode.pm');
    require($DB_h{dir}{scripts}.'rba_IoExtFscSrv_Library.pm');
    require($DB_h{dir}{scripts}.'rba_IoExtFscSrv_Spi.pm');
    require($DB_h{dir}{scripts}.'rba_IoExtFscSrv_Dramblock.pm');
    require($DB_h{dir}{scripts}.'rba_IoExtFscSrv_Registers.pm');

    #-------------------------------------------------------------------------------------------
    # Reduce ECUC values to a set of unique configuration sets ( only during GENERATE action )
    #-------------------------------------------------------------------------------------------
    if ( $DB_h{action} eq "GENERATE" )
    {
        #-------------------------------------------------------------------------------------------
        # check availability of the configuration container
        #
        # we only process the configuration data if there is a container rba_IoExtFscSrv_ConfigSet
        # otherwise it is a NULL configuration and we setup a NULL driver
        #
        #-------------------------------------------------------------------------------------------
        if (  ( defined $ECUC_ph )
            &&( exists  $ECUC_ph->{rba_IoExtFscSrv_ConfigSet} )
           )
        {
            # get a copy of the config data for reference
            my $ECUCall_ph = dclone ( $ECUC_ph );

            #remove all configuration sets - later one the unique one will be added again
            delete $ECUC_ph->{rba_IoExtFscSrv_ConfigSet};

            $DB_h{CfgAsso} = conf_process::GetPbDataSetUniqueList( $ECUCall_ph->{rba_IoExtFscSrv_ConfigSet} ); #exclude list is second parameter

            foreach my $CfgElement_s (sort keys %{$DB_h{CfgAsso}})
            {
                #search the array element which hold this unique element
                foreach my $currentCfg_ph ( @{$ECUCall_ph->{rba_IoExtFscSrv_ConfigSet}} )
                {
                    if ( $CfgElement_s eq $currentCfg_ph->{rba_IoExtFscSrv_ConfigSet__KEY}{content} )
                    {
                        # add this unique configuration set
                        push (@{$ECUC_ph->{rba_IoExtFscSrv_ConfigSet}} , $currentCfg_ph);
                    }
                }
            }
        }
    }

    #-------------------------------------------------------------------------------------------
    # Dump the raw ECUC values for FORWARD and GENERATE
    #-------------------------------------------------------------------------------------------
    if (   ( $DB_h{action} eq "FORWARD" )
         ||( $DB_h{action} eq "GENERATE" )
       )
    {
        DumpLocalHash( $DB_h{dir}{dumps}."rba_IoExtFscSrv_Pop_".$DB_h{action}.".txt", $ECUC_ph );
    }
    #-------------------------------------------------------------------------------------------
    # setup empty file which later on filed with push data for FORWARD
    #-------------------------------------------------------------------------------------------
    if ( $DB_h{action} eq "FORWARD" )
    {
        conf_process::GenerateFile($DB_h{dir}{reports}."rba_IoExtFscSrv_Push.txt", "**");
    }
    #-------------------------------------------------------------------------------------------
    # check availability of the configuration container
    #
    # we only process the configuration data if there is a container rba_IoExtFscSrv_ConfigSet
    # otherwise it is a NULL configuration and we setup a NULL driver
    #
    #-------------------------------------------------------------------------------------------
    if (  ( defined $ECUC_ph )
        &&( exists  $ECUC_ph->{rba_IoExtFscSrv_ConfigSet} )
       )
    {
        #-------------------------------------------------------------------------------------------
        # 1 evaluate container rba_IoExtFscSrv_General -> not postbuild dependent
        #-------------------------------------------------------------------------------------------
        my ( $nonpb_h, $nonpb_r) = eval_nonPB($ECUC_ph, \%DB_h );
        $hFileCfg_s   =~ s/<\/NONPB_DEFINES\/>/$nonpb_h/g;
        $rFile_s      =~ s/<\/NONPB_REPORT\/>/$nonpb_r/g;

        #-------------------------------------------------------------------------------------------
        # 2 Make some global stuff ( e.g. device type , device count , clock, diag)
        #-------------------------------------------------------------------------------------------
        my ($glob_c, $glob_h, $glob_r) = eval_glob($ECUC_ph, \%DB_h );
        $cFilePbCfg_s =~ s/<\/GLOBAL_DECLERATION\/>/$glob_c/g;
        $hFilePbCfg_s =~ s/<\/GLOBAL_DEFINES\/>/$glob_h/g;
        $rFile_s      =~ s/<\/GLOBAL_REPORT\/>/$glob_r/g;

        #-------------------------------------------------------------------------------------------
        # 3 handle functional abstraction
        #-------------------------------------------------------------------------------------------
        my $FuncDec_s;
        my $FuncDef_s;
        my $FuncRep_s;

        # 2  rba_IoExtFscSrv_Seq - single configuration tags
        my ($SeqDec_s, $SeqDef_s, $SeqRep_s) = rba_IoExtFscSrv_Functional::eval_Seq($ECUC_ph, \%DB_h );
        $FuncDec_s .= $SeqDec_s;
        $FuncDef_s .= $SeqDef_s;
        $FuncRep_s .= $SeqRep_s;
        # 2a  rba_IoExtFscSrv_BoostComp
        my ($BoostCompDec_s, $BoostCompDef_s, $BoostCompRep_s) = rba_IoExtFscSrv_Functional::eval_BoostComp($ECUC_ph, \%DB_h );
        $FuncDec_s .= $BoostCompDec_s;
        $FuncDef_s .= $BoostCompDef_s;
        $FuncRep_s .= $BoostCompRep_s;
        # 2b rba_IoExtFscSrv_CurrComp,
        my ($CurrCompDec_s, $CurrCompDef_s, $CurrCompRep_s) = rba_IoExtFscSrv_Functional::eval_CurrComp($ECUC_ph, \%DB_h );
        $FuncDec_s .= $CurrCompDec_s;
        $FuncDef_s .= $CurrCompDef_s;
        $FuncRep_s .= $CurrCompRep_s;
        # 2c rba_IoExtFscSrv_Driver,
        my ($DriverDec_s, $DriverDef_s, $DriverRep_s) = rba_IoExtFscSrv_Functional::eval_Driver($ECUC_ph, \%DB_h );
        $FuncDec_s .= $DriverDec_s;
        $FuncDef_s .= $DriverDef_s;
        $FuncRep_s .= $DriverRep_s;
        # 2d rba_IoExtFscSrv_Flag,
        my ($FlagDec_s, $FlagDef_s, $FlagRep_s) = rba_IoExtFscSrv_Functional::eval_Flag($ECUC_ph, \%DB_h );
        $FuncDec_s .= $FlagDec_s;
        $FuncDef_s .= $FlagDef_s;
        $FuncRep_s .= $FlagRep_s;
        # 2e rba_IoExtFscSrv_MeasFunc,
        my ($MeasFuncDec_s, $MeasFuncDef_s, $MeasFuncRep_s) = rba_IoExtFscSrv_Functional::eval_MeasFunc($ECUC_ph, \%DB_h );
        $FuncDec_s .= $MeasFuncDec_s;
        $FuncDef_s .= $MeasFuncDef_s;
        $FuncRep_s .= $MeasFuncRep_s;
        # 2f rba_IoExtFscSrv_Oa,
        my ($OaDec_s, $OaDef_s, $OaRep_s) = rba_IoExtFscSrv_Functional::eval_Oa($ECUC_ph, \%DB_h );
        $FuncDec_s .= $OaDec_s;
        $FuncDef_s .= $OaDef_s;
        $FuncRep_s .= $OaRep_s;

        $cFilePbCfg_s =~ s/<\/FUNCTIONAL_DECLERATION\/>/$FuncDec_s/g;
        $hFilePbCfg_s =~ s/<\/FUNCTIONAL_DEFINES\/>/$FuncDef_s/g;
        $rFile_s      =~ s/<\/FUNCTIONAL_REPORT\/>/$FuncRep_s/g;

        #-------------------------------------------------------------------------------------------
        # 4 Make the Dramblock
        #-------------------------------------------------------------------------------------------
        my ($DramDec_s, $DramDef_s, $DramRep_s) = rba_IoExtFscSrv_Dramblock::eval_Dramblock( $ECUC_ph, \%DB_h );

        $cFilePbCfg_s =~ s/<\/DRAM_DECLERATION\/>/$DramDec_s/g;
        $hFileCfg_s   =~ s/<\/DRAM_DEFINES\/>/$DramDef_s/g;
        $rFile_s      =~ s/<\/DRAM_REPORT\/>/$DramRep_s/g;

        #-------------------------------------------------------------------------------------------
        # 5 Make the microcode
        #-------------------------------------------------------------------------------------------
        my ($CodeDec_s, $CodeDef_s, $CodeRep_s) = rba_IoExtFscSrv_Microcode::eval_Code( $ECUC_ph, \%DB_h );

        $cFilePbCfg_s =~ s/<\/MICROCODE_DECLERATION\/>/$CodeDec_s/g;
        $hFilePbCfg_s =~ s/<\/MICROCODE_DEFINES\/>/$CodeDef_s/g;
        $rFile_s      =~ s/<\/MICROCODE_REPORT\/>/$CodeRep_s/g;

        #-------------------------------------------------------------------------------------------
        # 6 Make the registers
        #-------------------------------------------------------------------------------------------
        my ($RegisterDec_s, $RegisterDef_s, $RegisterRep_s) = rba_IoExtFscSrv_Registers::eval_register( $ECUC_ph, \%DB_h, \%xfile_h );
        $cFilePbCfg_s =~ s/<\/REGISTER_DECLERATION\/>/$RegisterDec_s/g;
        $hFilePbCfg_s =~ s/<\/REGISTER_DEFINES\/>/$RegisterDef_s/g;
        $rFile_s      =~ s/<\/REGISTER_REPORT\/>/$RegisterRep_s/g;

        #-------------------------------------------------------------------------------------------
        # 7 Make the spi stuff (generate spi sequences, provide read/write interfaces)
        #-------------------------------------------------------------------------------------------
        my ($SpiDec_s, $SpiDef_s, $SpiRep_s) = rba_IoExtFscSrv_Spi::eval_spi( $ECUC_ph, \%DB_h );

        $cFilePbCfg_s =~ s/<\/SPI_DECLERATION\/>/$SpiDec_s/g;
        $hFilePbCfg_s =~ s/<\/SPI_DEFINES\/>/$SpiDef_s/g;
        $rFile_s      =~ s/<\/SPI_REPORT\/>/$SpiRep_s/g;

        #-------------------------------------------------------------------------------------------
        # 8 generate parameter XML file
        #   The generation of the is file must done the central file
        #   because the data not complete inside the sub perl scripts
        #
        #-------------------------------------------------------------------------------------------
        $xFile_s  = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
        $xFile_s .= "<DGDI-CFGS>\n";
        foreach my $CfgIdx_s ( sort keys %{$DB_h{datCfg}} )
        {
           $xFile_s .= "    <DGDI-CFG name=\"".$DB_h{datCfg}{$CfgIdx_s}{CfgNameExt}."\">\n".
                       $DB_h{datCfg}{$CfgIdx_s}{xmlcode}.  # filled by rba_IoExtFscSrv_Micocode.pm
                       $DB_h{datCfg}{$CfgIdx_s}{xmlreg}.   # filled by rba_IoExtFscSrv_Registers.pm
                       $DB_h{datCfg}{$CfgIdx_s}{xmldram}.  # filled by rba_IoExtFscSrv_Dramblock.pm
                       "    </DGDI-CFG>\n";
        }
        $xFile_s .= "</DGDI-CFGS>\n";
    }
    else
    {
        # clear all auto generated files driver uses no resources
        my $empty_s = "/*------------------------------------------------------------*/\n".
                      "/*    sorry no          rba_IoExtFscSrv                       */\n".
                      "/*                                                            */\n".
                      "/*------------------------------------------------------------*/\n";
        $rFile_s       = $empty_s;
        $cFilePbCfg_s  = $empty_s;
        $hFilePbCfg_s  = $empty_s;
        $xFile_s       = $empty_s;
        $hFileCfg_s    = $empty_s.
                      "/*------------------------------------------------------------*/\n".
                      "/* following typedefs needed always from higher fsc modules   */\n".
                      "/* so create a dummy to avoid compiler errors in this modules */\n".
                      "/*------------------------------------------------------------*/\n".
                      "#ifndef RBA_IOEXTFSCSRV_CFG_H                                   \n".
                      "#define RBA_IOEXTFSCSRV_CFG_H                                   \n".
                      "                                                                \n".
                      "typedef enum                                                    \n".
                      "{                                                               \n".
                      "    rba_IoExtFscSrv_Diag_NULL                                   \n".
                      "}rba_IoExtFscSrv_DiagId_ten;                                    \n".
                      "                                                                \n".
                      "typedef enum                                                    \n".
                      "{                                                               \n".
                      "    rba_IoExtFscSrv_Method_NULL                                 \n".
                      "} rba_IoExtFscSrv_MethodId_ten;                                 \n".
                      "                                                                \n".
                      "/* RBA_IOEXTFSCSRV_CFG_H */                                     \n".
                      "#endif                                                          \n";
    }

    # ------------------------------------------------------------------------------------------
    # dump the internal database
    # ------------------------------------------------------------------------------------------
    DumpLocalHash( $DB_h{dir}{dumps}."rba_IoExtFscSrv_DB_".$DB_h{action}.".txt", \%DB_h );

    if ( $DB_h{action} eq "GENERATE_FULL" )
    {
        conf_process::GenerateFile($DB_h{dir}{headers} ."rba_IoExtFscSrv_Cfg.h",          $hFileCfg_s);
    }

    if ( $DB_h{action} eq "GENERATE" )
    {
        conf_process::GenerateFile($DB_h{dir}{csources}."rba_IoExtFscSrv_PBcfg.c",        $cFilePbCfg_s);
        conf_process::GenerateFile($DB_h{dir}{headers} ."rba_IoExtFscSrv_PBcfg.h",        $hFilePbCfg_s);
        conf_process::GenerateFile($DB_h{dir}{reports} ."rba_IoExtFscSrv_Report.txt",     $rFile_s);
        conf_process::GenerateFile($DB_h{dir}{csources}."rba_IoExtFscSrv_Parameter.xml" , $xFile_s);
    }

    conf_process::Log("End rba_IoExtFscSrv_Action[".$DB_h{action}."] ");
}

#---------------------------------------------------------------------------------------------------
#
# eval_nonPB
#
# Does everything that is required in general
# --> setup rba_IoExtFscSrv_Pb_cas_s
#
# \param   [0] [in]     $ECUC_ph  - address of input config hash
#          [1] [in/out] $DB_ph    - address of internal database
#
# \return  $fileH_s - hold part which is used inside the rba_IoExtFscSrv_Cfg.h
#          $fileR_s - hold part which is used inside the report
#
# \push    rba_Reset
#---------------------------------------------------------------------------------------------------
sub eval_nonPB
{
    my ($ECUC_ph, $DB_ph) = @_;
    my $content_s;
    my $fileH_s = "";
    my $fileR_s = "";

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    $fileH_s .= "\n".
                "/*-----------------------------------------------------------------------------*/ \n".
                "/* GENERAL DEVICE Defines                                                      */ \n".
                "/*-----------------------------------------------------------------------------*/ \n";

    #-------------------------------------------------------------------------------------------
    # rba_IoExtFscSrv_DevErrorDetect (boolean)
    #-------------------------------------------------------------------------------------------
    if (!(exists $ECUC_ph->{rba_IoExtFscSrv_General}{rba_IoExtFscSrv_DevErrorDetect}))
    {
        conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_nonPB()       \n". ### error
                           "#                                                         \n". ### error
                           "# XML-Tag rba_IoExtFscSrv_DevErrorDetect is missing       \n". ### error
                           "#                                                         \n"  ### error
                          );                                                               ### error
    }
    if ( 1 == conf_process::GetBoolean($ECUC_ph->{rba_IoExtFscSrv_General}{rba_IoExtFscSrv_DevErrorDetect}{content}))
    {
        $DB_ph->{general}{DevErrorDetect} = "STD_ON";
    }
    else
    {
        $DB_ph->{general}{DevErrorDetect} = "STD_OFF";
    }
    $fileH_s .= "#define RBA_IOEXTFSCSRV_CFG_DEV_ERROR_DETECT  ".$DB_ph->{general}{DevErrorDetect}."\n";
    $fileR_s .= "RBA_IOEXTFSCSRV_CFG_DEV_ERROR_DETECT  ".$DB_ph->{general}{DevErrorDetect}."\n";

    #-------------------------------------------------------------------------------------------
    # rba_IoExtFscSrv_VersionInfoApi (boolean)
    #-------------------------------------------------------------------------------------------
    if (!(exists $ECUC_ph->{rba_IoExtFscSrv_General}{rba_IoExtFscSrv_VersionInfoApi}))
    {
        conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_nonPB()       \n". ### error
                           "#                                                         \n". ### error
                           "# XML-Tag rba_IoExtFscSrv_VersionInfoApi is missing       \n". ### error
                           "#                                                         \n"  ### error
                          );                                                               ### error
    }
    if ( 1 == conf_process::GetBoolean($ECUC_ph->{rba_IoExtFscSrv_General}{rba_IoExtFscSrv_VersionInfoApi}{content}))
    {
        $DB_ph->{general}{VersionInfoApi} = "STD_ON";
    }
    else
    {
        $DB_ph->{general}{VersionInfoApi} = "STD_OFF";
    }
    $fileH_s .= "#define RBA_IOEXTFSCSRV_CFG_VERSION_INFO_API  ".$DB_ph->{general}{VersionInfoApi}."\n";
    $fileR_s .= "RBA_IOEXTFSCSRV_CFG_VERSION_INFO_API  ".$DB_ph->{general}{DevErrorDetect}."\n";

    #-------------------------------------------------------------------------------------------
    # rba_IoExtFscSrv_SpiDrvStrngth (enumeration)
    #-------------------------------------------------------------------------------------------
    if (!(exists $ECUC_ph->{rba_IoExtFscSrv_General}{rba_IoExtFscSrv_SpiDrvStrngth}))
    {
        conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_nonPB()       \n". ### error
                           "#                                                         \n". ### error
                           "# XML-Tag rba_IoExtFscSrv_SpiDrvStrngth is missing        \n". ### error
                           "#                                                         \n"  ### error
                          );                                                               ### error
    }
    $content_s = $ECUC_ph->{rba_IoExtFscSrv_General}{rba_IoExtFscSrv_SpiDrvStrngth}{content};

    if (!(   ($content_s eq "slow")
          || ($content_s eq "fast"))
       )
    {
        conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_nonPB()       \n". ### error
                           "#                                                         \n". ### error
                           "# XML-Tag rba_IoExtFscSrv_SpiDrvStrngth hold wrong value  \n". ### error
                           "#                                                         \n". ### error
                           "# allowed : slow, fast                                    \n". ### error
                           "# wrong   : ".$content_s."                                \n". ### error
                           "#                                                         \n"  ### error
                          );                                                               ### error
    }
    $DB_ph->{general}{SpiDrvStrngth} = $content_s;

    $fileR_s .= "SPIDRIVERSTRENGTH  ".$DB_ph->{general}{SpiDrvStrngth}."\n";

    #-------------------------------------------------------------------------------------------
    # create some general device defines
    #-------------------------------------------------------------------------------------------

    my $deviceclock_s             = rba_IoExtFscSrv_Library::GetDeviceClock();
    my $sequencerclock_s          = rba_IoExtFscSrv_Library::GetSequencerClock();
    my $nanoSecondsPerTimerTick_s = 1000 / $sequencerclock_s;

    my $decimalPlaces_s = $nanoSecondsPerTimerTick_s - int($nanoSecondsPerTimerTick_s);
    if ( $decimalPlaces_s >= 0.5 )
    {
        # Round up
        $nanoSecondsPerTimerTick_s = int($nanoSecondsPerTimerTick_s) + 1;
    }
    else
    {
        # Round down
        $nanoSecondsPerTimerTick_s = int($nanoSecondsPerTimerTick_s);
    }

    $fileH_s .= "\n".
                "#define RBA_IOEXTFSCSRV_DEVICE_CLOCK              ".$deviceclock_s."u                    \n".
                "#define RBA_IOEXTFSCSRV_SEQUENCER_CLOCK           ".$sequencerclock_s."u                 \n".
                "#define RBA_IOEXTFSCSRV_DEVICE_CLOCK_PRESCALER    ".($deviceclock_s/$sequencerclock_s)."u\n".
                "#define RBA_IOEXTFSCSRV_NANOSECONDS_PER_TIMERTICK ".$nanoSecondsPerTimerTick_s."uL       \n".
                "                                                                                         \n";

    ################################################################################################
    #                                                                                              #
    #    RRRR  EEEEE  SSSS EEEEE TTTTT       IIIII DDD                                             #
    #    R   R E     S     E       T           I   D  D                                            #
    #    R   R E     S     E       T           I   D   D    - push reset config                    #
    #    RRRR  EEE    SSS  EEE     T   =====   I   D   D                                           #
    #    R R   E         S E       T           I   D   D                                           #
    #    R  R  E         S E       T           I   D  D                                            #
    #    R   R EEEEE SSSS  EEEEE   T         IIIII DDD                                             #
    #                                                                                              #
    #    the rba_reset component is not post build selectable.                                     #
    #    The reset vectors are the same for all config sets                                        #
    #                                                                                              #
    ################################################################################################
    if ( $DB_ph->{action} eq "FORWARD" )
    {
        rba_IoExtFscSrv_EcucProc::Push("rba_IoExtFscSrv",["rba_Reset"],
                           { rba_Reset__KEY   => {content => "rba_Reset"},
                             FileRef          => "rba_IoExtFscSrv_EcucProc.pm",
                             Module           => "rba_IoExtFscSrv",
                             rba_Reset_Config => {rba_Reset_Config__KEY => {content => "rba_Reset_Config"},
                                                  FileRef               => "rba_IoExtFscSrv_EcucProc.pm",
                                                  Module                => "rba_IoExtFscSrv",
                                                  rba_Reset_ConfData    => [( {rba_Reset_ConfData__KEY => {content => "RBA_RESET_RBA_IOEXTFSCSRV_SPI_ERROR_E"  },
                                                                               FileRef                 => "rba_IoExtFscSrv_EcucProc.pm",
                                                                               Module                  => "rba_IoExtFscSrv",
                                                                               rba_Reset_DemVis        => {content => "RBA_RESET_DEM_2"                        },
                                                                               rba_Reset_Desc          => {content => "restart after hanging spi communication"},
                                                                               rba_Reset_GrpId         => {content => "RBA_RESET_RBA_IOEXTFSCSRV_SPI_E"        },
                                                                               rba_Reset_HistBufVis    => {content => "true"                                   },
                                                                               rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"             },
                                                                              },
                                                                              {
                                                                               rba_Reset_ConfData__KEY => {content => "RBA_RESET_RBA_IOEXTFSCSRV_CLK_ERROR_E"  },
                                                                               FileRef                 => "rba_IoExtFscSrv_EcucProc.pm",
                                                                               Module                  => "rba_IoExtFscSrv",
                                                                               rba_Reset_DemVis        => {content => "RBA_RESET_DEM_2"                        },
                                                                               rba_Reset_Desc          => {content => "restart after missing external clock"   },
                                                                               rba_Reset_GrpId         => {content => "RBA_RESET_RBA_IOEXTFSCSRV_CLK_E"        },
                                                                               rba_Reset_HistBufVis    => {content => "true"                                   },
                                                                               rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"             },
                                                                              }
                                                                           )]
                                                  },
                           },
                           "/RB/RBA/rba_Reset/EcucModuleDefs",
                           $DB_ph->{dir}{dumps}
                          );
    }
    return( $fileH_s, $fileR_s );
}

#---------------------------------------------------------------------------------------------------
#
# eval_glob - Does the global config for each config set
#
# \param   [0] [in]     $ECUC_ph  - address of input config hash
#          [1] [in/out] $DB_ph    - address of internal database
#
# \return  $fileH_s - hold part which is used inside the rba_IoExtFscSrv_PBcfg.h
#          $fileC_s - hold part which is used inside the rba_IoExtFscSrv_PBcfg.c
#          $fileR_s - hold part which is used inside the report
#
# \push    rba_IoExtLib, rba_IoMcuPwm, Pwm, rba_Gtm
#---------------------------------------------------------------------------------------------------
sub eval_glob
{
    my ($ECUC_ph, $DB_ph) = @_;

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    my $fileH_s  = "/*-------------------------------------------------------------------------*/ \n".
                   "/* GLOBAL STUFF                                                            */ \n".
                   "/*-------------------------------------------------------------------------*/ \n";
    my $fileC_s  = "/*-------------------------------------------------------------------------*/ \n".
                   "/* GLOBAL STUFF                                                            */ \n".
                   "/*-------------------------------------------------------------------------*/ \n";
    my $fileR_s  = "";
    my $danger_s = "";
    my $content_s;

    my %Func_h =
    (
        # -----------------------------------------------------------------------------------------------------------------------------
        # Device eMGS625
        #
        #  device hold 2 channels each with 2 sequencer
        #
        T0 =>
        {
            #--------------------------------------------------------+---------------------------------+---------------+----------------+
            # gug-string                                             | Register                        | value / Shift | mask           |
            #--------------------------------------------------------+---------------------------------+---------------+----------------+
            rba_IoExtFscSrv_Glob_IrqPin                           => { Reg => "Flags_source"           , Val =>  0x0000, Msk =>  0x0200 },
            rba_IoExtFscSrv_Glob_IrqUc                            => { Reg => "Driver_Config"          , Val =>  0x0001, Msk =>  0x0001 },
            rba_IoExtFscSrv_Glob_IrqDrvEn                         => { Reg => "Driver_Config"          , Val =>  0x0200, Msk =>  0x0200 },
            rba_IoExtFscSrv_Glob_IrqCkSys                         => { Reg => "Backup_Clock_Status"    , Val =>  0x0004, Msk =>  0x0004 },
            rba_IoExtFscSrv_Glob_IrqSpi                           => { Reg => "SPI_config"             , Val =>  0x0020, Msk =>  0x0020 },
            #--------------------------------------------------------+---------------------------------+---------------+----------------+
            rba_IoExtFscSrv_Glob_Clk_internal                     => { Reg => "Backup_Clock_Status"    , Val =>  0x0000, Msk =>  0x0002 },
            rba_IoExtFscSrv_Glob_Clk_external                     => { Reg => "Backup_Clock_Status"    , Val =>  0x0002, Msk =>  0x0002 },
            rba_IoExtFscSrv_Glob_Clk_eclk0                        => { Reg => "Backup_Clock_Status"    , Val =>  0x0002, Msk =>  0x0002 },
            rba_IoExtFscSrv_Glob_Clk_eclk1                        => { Reg => "Backup_Clock_Status"    , Val =>  0x0002, Msk =>  0x0002 },
            rba_IoExtFscSrv_Glob_Clk_eclk2                        => { Reg => "Backup_Clock_Status"    , Val =>  0x0002, Msk =>  0x0002 },
            rba_IoExtFscSrv_Glob_Clk_pwm                          => { Reg => "Backup_Clock_Status"    , Val =>  0x0002, Msk =>  0x0002 },
            #--------------------------------------------------------+---------------------------------+---------------+----------------+
            rba_IoExtFscSrv_Glob_Vccp_internal                    => { Reg => "Driver_Config"          , Val =>  0x0000, Msk =>  0x4000 },
            rba_IoExtFscSrv_Glob_Vccp_external                    => { Reg => "Driver_Config"          , Val =>  0x4000, Msk =>  0x4000 },
        },
        # -------------------------------------------------------------------------------------------------------------------------------
        # Device eMGS3325
        #
        #  device hold 3 channels each with 2 sequencer
        #
        T1 =>
        {
            #--------------------------------------------------------+---------------------------------+---------------+----------------+
            # gug-string                                             | Register                        | value / Shift | mask           |
            #--------------------------------------------------------+---------------------------------+---------------+----------------+
            rba_IoExtFscSrv_Glob_IrqPin                           => { Reg => "Flags_source"           , Val =>  0x0000, Msk =>  0x2000 },
            rba_IoExtFscSrv_Glob_IrqUc                            => { Reg => "Driver_Config_part1"    , Val =>  0x0001, Msk =>  0x0001 },
            rba_IoExtFscSrv_Glob_IrqDrvEn                         => { Reg => "Driver_Config_part1"    , Val =>  0x0800, Msk =>  0x0800 },
            rba_IoExtFscSrv_Glob_IrqCkSys                         => { Reg => "Backup_Clock_Status"    , Val =>  0x0004, Msk =>  0x0004 },
            rba_IoExtFscSrv_Glob_IrqSpi                           => { Reg => "SPI_config"             , Val =>  0x0020, Msk =>  0x0020 },
            #--------------------------------------------------------+---------------------------------+---------------+----------------+
            rba_IoExtFscSrv_Glob_Clk_internal                     => { Reg => "Backup_Clock_Status"    , Val =>  0x0000, Msk =>  0x0002 },
            rba_IoExtFscSrv_Glob_Clk_external                     => { Reg => "Backup_Clock_Status"    , Val =>  0x0002, Msk =>  0x0002 },
            rba_IoExtFscSrv_Glob_Clk_eclk0                        => { Reg => "Backup_Clock_Status"    , Val =>  0x0002, Msk =>  0x0002 },
            rba_IoExtFscSrv_Glob_Clk_eclk1                        => { Reg => "Backup_Clock_Status"    , Val =>  0x0002, Msk =>  0x0002 },
            rba_IoExtFscSrv_Glob_Clk_eclk2                        => { Reg => "Backup_Clock_Status"    , Val =>  0x0002, Msk =>  0x0002 },
            rba_IoExtFscSrv_Glob_Clk_pwm                          => { Reg => "Backup_Clock_Status"    , Val =>  0x0002, Msk =>  0x0002 },
            #--------------------------------------------------------+---------------------------------+---------------+----------------+
            rba_IoExtFscSrv_Glob_Vccp_internal                    => { Reg => "Driver_Config_part2"    , Val =>  0x0000, Msk =>  0x8000 },
            rba_IoExtFscSrv_Glob_Vccp_external                    => { Reg => "Driver_Config_part2"    , Val =>  0x8000, Msk =>  0x8000 },
        },
    );

    #-------------------------------------------------------------------------------------------
    # number of config sets
    #-------------------------------------------------------------------------------------------
    $DB_ph->{numCfg} = scalar @{$ECUC_ph->{rba_IoExtFscSrv_ConfigSet}};

    my $CfgIdx_s = 0;
    $DB_ph->{maxDev} = 0;   # maximum device index over all config sets

    #-------------------------------------------------------------------------------------------
    # loop over all config sets
    #-------------------------------------------------------------------------------------------
    foreach my $currentCfg_ph (sort { $a->{rba_IoExtFscSrv_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscSrv_ConfigSet__KEY}{content} } @{$ECUC_ph->{rba_IoExtFscSrv_ConfigSet}})
    {
        my $gug_s;     # gug string to access lookup table %Func_h
        my $type_s;
        my $regName_s;
        my $regVal_s;
        my $regMsk_s;
        my $regDesc_s;
        my $regClass_s;

        #-------------------------------------------------------------------------------------------
        # get config set names
        #-------------------------------------------------------------------------------------------
        $DB_ph->{datCfg}{$CfgIdx_s}{CfgName}    = $currentCfg_ph->{rba_IoExtFscSrv_ConfigSet__KEY}{content};

        $DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt} = "";
        $DB_ph->{datCfg}{$CfgIdx_s}{CfgName}    =~ /rba_IoExtFscSrv_ConfigSet(.*)/;
        # check if there is any configset extension
        if (defined $1)
        {
            $DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt} = $1;
        }

        #-------------------------------------------------------------------------------------------
        # detect number of involved devices
        # by searching the highest device number inside container rba_IoExtFscSrv_Dev
        #-------------------------------------------------------------------------------------------
        $DB_ph->{datCfg}{$CfgIdx_s}{maxDev} = 0; # maximum device index if this config set

        # search for highest device inside the container rba_IoExtFscSrv_Dev
        if ( exists $currentCfg_ph->{rba_IoExtFscSrv_Dev})
        {
            $fileR_s.= "+---------------------------------------------------------------------------------------------------- \n".
                       "| Interrupt Configuration                                                                           | \n".
                       "+---------------------------------------------------------------------------------------------------- \n".
                       "| ConfigSet     : [".$CfgIdx_s."] ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."                            \n";

            foreach my $currentDev_ph (sort { $a->{rba_IoExtFscSrv_Dev__KEY}{content} cmp $b->{rba_IoExtFscSrv_Dev__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_Dev}})
            {
                if(! ($currentDev_ph->{rba_IoExtFscSrv_Dev__KEY}{content} =~ m/DEV(\d+)/ ))
                {
                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()             \n". ### error
                                       "#                                                               \n". ### error
                                       "# XML-Tag rba_IoExtFscSrv_Dev__KEY hold wrong value             \n". ### error
                                       "#                                                               \n". ### error
                                       "# Wrong :".$currentDev_ph->{rba_IoExtFscSrv_Dev__KEY}{content}."\n". ### error
                                       "# OK    : DEV0, DEV1,.....                                      \n". ### error
                                       "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."               \n"  ### error
                                      );                                                                     ### error
                }
                my $dev_s = $1;

                if ( $dev_s > $DB_ph->{datCfg}{$CfgIdx_s}{maxDev} )
                {
                    $DB_ph->{datCfg}{$CfgIdx_s}{maxDev} = $dev_s;
                }

                # ------------------------------------------------------------------------------------------
                # rba_IoExtFscSrv_Type evaluate device type (eMGS625 or eMGS3325)
                # ------------------------------------------------------------------------------------------
                if (!(exists $currentDev_ph->{rba_IoExtFscSrv_DevType}))
                {
                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()\n". ### error
                                       "#                                                  \n". ### error
                                       "# XML-Tag rba_IoExtFscSrv_Type missing             \n". ### error
                                       "#                                                  \n". ### error
                                       "# Device:".$dev_s."                                \n". ### error
                                       "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."  \n". ### error
                                       "#                                                  \n"  ### error
                                      );                                                        ### error
                }
                $content_s = $currentDev_ph->{rba_IoExtFscSrv_DevType}{content};

                if ($content_s =~ m/625/)
                {
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType} = "T0";
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devName} = "eMGS625";
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{numCha}  = 2;
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{numSeq}  = 2;
                }
                elsif ($content_s =~ m/3325/)
                {
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType} = "T1";
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devName} = "eMGS3325";
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{numCha}  = 3;
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{numSeq}  = 2;
                }
                else
                {
                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()\n". ### error
                                       "#                                                  \n". ### error
                                       "# XML-Tag rba_IoExtFscSrv_Type hold wrong value    \n". ### error
                                       "#                                                  \n". ### error
                                       "# allowed : emgs625  - with 2 channel              \n". ### error
                                       "#           emgs3325 - with 3 channel              \n". ### error
                                       "#                                                  \n". ### error
                                       "# wrong : ".$content_s."                           \n". ### error
                                       "#                                                  \n". ### error
                                       "# Device:".$dev_s."                                \n". ### error
                                       "# CfgSet: ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}." \n". ### error
                                       "#                                                  \n"  ### error
                                      );                                                        ### error
                }

                # store device type again per system
                $DB_ph->{alldevType}{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType}} = "used";

                ################################################################################################
                #                                                                                              #
                #     III  RRRR   QQQ                                                                          #
                #      I   R   R Q   Q                                                                         #
                #      I   R   R Q   Q                                                                         #
                #      I   RRRR  Q   Q                                                                         #
                #      I   R R   Q Q Q                                                                         #
                #      I   R  R  Q  QQ                                                                         #
                #     III  R   R  QQQQ                                                                         #
                #                                                                                              #
                ################################################################################################
                if (!(exists $currentDev_ph->{rba_IoExtFscSrv_Irq}))
                {
                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()   \n". ### error
                                       "#                                                     \n". ### error
                                       "# XML-Container rba_IoExtFscSrv_Irq is missing        \n". ### error
                                       "#                                                     \n". ### error
                                       "# Device:".$dev_s."                                   \n". ### error
                                       "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                       "#                                                     \n"  ### error
                                      );                                                           ### error
                }
                if (!(exists $currentDev_ph->{rba_IoExtFscSrv_Irq}{rba_IoExtFscSrv_IrqCell}))
                {
                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()   \n". ### error
                                       "#                                                     \n". ### error
                                       "# XML-Tag rba_IoExtFscSrv_IrqCell is missing          \n". ### error
                                       "#                                                     \n". ### error
                                       "# Device:".$dev_s."                                   \n". ### error
                                       "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                       "#                                                     \n"  ### error
                                      );                                                           ### error
                }
                if (!(exists $currentDev_ph->{rba_IoExtFscSrv_Irq}{rba_IoExtFscSrv_IrqPortPin}))
                {
                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()   \n". ### error
                                       "#                                                     \n". ### error
                                       "# XML-Tag rba_IoExtFscSrv_IrqPortPin is missing       \n". ### error
                                       "#                                                     \n". ### error
                                       "# Device:".$dev_s."                                   \n". ### error
                                       "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                       "#                                                     \n"  ### error
                                      );                                                           ### error
                }
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{IrqCell}    = $currentDev_ph->{rba_IoExtFscSrv_Irq}{rba_IoExtFscSrv_IrqCell}{content};
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{IrqPortPin} = $currentDev_ph->{rba_IoExtFscSrv_Irq}{rba_IoExtFscSrv_IrqPortPin}{content};

                my ($gtmModule_s,$gtmChannel_s ) = split ( /_/ , $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{IrqCell} );
                my $gtmInpConn_s                 = uc            $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{IrqPortPin};

                if ( $DB_ph->{action} eq "FORWARD" )
                {
                    rba_IoExtFscSrv_EcucProc::Push("rba_IoExtFscSrv",["rba_Gtm"],
                                       { rba_Gtm__KEY   => {content => "rba_Gtm"},
                                         rba_Gtm_Config => { rba_Gtm_Config__KEY => {content => "rba_Gtm_Config".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}},
                                                             FileRef             => "rba_IoExtFscSrv_Spi.pm",
                                                             Module              => "rba_IoExtFscSrv",
                                                             rba_Gtm_Z_Services  => { rba_Gtm_Z_Services__KEY => "rba_Gtm_Z_Services",
                                                                                      rba_Gtm_PinInt => [{
                                                                                                          FileRef                    => "rba_IoExtFscSrv_Spi.pm",
                                                                                                          Module                     => "rba_IoExtFscSrv",
                                                                                                          rba_Gtm_PinInt__KEY        => {content => "Fsc".$dev_s."_PinInt"                },
                                                                                                          rba_Gtm_PinInt_1_Module    => {content => $gtmModule_s                          },
                                                                                                          rba_Gtm_PinInt_2_Channel   => {content => $gtmChannel_s                         },
                                                                                                          rba_Gtm_PinInt_3_InpConn   => {content => $gtmInpConn_s                         },
                                                                                                          rba_Gtm_PinInt_4_Trg       => {content => "falling"                             },
                                                                                                          rba_Gtm_PinInt_7_Isr       => {content => "rba_IoExtFscSrv_D".$dev_s."_Isr_Proc"},
                                                                                                          rba_Gtm_PinInt_8_IsrHeader => {content => "rba_IoExtFscSrv.h"                   },
                                                                                                         }],
                                                                                    },
                                                           },
                                        },
                                       "/RB/RBA/rba_Gtm/EcucModuleDefs",
                                       $DB_ph->{dir}{dumps}
                                      );
                }

                $fileR_s.= "| +-------------------------------------------------------------------------------------------------- \n".
                           "| | Device      : [".$dev_s."] Fsc_".$dev_s."                                                         \n".
                           "| | Device Type : [".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType}."] ".
                                                 $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devName}."\n".
                           "| |                                                                                                   \n".
                           "| | GTM service : PinIntr is requested                                                                \n".
                           "| | GTM module  : ".$gtmModule_s."                                                                    \n".
                           "| | GTM channel : ".$gtmChannel_s."                                                                   \n".
                           "| | GTM connect : ".$gtmInpConn_s."                                                                   \n".
                           "| | GTM callback: rba_IoExtFscSrv_D".$dev_s."_Isr_Proc()                                              \n".
                           "| +-------------------------------------------------------------------------------------------------- \n";

                #---------------------------------------------------------------------------------------
                # setup the debug pin of the eMGS device by force them to pin functionality
                #---------------------------------------------------------------------------------------
                $type_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};

                #---------------------------------------------------------------------------------------
                # force the irgb pin to does its pin functionality
                $gug_s = "rba_IoExtFscSrv_Glob_IrqPin";

                $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
                $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
                $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
                $regDesc_s  = "[".$CfgIdx_s.$dev_s."--][FscSrv] Irq force Flag to pin functionality";
                $regClass_s = "configured";

                push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}}, {( NAME    => $regName_s,
                                                                                  VALUE   => $regVal_s,
                                                                                  MASK    => $regMsk_s,
                                                                                  STATUS  => "FILLED",
                                                                                  DESC    => $regDesc_s,
                                                                                  CLASS   => $regClass_s,
                                                                               )};
                $fileR_s .= sprintf("[%d%d--] %-36s => %16s (%9s) %s\n", $CfgIdx_s,$dev_s,$regName_s, rba_IoExtFscSrv_Registers::hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);

                #---------------------------------------------------------------------------------------
                # force that the interrupt is propagate to the irgb pin
                $gug_s = "rba_IoExtFscSrv_Glob_IrqUc";

                $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
                $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
                $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
                $regDesc_s  = "[".$CfgIdx_s.$dev_s."--][FscSrv] Irq force Irgb pin activation";
                $regClass_s = "configured";

                push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}}, {( NAME    => $regName_s,
                                                                                  VALUE   => $regVal_s,
                                                                                  MASK    => $regMsk_s,
                                                                                  STATUS  => "FILLED",
                                                                                  DESC    => $regDesc_s,
                                                                                  CLASS   => $regClass_s,
                                                                               )};
                $fileR_s .= sprintf("[%d%d--] %-36s => %16s (%9s) %s\n", $CfgIdx_s,$dev_s,$regName_s, rba_IoExtFscSrv_Registers::hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);

                #---------------------------------------------------------------------------------------
                # force that the DrvEn line force interrupt in case of error
                $gug_s = "rba_IoExtFscSrv_Glob_IrqDrvEn";

                $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
                $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
                $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
                $regDesc_s  = "[".$CfgIdx_s.$dev_s."--][FscSrv] DrvEn for Isr";
                $regClass_s = "configured";

                push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}}, {( NAME    => $regName_s,
                                                                                  VALUE   => $regVal_s,
                                                                                  MASK    => $regMsk_s,
                                                                                  STATUS  => "FILLED",
                                                                                  DESC    => $regDesc_s,
                                                                                  CLASS   => $regClass_s,
                                                                               )};
                $fileR_s .= sprintf("[%d%d--] %-36s => %16s (%9s) %s\n", $CfgIdx_s,$dev_s,$regName_s, rba_IoExtFscSrv_Registers::hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);
                #---------------------------------------------------------------------------------------
                # force that the CkSys missing force interrupt in case of error
                $gug_s = "rba_IoExtFscSrv_Glob_IrqCkSys";

                $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
                $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
                $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
                $regDesc_s  = "[".$CfgIdx_s.$dev_s."--][FscSrv] CkSys for Isr";
                $regClass_s = "configured";

                push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}}, {( NAME    => $regName_s,
                                                                                  VALUE   => $regVal_s,
                                                                                  MASK    => $regMsk_s,
                                                                                  STATUS  => "FILLED",
                                                                                  DESC    => $regDesc_s,
                                                                                  CLASS   => $regClass_s,
                                                                               )};
                $fileR_s .= sprintf("[%d%d--] %-36s => %16s (%9s) %s\n", $CfgIdx_s,$dev_s,$regName_s, rba_IoExtFscSrv_Registers::hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);
                #---------------------------------------------------------------------------------------
                # force that the SPI force interrupt in case of error
                $gug_s = "rba_IoExtFscSrv_Glob_IrqSpi";

                $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
                $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
                $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
                $regDesc_s  = "[".$CfgIdx_s.$dev_s."--][FscSrv] Spi for Isr";
                $regClass_s = "configured";

                push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}}, {( NAME    => $regName_s,
                                                                                  VALUE   => $regVal_s,
                                                                                  MASK    => $regMsk_s,
                                                                                  STATUS  => "FILLED",
                                                                                  DESC    => $regDesc_s,
                                                                                  CLASS   => $regClass_s,
                                                                               )};
                $fileR_s .= sprintf("[%d%d--] %-36s => %16s (%9s) %s\n", $CfgIdx_s,$dev_s,$regName_s, rba_IoExtFscSrv_Registers::hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);

            } # foreach my $currentDev_ph (sort { $a->{rba_IoExtFscSrv_Dev__KEY}{content} cmp $b->{rba_IoExtF.......
            $fileR_s.= "+---------------------------------------------------------------------------------------------------\n\n";
        } # if ( exists $currentCfg_ph->{rba_IoExtFscSrv_Dev})

        # update over all maxDev - if one config set hold more devices
        if ( $DB_ph->{datCfg}{$CfgIdx_s}{maxDev} > $DB_ph->{maxDev} )
        {
            $DB_ph->{maxDev} = $DB_ph->{datCfg}{$CfgIdx_s}{maxDev};
        }

        #-------------------------------------------------------------------------------------------
        # check container rba_IoExtFscSrv_Seq - if each sequencer fit to a existing device
        # collect associated signals
        #-------------------------------------------------------------------------------------------
        if ( exists $currentCfg_ph->{rba_IoExtFscSrv_Seq})
        {
            foreach my $currentSeq_ph (sort { $a->{rba_IoExtFscSrv_Seq__KEY}{content} cmp $b->{rba_IoExtFscSrv_Seq__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_Seq}})
            {
                #---------------------------------------------------------------------------------------
                #  get name of configuration source
                #---------------------------------------------------------------------------------------
                my $seq_module_s = "no_info";
                if ( exists $currentSeq_ph->{Module} )
                {
                    $seq_module_s = $currentSeq_ph->{Module};
                }
                my  $seq_fileref_s = "no_info";
                if ( exists $currentSeq_ph->{FileRef} )
                {
                     $seq_fileref_s = $currentSeq_ph->{FileRef};
                }

                #---------------------------------------------------------------------------------------
                #  get the sequencer name
                #---------------------------------------------------------------------------------------
                my $DevChSeq_s = uc $currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content};

                my $dev_s  = 0;

                if ( $DevChSeq_s =~ m/DEV(\d+)/ )
                {
                    $dev_s  = $1;
                }
                else
                {
                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()        \n". ### error
                                       "#                                                          \n". ### error
                                       "# Problem   : XML-Tag rba_IoExtFscSrv_Seq__KEY             \n". ### error
                                       "#             hold wrong content                           \n". ### error
                                       "# -------------------------------------------------------- \n". ### error
                                       "# DevChSeq  : ".$DevChSeq_s." <-- error, use DEVxCHySEQz   \n". ### error
                                       "# -------------------------------------------------------- \n". ### error
                                       "# Hint      : please configure a valid sequencer name      \n". ### error
                                       "# -------------------------------------------------------- \n". ### error
                                       "# Module    : ".$seq_module_s."                            \n". ### error
                                       "# File      : ".$seq_fileref_s."                           \n". ### error
                                       "# CfgSet    : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                       "#                                                          \n"  ### error
                                      );                                                                ### error
                }

                if ( ! (exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}) )
                {
                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()        \n". ### error
                                       "#                                                          \n". ### error
                                       "# Problem   : The configured sequencer uses a not          \n". ### error
                                       "#             configured device                            \n". ### error
                                       "# -------------------------------------------------------- \n". ### error
                                       "# Dev       : ".$dev_s."                                   \n". ### error
                                       "# -------------------------------------------------------- \n". ### error
                                       "# Hint      : please configure a device container          \n". ### error
                                       "# -------------------------------------------------------- \n". ### error
                                       "# Module    : ".$seq_module_s."                            \n". ### error
                                       "# File      : ".$seq_fileref_s."                           \n". ### error
                                       "# CfgSet    : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                       "#                                                          \n"  ### error
                                      );                                                                ### error
                }

                #-------------------------------------------------------------------------------------------
                # collect the associated signal of this sequencer ( only for sequencer specific context)
                #-------------------------------------------------------------------------------------------
                if ($DevChSeq_s =~ m/DEV(\d+)CH(\d)SEQ(\d)/)
                {
                    #  $dev_s  = $1;  device still evaluated
                    my $ch_s   = $2;
                    my $seq_s  = $3;

                    if (! ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{assosignal} ) )
                    {
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{assosignal} = "";
                    }
                    if (! ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{assosignal} ) )
                    {
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{assosignal} = "";
                    }
                    if (! ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{assosignal} ) )
                    {
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{assosignal} = "";
                    }
                    if (! ( exists $DB_ph->{datCfg}{$CfgIdx_s}{assosignal} ) )
                    {
                        $DB_ph->{datCfg}{$CfgIdx_s}{assosignal} = "";
                    }

                    if ( exists $currentSeq_ph->{rba_IoExtFscSrv_Signal})
                    {
                        foreach my $currentSig_ph (sort { $a->{content} cmp $b->{content} } @{$currentSeq_ph->{rba_IoExtFscSrv_Signal}})
                        {
                            if ($DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{assosignal} !~ m/$currentSig_ph->{content}/)
                            {
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{assosignal} .= ",".$currentSig_ph->{content};
                            }
                            if ($DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{assosignal} !~ m/$currentSig_ph->{content}/)
                            {
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{assosignal} .= ",".$currentSig_ph->{content};
                            }
                            if ($DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{assosignal} !~ m/$currentSig_ph->{content}/)
                            {
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{assosignal} .= ",".$currentSig_ph->{content};
                            }
                            if ($DB_ph->{datCfg}{$CfgIdx_s}{assosignal} !~ m/$currentSig_ph->{content}/)
                            {
                                $DB_ph->{datCfg}{$CfgIdx_s}{assosignal} .= ",".$currentSig_ph->{content};
                            }
                        }
                        # remove leading comma because of the elegancy
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{assosignal} =~ s/^,//s;
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{assosignal} =~ s/^,//s;
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{assosignal} =~ s/^,//s;
                        $DB_ph->{datCfg}{$CfgIdx_s}{assosignal} =~ s/^,//s;
                    }
                    else
                    {
                        conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()        \n". ### error
                                           "#                                                          \n". ### error
                                           "# Problem   : missing Configtag rba_IoExtFscSrv_Signal     \n". ### error
                                           "# -------------------------------------------------------- \n". ### error
                                           "# DevChSeq  : ".$DevChSeq_s."                              \n". ### error
                                           "# -------------------------------------------------------- \n". ### error
                                           "# Hint      : please configure a this tag                  \n". ### error
                                           "# -------------------------------------------------------- \n". ### error
                                           "# Module    : ".$seq_module_s."                            \n". ### error
                                           "# File      : ".$seq_fileref_s."                           \n". ### error
                                           "# CfgSet    : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                           "#                                                          \n"  ### error
                                          );                                                                ### error
                    }
                }
            }
        }

        #-------------------------------------------------------------------------------------------
        # push peripheral monitoring stuff if enabled
        #-------------------------------------------------------------------------------------------
        if ( "enable" eq $DB_ph->{rules}{PeriMon} )
        {
            my @pushKeepAliveDeviceList_a  = ();
            # setup list of all devices of this config set
            foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
            {
                push @pushKeepAliveDeviceList_a,
                {(
                    FileRef => "rba_IoExtFscSrv_EcucProc.pm",
                    Module  => "rba_IoExtFscSrv",
                    content => $dev_s,
                )},
            }

            if ( $DB_ph->{action} eq "FORWARD" )
            {
                rba_IoExtFscSrv_EcucProc::Push("rba_IoExtFscSrv",["rba_IoExtLib"],
                                   { rba_IoExtLib__KEY      => { content => "rba_IoExtLib"},
                                     rba_IoExtLib_ConfigSet => { rba_IoExtLib_ConfigSet__KEY => {content => "rba_IoExtLib_ConfigSet".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}},
                                                                 rba_IoExtLib_KeepAlive      => [{
                                                                                                  FileRef                     => "rba_IoExtFscSrv_EcucProc.pm",
                                                                                                  Module                      => "rba_IoExtFscSrv",
                                                                                                  rba_IoExtLib_KeepAlive__KEY => {content => "rba_IoExtFscSrv"                 },
                                                                                                  rba_IoExtLib_IncludeHeader  => {content => "rba_IoExtFscSrv.h"               },
                                                                                                  rba_IoExtLib_DevNum         => \@pushKeepAliveDeviceList_a,
                                                                                                  rba_IoExtLib_DrvFunc        => {content => "rba_IoExtFscSrv_CheckPmErrorRun" },
                                                                                                  rba_IoExtLib_IniFunc        => {content => "rba_IoExtFscSrv_CheckPmErrorIni" },
                                                                                                 }],
                                                               },
                                   },
                                   "/RB/RBA/rba_IoExtLib/EcucModuleDefs",
                                   $DB_ph->{dir}{dumps}
                                  );
            }
        }

        ################################################################################################
        #                                                                                              #
        #     CCCC L      OOO   CCCC K   K                                                             #
        #    C     L     O   O C     K  K                                                              #
        #    C     L     O   O C     K K                                                               #
        #    C     L     O   O C     KK                                                                #
        #    C     L     O   O C     K K                                                               #
        #    C     L     O   O C     K  K                                                              #
        #     CCCC LLLLL  OOO   CCCC K   K                                                             #
        #                                                                                              #
        ################################################################################################
        if(!(exists $currentCfg_ph->{rba_IoExtFscSrv_Clk}))
        {
            conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()       \n". ### error
                               "#                                                         \n". ### error
                               "# missing Clock config container: rba_IoExtFscSrv_Clk     \n". ### error
                               "#                                                         \n". ### error
                               "# please setup the clock config                           \n". ### error
                               "#                                                         \n". ### error
                               "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."         \n". ### error
                               "#                                                         \n"  ### error
                              );                                                               ### error
        }
        else
        {
            if(!(exists $currentCfg_ph->{rba_IoExtFscSrv_Clk}{rba_IoExtFscSrv_ClkType}))
            {
                conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()       \n". ### error
                                   "#                                                         \n". ### error
                                   "# missing Clock config : rba_IoExtFscSrv_ClkType          \n". ### error
                                   "#                                                         \n". ### error
                                   "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."         \n". ### error
                                   "#                                                         \n"  ### error
                                  );                                                               ### error
            }
            $content_s = $currentCfg_ph->{rba_IoExtFscSrv_Clk}{rba_IoExtFscSrv_ClkType}{content};

            $fileR_s .= "+---------------------------------------------------------------------------------------------------- \n".
                        "| Clock Configuration (used by all devices of this configset)                                       | \n".
                        "+---------------------------------------------------------------------------------------------------- \n".
                        "| ConfigSet   : [".$CfgIdx_s."] ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."                              \n".
                        "|                                                                                                     \n".
                        "| Clock Type = ".$content_s."                                                                         \n";

            #---------------------------------------------------------------------------------------
            # setup clock pin for each device of this config set
            foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
            {
                $type_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};

                #rba_IoExtFscSrv_Glob_Clk_internal
                $gug_s  = "rba_IoExtFscSrv_Glob_Clk_".$content_s;

                if ( ! ( exists $Func_h{$type_s}{$gug_s}) )
                {
                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()        \n". ### error
                                       "#                                                          \n". ### error
                                       "# Problem   : XML-Tag rba_IoExtFscSrv_ClkType              \n". ### error
                                       "#             hold wrong value                             \n". ### error
                                       "# -------------------------------------------------------- \n". ### error
                                       "# ClkType   : ".$content_s."                               \n". ### error
                                       "# -------------------------------------------------------- \n". ### error
                                       "# Hint      : use pwm, eclk0, eclk1, eclk2, external       \n". ### error
                                       "#             or internal                                  \n". ### error
                                       "# -------------------------------------------------------- \n". ### error
                                       "# CfgSet    : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                       "# Dev       : ".$dev_s."                                   \n". ### error
                                       "# DeviceType: ".$type_s." - ".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devName}."\n". ### error
                                       "#                                                          \n"  ### error
                                      )  ;                                                              ### error
                }
                $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
                $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
                $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
                $regDesc_s  = "[".$CfgIdx_s.$dev_s."--][FscSrv] Clk ".$content_s;
                $regClass_s = "protected";

                push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}}, {( NAME    => $regName_s,
                                                                                  VALUE   => $regVal_s,
                                                                                  MASK    => $regMsk_s,
                                                                                  STATUS  => "FILLED",
                                                                                  DESC    => $regDesc_s,
                                                                                  CLASS   => $regClass_s,
                                                                               )};
                $fileR_s .= sprintf("[%d%d--] %-36s => %16s (%9s) %s\n", $CfgIdx_s,$dev_s,$regName_s, rba_IoExtFscSrv_Registers::hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);
            }

            if ( $DB_ph->{action} eq "FORWARD" )
            {
                # ------------------------------------------------------------------------------------------
                # ECLK0 clock
                # ------------------------------------------------------------------------------------------
                if ( $content_s eq "eclk0")
                {

                    rba_IoExtFscSrv_EcucProc::Push("rba_IoExtFscSrv",["rba_Gtm"],
                                       { rba_Gtm__KEY   => { content => "rba_Gtm"},
                                         rba_Gtm_Config => { rba_Gtm_Config__KEY => {content => "rba_Gtm_Config".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}},
                                                             FileRef             => "rba_IoExtFscSrv_EcucProc.pm",
                                                             Module              => "rba_IoExtFscSrv",
                                                             rba_Gtm_EClk        => {rba_Gtm_EClk__KEY => {content => "rba_Gtm_EClk"},
                                                                                     FileRef           => "rba_IoExtFscSrv_EcucProc.pm",
                                                                                     Module            => "rba_IoExtFscSrv",
                                                                                     rba_Gtm_EClk_0    => { content  => "1Mhz",},
                                                                                    }
                                                            },
                                       },
                                       "/RB/RBA/rba_Gtm/EcucModuleDefs",
                                       $DB_ph->{dir}{dumps}
                                      );
                }
                # ------------------------------------------------------------------------------------------
                # ECLK1 clock
                # ------------------------------------------------------------------------------------------
                if ( $content_s eq "eclk1")
                {
                    rba_IoExtFscSrv_EcucProc::Push("rba_IoExtFscSrv",["rba_Gtm"],
                                       { rba_Gtm__KEY   => { content => "rba_Gtm"},
                                         rba_Gtm_Config => { rba_Gtm_Config__KEY => {content => "rba_Gtm_Config".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}},
                                                             FileRef             => "rba_IoExtFscSrv_EcucProc.pm",
                                                             Module              => "rba_IoExtFscSrv",
                                                             rba_Gtm_EClk        => {rba_Gtm_EClk__KEY => {content => "rba_Gtm_EClk"},
                                                                                     FileRef              => "rba_IoExtFscSrv_EcucProc.pm",
                                                                                     Module               => "rba_IoExtFscSrv",
                                                                                     rba_Gtm_EClk_1       => { content  => "1Mhz",},
                                                                                    }
                                                            },
                                       },
                                       "/RB/RBA/rba_Gtm/EcucModuleDefs",
                                       $DB_ph->{dir}{dumps}
                                      );
                }
                # ------------------------------------------------------------------------------------------
                # ECLK2 clock
                # ------------------------------------------------------------------------------------------
                if ( $content_s eq "eclk2")
                {
                    rba_IoExtFscSrv_EcucProc::Push("rba_IoExtFscSrv",["rba_Gtm"],
                                       { rba_Gtm__KEY   => { content => "rba_Gtm"},
                                         rba_Gtm_Config => { rba_Gtm_Config__KEY => {content => "rba_Gtm_Config".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}},
                                                             FileRef             => "rba_IoExtFscSrv_EcucProc.pm",
                                                             Module              => "rba_IoExtFscSrv",
                                                             rba_Gtm_EClk        => {rba_Gtm_EClk__KEY => {content => "rba_Gtm_EClk"},
                                                                                     FileRef              => "rba_IoExtFscSrv_EcucProc.pm",
                                                                                     Module               => "rba_IoExtFscSrv",
                                                                                     rba_Gtm_EClk_2       => { content  => "1Mhz",},
                                                                                    }
                                                            },
                                       },
                                       "/RB/RBA/rba_Gtm/EcucModuleDefs",
                                       $DB_ph->{dir}{dumps},
                                      );
                }
            } # if ( $DB_ph->{action} eq "FORWARD" )
            # ------------------------------------------------------------------------------------------
            # PWM clock
            # ------------------------------------------------------------------------------------------
            if ($content_s eq "pwm")
            {
                my $clockPwm_s = "";    # <--- default because config tag is optional
                if(exists $currentCfg_ph->{rba_IoExtFscSrv_Clk}{rba_IoExtFscSrv_ClkPwm})
                {
                    # e.g. PWM_20_03
                    $clockPwm_s = $currentCfg_ph->{rba_IoExtFscSrv_Clk}{rba_IoExtFscSrv_ClkPwm}{content};
                }

                my $clockGtm_s = "";   # <--- default because config tag is optional
                if(exists $currentCfg_ph->{rba_IoExtFscSrv_Clk}{rba_IoExtFscSrv_ClkGtm})
                {
                    # e.g.  ATOM0_CH4 or TOM1_CH4
                    $clockGtm_s = $currentCfg_ph->{rba_IoExtFscSrv_Clk}{rba_IoExtFscSrv_ClkGtm}{content};
                }

                my $clockPinStrgth_s = "";   # <--- default because config tag is optional
                if(exists $currentCfg_ph->{rba_IoExtFscSrv_Clk}{rba_IoExtFscSrv_ClkPinStrgth})
                {
                    # e.g.  ATOM0_CH4 or TOM1_CH4
                    $clockPinStrgth_s = $currentCfg_ph->{rba_IoExtFscSrv_Clk}{rba_IoExtFscSrv_ClkPinStrgth}{content};
                }
                # ------------------------------------------------------------------------------------------
                # configure rba_IoMcuPwm signal (if available - otherwise it must be done manually)
                # ------------------------------------------------------------------------------------------
                my $clockSignalName = "Fsc_ExternalClock";

                if( "" ne $clockPwm_s ) # e.g. PWM_20_03
                {
                    if ( $DB_ph->{action} eq "FORWARD" )
                    {
                        rba_IoExtFscSrv_EcucProc::Push("rba_IoExtFscSrv",["rba_IoMcuPwm"],
                                           { rba_IoMcuPwm__KEY      => {content => "rba_IoMcuPwm"},
                                             rba_IoMcuPwm_ConfigSet => { rba_IoMcuPwm_ConfigSet__KEY => {content => "rba_IoMcuPwm_ConfigSet".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt} },
                                                                         FileRef                     => "rba_IoExtFscSrv_EcucProc.pm",
                                                                         Module                      => "rba_IoExtFscSrv",
                                                                         rba_IoMcuPwm_SignalPwm      => [(
                                                                                                         { rba_IoMcuPwm_SignalPwm__KEY => $clockSignalName,
                                                                                                           rba_IoMcuPwm_ChannelClass   => {content => "PWM_FIXED_PERIOD"},
                                                                                                           rba_IoMcuPwm_ClockBase      => {content => "PWM_TIME"        },
                                                                                                           rba_IoMcuPwm_Connector      => {content => $clockPwm_s       },
                                                                                                           rba_IoMcuPwm_IdleState      => {content => "PWM_LOW"         },
                                                                                                           rba_IoMcuPwm_Polarity       => {content => "PWM_LOW"         },
                                                                                                           rba_IoMcuPwm_InitDutyCycle  => {content => 0x4000            }, # 50%
                                                                                                           rba_IoMcuPwm_InitPeriod     => {content => 1                 }, # 1us -> 1Mhz
                                                                                                           rba_IoMcuPwm_InitStrategy   => {content => "AnyReset"        }
                                                                                                         }
                                                                                                        )],
                                                                       },
                                           },
                                           "/RB/RBA/rba_IoMcuPwm/EcucModuleDefs",
                                           $DB_ph->{dir}{dumps}
                                          );
                    }
                    $fileR_s .= "|              PWM = ".$clockPwm_s."\n";
                }
                else
                {
                    $fileR_s .= "| no rba_IoExtFscSrv_ClkPwm  -->  rba_IoMcuPwm_SignalPwm must be configured by your own\n";
                }

                # ------------------------------------------------------------------------------------------
                # configure Pwm channel (if available - otherwise it must be done manually)
                # ------------------------------------------------------------------------------------------
                if ( "" ne $clockGtm_s ) # e.g. ATOM0_CH4 or TOM1_CH4
                {
                    my ($gtmModule_s,$gtmChannel_s ) = split (/_/,$clockGtm_s);

                    $gtmModule_s =~ m/([a-zA-Z]*)/;   #extract the module name without the number ATOM4 --> ATOM

                    if ( $DB_ph->{action} eq "FORWARD" )
                    {
                        rba_IoExtFscSrv_EcucProc::Push("rba_IoExtFscSrv",["Pwm"],
                                           { Pwm__KEY            => {content => 'Pwm'},
                                             PwmChannelConfigSet => { PwmChannelConfigSet__KEY => {content => "PwmChannelConfigSet".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}},
                                                                      FileRef                  => "rba_IoExtFscSrv_EcucProc.pm",
                                                                      Module                   => "rba_IoExtFscSrv",
                                                                      PwmChannel               => [(
                                                                                                   { PwmChannel__KEY => $clockSignalName,
                                                                                                     PwmRbTimerUnit  => {content => "GTM_".$1}  # GTM_TOM or GTM_ATOM
                                                                                                   }
                                                                                                  )]
                                                                     }
                                           },
                                           "/AUTOSAR_Pwm/EcucModuleDefs",
                                           $DB_ph->{dir}{dumps}
                                          );
                    }
                    $fileR_s .= "|              GTM = ".$clockGtm_s."\n";
                }
                else
                {
                    $fileR_s .= "| no rba_IoExtFscSrv_ClkGtm  -->  PwmChannel must be configured by your own\n";
                }

                # ------------------------------------------------------------------------------------------
                # configure Gtm module (if available - otherwise it must be done manually)
                # ------------------------------------------------------------------------------------------
                if(  ( "" ne $clockPwm_s ) # e.g. PWM_20_03
                   &&( "" ne $clockGtm_s ) # e.g. ATOM0_CH4 or TOM1_CH4
                  )
                {
                    # e.g. PWM_20_03
                    my ($pwmName_s , $pwmPort_s, $pwmPin_s ) = split ( /_/,$clockPwm_s );

                    # e.g.  ATOM0_CH4 or TOM1_CH4
                    my ($gtmModule_s,$gtmChannel_s )         = split ( /_/,$clockGtm_s );

                    if ( $DB_ph->{action} eq "FORWARD" )
                    {
                        rba_IoExtFscSrv_EcucProc::Push("rba_IoExtFscSrv",["rba_Gtm"],
                                           { rba_Gtm__KEY   => {content => "rba_Gtm"},
                                             rba_Gtm_Config => { rba_Gtm_Config__KEY => {content => "rba_Gtm_Config".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}},
                                                                 FileRef             => "rba_IoExtFscSrv_EcucProc.pm",
                                                                 Module              => "rba_IoExtFscSrv",
                                                                 rba_Gtm_Tom         => [(
                                                                                         { rba_Gtm_Tom__KEY       => $clockSignalName,
                                                                                           rba_Gtm_Tom_2_Module   => {content => $gtmModule_s},
                                                                                           rba_Gtm_Tom_3_Channel  => {content => $gtmChannel_s},
                                                                                           #rba_Gtm_Tom_5_OutpConn => {content => "PORT_".$pwmPort_s."_".$pwmPin_s},
                                                                                         }
                                                                                        )]
                                                                }
                                            },
                                            "/RB/RBA/rba_Gtm/EcucModuleDefs",
                                            $DB_ph->{dir}{dumps},
                                          );
                    }
                }
                else
                {
                    $fileR_s .= "|                            -->   rba_Gtm_Tom must be configured by your own\n";
                }
                # ------------------------------------------------------------------------------------------
                # configure port driver strength (if available - otherwise it must be done manually)
                # ------------------------------------------------------------------------------------------
                if(  ( "" ne $clockPwm_s       ) # e.g. PWM_20_03
                   &&( "" ne $clockPinStrgth_s ) # e.g. PORT_PIN_STRENGTH_WEAK, PORT_PIN_STRENGTH_MEDIUM, PORT_PIN_STRENGTH_STROMG, PORT_PIN_STRENGTH_MAXIMUM
                  )
                {
                    # e.g. PWM_20_03
                    my ($pwmName_s , $pwmPort_s, $pwmPin_s ) = split ( /_/,$clockPwm_s );

                    my $pwmPinShort_s = int($pwmPin_s);  # required name must not have leading 0

                    if ( $DB_ph->{action} eq "FORWARD" )
                    {
                        rba_IoExtFscSrv_EcucProc::Push("rba_IoExtFscSrv",["Port"],
                                           { Port__KEY     => {content => "Port"},
                                             PortConfigSet => [(
                                                               { PortConfigSet__KEY => { content => "PortConfigSet".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt} },
                                                                 PortContainer      => [(
                                                                                        { PortContainer__KEY => { content => "Port_".$pwmPort_s },
                                                                                          PortPin            => [(
                                                                                                                {
                                                                                                                    FileRef            => "rba_IoExtFscSrv_EcucProc.pm",
                                                                                                                    Module             => "rba_IoExtFscSrv",
                                                                                                                    PortPin__KEY    => { content => $clockSignalName."_P".$pwmPort_s."_".$pwmPinShort_s },
                                                                                                                    PortPinStrength => { content => $clockPinStrgth_s                                   },
                                                                                                                }
                                                                                                                )]
                                                                                        }
                                                                                       )]
                                                               }
                                                               )]
                                            },
                                            "/AUTOSAR_Port/EcucModuleDefs",
                                            $DB_ph->{dir}{dumps}
                                          );
                    }
                    $fileR_s .= "|              CLOCK PIN STRENGTH = ".$clockPinStrgth_s."\n";
                }
                else
                {
                    $fileR_s .= "| no rba_IoExtFscSrv_ClkPinStrgth  -->  Port driver strength must be verfied by your own\n";
                }

            }
            $fileR_s .= "+----------------------------------------------------------------------------------------------------\n\n";
        }

        ################################################################################################
        #                                                                                              #
        #    V   V  CCCC  CCCC PPPP                                                                    #
        #    V   V C     C     P   P                                                                   #
        #    V   V C     C     P   P                                                                   #
        #    V   V C     C     PPPP                                                                    #
        #    V   V C     C     P                                                                       #
        #     V V  C     C     P                                                                       #
        #      V    CCCC  CCCC P                                                                       #
        #                                                                                              #
        ################################################################################################
        # ------------------------------------------------------------------------------------------
        # rba_IoExtFscSrv_Vccp
        # ------------------------------------------------------------------------------------------
        if (!(exists $currentCfg_ph->{rba_IoExtFscSrv_Vccp}))
        {
            conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()       \n". ### error
                               "#                                                         \n". ### error
                               "# XML-Tag rba_IoExtFscSrv_Vccp is missing                 \n". ### error
                               "#                                                         \n". ### error
                               "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."         \n". ### error
                               "#                                                         \n"  ### error
                              );                                                               ### error
        }
        else
        {
            $fileR_s .= "+---------------------------------------------------------------------------------------------------- \n".
                        "| VCCP Configuration                                                                                | \n".
                        "+---------------------------------------------------------------------------------------------------- \n".
                        "| ConfigSet   : [".$CfgIdx_s."] ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."                              \n";

            $content_s = $currentCfg_ph->{rba_IoExtFscSrv_Vccp}{content};

            foreach my $dev_s (0..$DB_ph->{datCfg}{$CfgIdx_s}{maxDev})
            {
                $type_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};
                # ------------------------------------------------------------------------------------------
                # rba_IoExtFscSrv_Vccp - device config
                # ------------------------------------------------------------------------------------------
                # rba_IoExtFscSrv_Glob_Vccp_internal
                $gug_s = "rba_IoExtFscSrv_Glob_Vccp_".$content_s;

                if ( ! ( exists $Func_h{$type_s}{$gug_s}) )
                {
                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()        \n". ### error
                                       "#                                                          \n". ### error
                                       "# Problem  : Vccp config                                   \n". ### error
                                       "#           - wrong content                                \n". ### error
                                       "#           - feature not supported by configured device   \n". ### error
                                       "#                                                          \n". ### error
                                       "# Gug       :".$gug_s."                                    \n". ### error
                                       "# Dev       :".$dev_s."                                    \n". ### error
                                       "# DeviceType:".$type_s."                                   \n". ### error
                                       "# CfgSet    :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."      \n". ### error
                                       "#                                                          \n"  ### error
                                      )  ;                                                              ### error
                }

                $regName_s  = $Func_h{$type_s}{$gug_s}{Reg};
                $regVal_s   = $Func_h{$type_s}{$gug_s}{Val};
                $regMsk_s   = $Func_h{$type_s}{$gug_s}{Msk};
                $regDesc_s   = "[".$CfgIdx_s.$dev_s."--] ".$gug_s;
                $regClass_s  = "configured";

                push @{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{RegInput}}, {( NAME    => $regName_s,
                                                                                  VALUE   => $regVal_s,
                                                                                  MASK    => $regMsk_s,
                                                                                  STATUS  => "FILLED",
                                                                                  DESC    => $regDesc_s,
                                                                                  CLASS   => $regClass_s,
                                                                               )};
                $fileR_s .= sprintf("[%d%d--] %-36s => %16s (%9s) %s\n",  $CfgIdx_s,$dev_s,$regName_s, rba_IoExtFscSrv_Registers::hex2bin( $regVal_s , $regMsk_s), $regClass_s, $regDesc_s);
            }
            $fileR_s .= "+----------------------------------------------------------------------------------------------------\n\n";
        }

        # ------------------------------------------------------------------------------------------
        # rba_IoExtFscSrv_SpiBaudrate / rba_IoExtFscSrv_SpiIniBaudrate
        #
        # This tags are used to overrule the default Baudrate which is configured inside the spi.
        # ( config container SpiRbHwUnitCfg , config tag SpiRbDftBaudRate )
        #
        # The spi can overrule the default baudrate by the external device config which is pushed by FSC.
        # ( config container SpiExternalDevice , config tag SpiBaudrate )
        #
        # if we have different baudrates for init time and run time we need two HW config which are mapped on one CS
        # Then we can select different baudrates for several jobs which use the same HW Unit
        # ------------------------------------------------------------------------------------------
        if (exists $currentCfg_ph->{rba_IoExtFscSrv_SpiRunBaudrate}) # overrule the baudrate for all spi sequences
        {
            $DB_ph->{datCfg}{$CfgIdx_s}{SpiRunBaudrate} = $currentCfg_ph->{rba_IoExtFscSrv_SpiRunBaudrate}{content};
        }
        if (exists $currentCfg_ph->{rba_IoExtFscSrv_SpiIniBaudrate}) # overrule all baudrates for the init sequences
        {
            $DB_ph->{datCfg}{$CfgIdx_s}{SpiIniBaudrate} = $currentCfg_ph->{rba_IoExtFscSrv_SpiIniBaudrate}{content};
        }

        $fileR_s .= "+---------------------------------------------------------------------------------------------------- \n".
                    "| SPI Baudrate configuration  (used by all devices of this configset                                | \n".
                    "+---------------------------------------------------------------------------------------------------- \n".
                    "| ConfigSet   : [".$CfgIdx_s."] ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."                              \n".
                    "|                                                                                                     \n";
        if (exists $DB_ph->{datCfg}{$CfgIdx_s}{SpiRunBaudrate})
        {
            $fileR_s .= "| SPI RunTime Baudrate : ".$DB_ph->{datCfg}{$CfgIdx_s}{SpiRunBaudrate}."\n";
        }
        else
        {
            $fileR_s .= "| SPI RunTime Baudrate : use SPI default \n";
        }

        if (exists $DB_ph->{datCfg}{$CfgIdx_s}{SpiIniBaudrate})
        {
            $fileR_s .= "| SPI IniTime Baudrate : ".$DB_ph->{datCfg}{$CfgIdx_s}{SpiIniBaudrate}."\n";
        }
        else
        {
            $fileR_s .= "| SPI IniTime Baudrate : use SPI default \n";
        }
        $fileR_s .= "+----------------------------------------------------------------------------------------------------\n\n";

        $DB_ph->{datCfg}{$CfgIdx_s}{NumBaudrate} = 1;   #setup default

        # check if we use 2 different baudrates
        if(   (  exists $DB_ph->{datCfg}{$CfgIdx_s}{SpiRunBaudrate}) && (!(exists $DB_ph->{datCfg}{$CfgIdx_s}{SpiIniBaudrate}) )
           || (!(exists $DB_ph->{datCfg}{$CfgIdx_s}{SpiRunBaudrate}) &&   (exists $DB_ph->{datCfg}{$CfgIdx_s}{SpiIniBaudrate}) )
           || ( (exists $DB_ph->{datCfg}{$CfgIdx_s}{SpiRunBaudrate}) &&   (exists $DB_ph->{datCfg}{$CfgIdx_s}{SpiIniBaudrate})
                 &&    ($DB_ph->{datCfg}{$CfgIdx_s}{SpiRunBaudrate}  !=           $DB_ph->{datCfg}{$CfgIdx_s}{SpiIniBaudrate})
              )
           )
        {
            $DB_ph->{datCfg}{$CfgIdx_s}{NumBaudrate} = 2;

            $fileR_s .= "| we have two different baudrates for the device                                                       \n".
                        "|                                                                                                      \n".
                        "| -> we need 2 devices on the same Chipselect inside the same SPI HW unit                              \n".
                        "|    to be able to switch the Baudrates                                                                \n".
                        "|                                                                                                      \n".
                        "| please configure  Fsc_x  AND  Fsc_x_Ini  on the same Chipselect                                      \n".
                        "+----------------------------------------------------------------------------------------------------\n\n";
        }

        #-------------------------------------------------------------------------------------------
        # increment the index of the configuration set
        #-------------------------------------------------------------------------------------------
        $CfgIdx_s++;
    } # foreach my $currentCfg_ph (sort { $a->{rba_IoExtFscSrv_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscSrv_ConfigSet__KEY}{content} } @{$ECUC_ph->{rba_IoExtFscSrv_ConfigSet}})

    #-------------------------------------------------------------------------------------------
    # get the maxChannel per device to create the channel ram variables
    #
    # search until the device number is not known by any config sets
    #-------------------------------------------------------------------------------------------
    my $dev_s = 0;
    my $maxCha_s = 0;
    do
    {
        $maxCha_s = 0;
        foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
        {
            if (    ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}                 )
                 && ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}         )
                 && ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{numCha} )
               )
            {
                if ( $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{numCha} > $maxCha_s )
                {
                    $maxCha_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{numCha};
                }
            }
        }
        if ($maxCha_s > 0)
        {
            $DB_ph->{maxCha}{$dev_s} = $maxCha_s;
        }
        $dev_s++;
    } while ( $maxCha_s > 0 );

    my $rba_IoExtFscSrv_Pb_def_s = "/*---------------------------------------------------------------------------*/\n";

    my $rba_IoExtFscSrv_Pb_ext_s = "/*---------------------------------------------------------------------------*/\n".
                                   "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                            \n".
                                   "#include \"rba_IoExtFscSrv_MemMap.h\"                                          \n";
    my $rba_IoExtFscSrv_Pb_s     = "/*---------------------------------------------------------------------------*/\n".
                                   "/* post build index                                                          */\n".
                                   "/*---------------------------------------------------------------------------*/\n".
                                   "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                            \n".
                                   "#include \"rba_IoExtFscSrv_MemMap.h\"                                          \n";
    my $rba_IoExtFscSrv_Pb_cas_s = "/*---------------------------------------------------------------------------*/\n".
                                   "/* post build data                                                           */\n".
                                   "/*---------------------------------------------------------------------------*/\n".
                                   "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                            \n".
                                   "#include \"rba_IoExtFscSrv_MemMap.h\"                                          \n".
                                   "const rba_IoExtFscSrv_PbC_tst  rba_IoExtFscSrv_Pb_cast[RBA_IOEXTFSCSRV_NUM_PB]=\n".
                                   "{                                                                              \n";
    #------------------------------------------------------------------------------------------------------
    # Postbuild ConfigType Selection - new method for AR4.1.1-AR4.2.1 (first requester DGS-EC)
    # This change is necessary to support configuration of differences between ConfigSets, to reduce
    # configuration complexity. It is handled by BCT framework and EcuC, but we have to adapt to a
    # new naming convention.
    # The naming convention for MultipleConfigurationContainers "<configSetContainerDefinitionName>[_<variantSuffix>]
    # and for PostBuildVariantCriterion  "<Mip>_Config[_PredefinedVariants.shortNames]" can be supported by
    # a BSW Driver in parallel also with a redefine. In short words a redefine like this is needed:
    # define <Mip>_Config[_PredefinedVariants.shortNames]  <configSetContainerDefinitionName >[_PredefinedVariants.shortNames]
    #------------------------------------------------------------------------------------------------------
    my $rba_IoExtFscSrv_Pb_redef_ext_s = "/*---------------------------------------------------------------------   */\n".
                                         "/* redefines for AR4.1.1-AR4.2.1                                          */\n".
                                         "/* setup always redefine which is used in case we have only on config set */\n".
                                         "#define rba_IoExtFscSrv_Config ".$DB_ph->{datCfg}{0}{CfgName}.             "\n".
                                         "/* setup redefines which are used in case we have many config set         */\n";

    foreach $CfgIdx_s (sort keys %{$DB_ph->{datCfg}})
    {
        #-------------------------------------------------------------------------------------------
        # setup rba_IoExtFscSrv_Pb_cas_s[]
        #   typedef struct
        #   {
        #       const rba_IoExtFscSrv_DeviceC_tst   * Dev_pca;        /* ptr to array of device FLASH data */
        #             rba_IoExtFscSrv_Device_tst    * Dev_pa;         /* ptr to array of device RAM   data */
        #       const rba_IoExtFscSrv_MethodC_tst   * Method_pca;     /* ptr to array of Method FLASH data */
        #             rba_IoExtFscSrv_Method_tst    * Method_pa;      /* ptr to array of Method RAM   data */
        #       const rba_IoExtFscSrv_DiagC_tst     * Diag_pca;       /* ptr to array of Diag   FLASh data */
        #       const rba_IoExtFscSrv_RegMonC_tst   * RegMon_pca;     /* ptr to array of Regmon FLASH data */
        #
        #       uint16                                nrDev_u16;      /* number of devices                 */
        #       uint16                                nrMethod_u16;   /* number of methods                 */
        #       uint16                                nrDiag_u16;     /* number of diag instances          */
        #       uint16                                nrRegMon_u16;   /* number of RegMon entries          */
        #   } rba_IoExtFscSrv_PbC_tst;
        #-------------------------------------------------------------------------------------------
        $rba_IoExtFscSrv_Pb_cas_s     .= "    { /* [P".$CfgIdx_s."] ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}." */                  \n".
                                         "       &rba_IoExtFscSrv_P".$CfgIdx_s."_Device_cast[0], /* ptr to device FLASH data  */ \n".
                                         "       &rba_IoExtFscSrv_Device_ast[0],     /* ptr to device RAM   data  */ \n".
                                         "       &rba_IoExtFscSrv_P".$CfgIdx_s."_Method_cast[0], /* ptr to method FLASH data  */ \n".
                                         "       &rba_IoExtFscSrv_Method_ast[0],     /* ptr to method RAM   data  */ \n".
                                         "       &rba_IoExtFscSrv_P".$CfgIdx_s."_Diag_cast[0],   /* ptr to diag   FLASH data  */ \n";
        if ( $DB_ph->{rules}{RegMon} eq "enable" )
        {
            $rba_IoExtFscSrv_Pb_cas_s .= "       &rba_IoExtFscSrv_P".$CfgIdx_s."_RegMon_cast[0], /* ptr to RegMon FLASH data  */ \n";
        }
        $rba_IoExtFscSrv_Pb_cas_s     .= "        RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_DEV,        /* number of devices         */ \n".
                                         "        RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_METHOD,     /* number of methods         */ \n";
        if ( $DB_ph->{rules}{RegMon} eq "enable" )
        {
        $rba_IoExtFscSrv_Pb_cas_s     .= "        RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_DIAG,       /* number of diag inst       */ \n".
                                         "        RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_REGMON      /* number of RegMon          */ \n";
        }
        else
        {
        $rba_IoExtFscSrv_Pb_cas_s     .= "        RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_DIAG        /* number of diag inst       */ \n";
        }
        $rba_IoExtFscSrv_Pb_cas_s     .= "    },                                                                                 \n";

        #-------------------------------------------------------------------------------------------
        # setup rba_IoExtFscSrv_Pb_s
        #-------------------------------------------------------------------------------------------
        $rba_IoExtFscSrv_Pb_s           .= "const rba_IoExtFscSrv_ConfigType ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}." = RBA_IOEXTFSCSRV_CFGID_".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."; \n";
        $rba_IoExtFscSrv_Pb_def_s       .= "#define RBA_IOEXTFSCSRV_CFGID_".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}." ".$CfgIdx_s."\n";
        $rba_IoExtFscSrv_Pb_ext_s       .= "extern const rba_IoExtFscSrv_ConfigType ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}.";\n";
        $rba_IoExtFscSrv_Pb_redef_ext_s .= "#define rba_IoExtFscSrv_Config".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}." ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."\n";

    } # foreach $CfgIdx_s (sort keys %{$DB_ph->{datCfg}})

    $rba_IoExtFscSrv_Pb_cas_s .= "};                                                        \n";
    # remove trailing comma because of the CCecker
    $rba_IoExtFscSrv_Pb_cas_s =~ s/(.+),/$1 /s;

    $rba_IoExtFscSrv_Pb_cas_s .= "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED        \n".
                                 "#include \"rba_IoExtFscSrv_MemMap.h\"                     \n";

    #add the not unique config sets - if any
    $rba_IoExtFscSrv_Pb_s           .= "/* duplicate configsets */\n";
    $rba_IoExtFscSrv_Pb_ext_s       .= "/* duplicate configsets */\n";
    $rba_IoExtFscSrv_Pb_redef_ext_s .= "/* duplicate configsets */\n";

    foreach my $CfgElement_s (sort keys %{$DB_ph->{CfgAsso}})
    {
        if( 0 < scalar @{$DB_ph->{CfgAsso}{$CfgElement_s}} )
        {
            foreach my $CfgName ( sort @{$DB_ph->{CfgAsso}{$CfgElement_s}} )
            {
                $rba_IoExtFscSrv_Pb_s     .= "const rba_IoExtFscSrv_ConfigType ".$CfgName." = RBA_IOEXTFSCSRV_CFGID_".$CfgElement_s."; \n";
                $rba_IoExtFscSrv_Pb_ext_s .= "extern const rba_IoExtFscSrv_ConfigType ".$CfgName.";\n";

                my $CfgNameExt = "";
                $CfgName    =~ /rba_IoExtFscSrv_ConfigSet(.*)/;
                # check if there is any configset extension
                if (defined $1)
                {
                    $CfgNameExt = $1;
                }

                $rba_IoExtFscSrv_Pb_redef_ext_s .= "#define rba_IoExtFscSrv_Config".$CfgNameExt." ".$CfgName."\n";
            }
        }
    }
    $rba_IoExtFscSrv_Pb_ext_s .= "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED        \n".
                                 "#include \"rba_IoExtFscSrv_MemMap.h\"                   \n\n";
    $rba_IoExtFscSrv_Pb_s     .= "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED        \n".
                                 "#include \"rba_IoExtFscSrv_MemMap.h\"                   \n\n";

    #-------------------------------------------------------------------------------------------
    # write defines which hold number of config sets
    #-------------------------------------------------------------------------------------------
    $fileH_s .= "#define RBA_IOEXTFSCSRV_NUM_PB  ".$DB_ph->{numCfg}."u \n\n";

    #-------------------------------------------------------------------------------------------
    # write defines which hold device count of each config set and over all maximum
    #-------------------------------------------------------------------------------------------
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        $fileH_s .= "#define RBA_IOEXTFSCSRV_P". $CfgIdx_s."_NUM_DEV  ".($DB_ph->{datCfg}{$CfgIdx_s}{maxDev}+1)." \n";
    }
    $fileH_s .= "#define RBA_IOEXTFSCSRV_ALL_NUM_DEV  ".($DB_ph->{maxDev}+1)."u \n\n";

    #-------------------------------------------------------------------------------------------
    # write defines which hold device type of each config set and over all used types
    #-------------------------------------------------------------------------------------------
    $fileH_s .= "\n";
    foreach my $types_s ( sort keys %{$DB_ph->{alldevType}} )
    {
        $fileH_s .= "#define RBA_IOEXTFSCSRV_".$types_s."_USED_IN_SYSTEM\n";
    }

    # type define for each configured device
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}} )
        {
            $fileH_s .= "#define RBA_IOEXTFSCSRV_P". $CfgIdx_s."_D".$dev_s."_".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType}."\n";
        }
    }
    $fileH_s .= "\n";

    #-------------------------------------------------------------------------------------------
    # write defines which hold device count of each config set and over all maximum
    #-------------------------------------------------------------------------------------------
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}} )
        {
            $fileH_s .= "#define RBA_IOEXTFSCSRV_P". $CfgIdx_s."_D".$dev_s."_NUM_CHA  ".($DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{numCha})."u\n";
        }
    }

    foreach my $dev_s ( sort keys %{$DB_ph->{maxCha}} )
    {
        $fileH_s .= "#define RBA_IOEXTFSCSRV_D".$dev_s."_ALL_NUM_CHA  ".($DB_ph->{maxCha}{$dev_s})."u\n";
    }

    #-------------------------------------------------------------------------------------------
    # move the local strings to autogenerated files strings
    #-------------------------------------------------------------------------------------------
    $fileH_s .= $rba_IoExtFscSrv_Pb_def_s .$rba_IoExtFscSrv_Pb_redef_ext_s.  $rba_IoExtFscSrv_Pb_ext_s;
    $fileC_s .= $rba_IoExtFscSrv_Pb_s . $rba_IoExtFscSrv_Pb_cas_s ;

    #-------------------------------------------------------------------------------------------
    # push signals to the sig layer of the Fsc
    #-------------------------------------------------------------------------------------------
    if ( $DB_ph->{action} eq "FORWARD" )
    {
        foreach my $dev_s (0..$DB_ph->{maxDev})
        {
            rba_IoExtFscSrv_EcucProc::Push("rba_IoExtFscSrv",["rba_IoSigFsc"],
                               { rba_IoSigFsc__KEY   => {content => "rba_IoSigFsc"},
                                 FileRef             => "rba_IoExtFscSrv_EcucProc.pm",
                                 Module              => "rba_IoExtFscSrv",
                                 rba_IoSigFsc_Subcmp => { rba_IoSigFsc_Subcmp__KEY  => { content => "rba_IoExtFscSrv"},
                                                          FileRef                   => "rba_IoExtFscSrv_EcucProc.pm",
                                                          Module                    => "rba_IoExtFscSrv",
                                                          rba_IoSigFsc_Signal       => [
                                                                                         { rba_IoSigFsc_Signal__KEY => { content => "C_".$dev_s."_VER_SW" },
                                                                                           FileRef                  => "rba_IoExtFscSrv_EcucProc.pm",
                                                                                           Module                   => "rba_IoExtFscSrv",
                                                                                           rba_IoSigFsc_SignalType  => [ {content => "GetVar"  },]
                                                                                         },
                                                                                         { rba_IoSigFsc_Signal__KEY => { content => "C_".$dev_s."_VER_HW" },
                                                                                           FileRef                  => "rba_IoExtFscSrv_EcucProc.pm",
                                                                                           Module                   => "rba_IoExtFscSrv",
                                                                                           rba_IoSigFsc_SignalType  => [ {content => "GetVar"  },]
                                                                                         },
                                                                                         { rba_IoSigFsc_Signal__KEY => { content => "C_".$dev_s."_DRVEN"  },
                                                                                           FileRef                  => "rba_IoExtFscSrv_EcucProc.pm",
                                                                                           Module                   => "rba_IoExtFscSrv",
                                                                                           rba_IoSigFsc_SignalType  => [ {content => "GetVar"  },]
                                                                                         },
                                                                                         { rba_IoSigFsc_Signal__KEY => { content => "C_".$dev_s."_ERR"    },
                                                                                           FileRef                  => "rba_IoExtFscSrv_EcucProc.pm",
                                                                                           Module                   => "rba_IoExtFscSrv",
                                                                                           rba_IoSigFsc_SignalType  => [ {content => "GetDiag" },]
                                                                                         },
                                                                                       ]
                                                        },
                               },
                               "/RB/RBA/rba_IoSigFsc/EcucModuleDefs",
                               $DB_ph->{dir}{dumps}
                              );
        }
    }

    ################################################################################################
    #                                                                                              #
    #     GGGG EEEEE TTTTT V   V   A   RRRR     setup defines for the GetVar interfaces            #
    #    G     E       T   V   V  A A  R   R                                                       #
    #    G     E       T   V   V A   A R   R    there is a set of defines for each device          #
    #    G  GG EEE     T   V   V AAAAA RRRR     so this loop depends only from number of devices   #
    #    G   G E       T   V   V A   A R R                                                         #
    #    G   G E       T    V V  A   A R  R                                                        #
    #     GGG  EEEEE   T     V   A   A R   R                                                       #
    #                                                                                              #
    ################################################################################################
    $fileH_s .= "/*------------------------------------------------------------------------------------------------*/ \n".
                "/* rba_IoExtFscSrv_GetVar      (SIGNAL, DST_PTR)       each device support this set of signals    */ \n".
                "/*                              |                                                                 */ \n".
                "/*                              C_0_VER_SW                                                        */ \n".
                "/*                              C_0_VER_HW                                                        */ \n".
                "/*                              C_0_DRVEN                                                         */ \n".
                "/*                                                                                                */ \n".
                "/*------------------------------------------------------------------------------------------------*/ \n".
                "#define rba_IoExtFscSrv_GetVar(SIGNAL, DST_PTR)       RBA_IOEXTFSCSRV_GETVAR_##SIGNAL(DST_PTR)       \n".
                "/*------------------------------------------------------------------------------------------------*/ \n";

    # loop over maximum of devices
    foreach my $dev_s (0..$DB_ph->{maxDev})
    {
        $fileH_s .= "/* Getvar interfaces for device ".$dev_s." of ".$DB_ph->{maxDev}." */\n";
        $fileH_s .= "#define RBA_IOEXTFSCSRV_GETVAR_C_".$dev_s."_VER_SW(DST_PTR)     rba_IoExtFscSrv_GetSWVersionInfo((DST_PTR))                      \n";
        $fileH_s .= "#define RBA_IOEXTFSCSRV_GETVAR_C_".$dev_s."_VER_HW(DST_PTR)     rba_IoExtFscSrv_GetHWVersionInfo(".$dev_s."u,(DST_PTR))          \n";
        $fileH_s .= "#define RBA_IOEXTFSCSRV_GETVAR_C_".$dev_s."_DRVEN(DST_PTR)      rba_IoExtFscSrv_RDDrven         (".$dev_s."u,(DST_PTR),NULL_PTR) \n";
    }
    $fileH_s .= "\n";

    ################################################################################################
    #                                                                                              #
    #    DDD   IIIII   A    GGGG       setup defines for the GetDiag interfaces                    #
    #    D  D    I    A A  G           - collect diag instance over all postbuild variants         #
    #    D   D   I   A   A G             and generate defines which hold no postbuild information  #
    #    D   D   I   AAAAA G  GG                                                                   #
    #    D   D   I   A   A G   G                                                                   #
    #    D  D    I   A   A G   G                                                                   #
    #    DDD   IIIII A   A  GGG                                                                    #
    #                                                                                              #
    ################################################################################################
    $fileH_s .= "/*------------------------------------------------------------------------------------------------*/ \n".
                "/* DIAG stuff                                                                                     */ \n".
                "/*------------------------------------------------------------------------------------------------*/ \n".
                "                                                                                                     \n";
    $fileC_s .= "/*------------------------------------------------------------------------------------------------*/ \n".
                "/* DIAG stuff                                                                                     */ \n".
                "/*------------------------------------------------------------------------------------------------*/ \n".
                "                                                                                                     \n";
    #-------------------------------------------------------------------------------------------
    # collect diag instance over all postbuild variants
    #-------------------------------------------------------------------------------------------
    my %Diag_h;
    $CfgIdx_s = 0;

    foreach my $currentCfg_ph (sort { $a->{rba_IoExtFscSrv_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscSrv_ConfigSet__KEY}{content} } @{$ECUC_ph->{rba_IoExtFscSrv_ConfigSet}})
    {
        foreach my $currentSeq_ph (sort { $a->{rba_IoExtFscSrv_Seq__KEY}{content} cmp $b->{rba_IoExtFscSrv_Seq__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_Seq}})
        {
            $currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content} =~ m/DEV(\d+)/;
            my $dev_s = $1;

            # add a default instance for the device to be compatible to older version
            $Diag_h{$CfgIdx_s}{"C_".$dev_s."_ERR"} = 1 << $dev_s ;
            #---------------------------------------------------------------------------------------
            #  collect the diagnosis instances
            #---------------------------------------------------------------------------------------
            if (exists $currentSeq_ph->{rba_IoExtFscSrv_Diag})
            {
                foreach my $currentDiag_ph (sort { $a->{content} cmp $b->{content} } @{$currentSeq_ph->{rba_IoExtFscSrv_Diag}})
                {
                    my $DiagName_s = $currentDiag_ph->{content};

                    #---------------------------------------------------------------------------------------
                    #  get name of configuration source
                    #---------------------------------------------------------------------------------------
                    my $module_s = "no_info";
                    if (exists $currentDiag_ph->{Module})
                    {
                        $module_s = $currentDiag_ph->{Module};
                    }
                    my $fileref_s = "no_info";
                    if (exists $currentDiag_ph->{FileRef})
                    {
                        $fileref_s = $currentDiag_ph->{FileRef};
                    }

                    # check name against blanks
                    if ($DiagName_s =~ m/\s/)
                    {
                        conf_process::Exit("# ERROR (rba_IoExtFscSrv_EcucProc.pm) - eval_glob()                \n". ### error
                                           "#                                                                  \n". ### error
                                           "# XML-Tag <rba_IoExtFscSrv_Seq><rba_IoExtFscSrv_Diag> hold blanks  \n". ### error
                                           "#                                                                  \n". ### error
                                           "# wrong content >".$DiagName_s."<                                  \n". ### error
                                           "#                                                                  \n". ### error
                                           "# CfgSet:".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."                  \n". ### error
                                           "# Module:".$module_s."                                             \n". ### error
                                           "# File  :".$fileref_s."                                            \n". ### error
                                           "#                                                                  \n"  ### error
                                          );                                                                        ### error
                    }

                    # add the current device to the list of this instance name
                    $Diag_h{$CfgIdx_s}{$DiagName_s} |= 1 << $dev_s ;
                } # foreach my $currentDiag_ph (sort { $a->{content} cmp $b->{content} } @{$currentSeq_ph->{rba_IoExtFscSrv_Diag}})
            }
        } #foreach my $currentSeq_ph (sort { $a->{rba_IoExtFscSrv_Seq__KEY}{content} cmp $b->{rba_IoExtFscSrv_Seq__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_Dev}})

        #-------------------------------------------------------------------------------------------
        # increment the index of the configuration set
        #-------------------------------------------------------------------------------------------
        $CfgIdx_s++;
    }

    #---------------------------------------------------------------------------------------
    # collect all diag instances of all config sets in a separate variable to get a overall list
    # - starting with the config set with less amount of diag instances
    #---------------------------------------------------------------------------------------
    my %DiagAll_h ;
    my $DiagAllIdx_s = 0;
    # loop over all config sets - starting with the config which hold less amount of diags
    foreach my $diagIdx_s (sort { scalar(keys %{$Diag_h{$a}})<=>scalar(keys %{$Diag_h{$b}}) } keys %Diag_h)
    {
        # loop over all names of this config set
        foreach my $DiagName_s ( sort keys %{$Diag_h{$diagIdx_s}})
        {
            #add name if new
            if (!( exists $DiagAll_h{$DiagName_s} ))
            {
                $DiagAll_h{$DiagName_s} = $DiagAllIdx_s;
                $DiagAllIdx_s++;
            }
        }
    }
    #---------------------------------------------------------------------------------------
    # create also the inverted hash (key <-> value)
    #---------------------------------------------------------------------------------------
    my %DiagAllIdx_h = reverse %DiagAll_h;

    #---------------------------------------------------------------------------------------
    # create the enum (which is used by all config sets)
    #---------------------------------------------------------------------------------------
    $fileH_s .= "/* -------------------------------------------------------------------------------------- */ \n".
                "/* Diag enum used for all config sets                                                     */ \n".
                "/* ---------------------------------------------------------------------------------------*/ \n".
                "typedef enum                                                                                 \n".
                "{                                                                                            \n";

    foreach my $DiagName_s ( sort { $DiagAll_h{$a} <=> $DiagAll_h{$b} } keys %DiagAll_h)
    {
        $fileH_s .= sprintf("    RBA_IOEXTFSCSRV_DIAGID_%-40s = %3u,\n",$DiagName_s,$DiagAll_h{$DiagName_s} );
    }
    $fileH_s .= "}rba_IoExtFscSrv_DiagId_ten;  \n\n";

    # remove trailing comma because of the CCecker
    $fileH_s =~ s/(.+),/$1 /s;

    #---------------------------------------------------------------------------------------
    # create the interface redefine for the diag name (which is used by all config sets)
    #---------------------------------------------------------------------------------------
    $fileH_s .= "/*---------------------------------------------------------------------------------*/ \n".
                "/* rba_IoExtFscSrv_GetDiag (SIGNAL, PTR)                                           */ \n".
                "/*                          |                                                      */ \n".
                "/*                          C_0_ERR                                                */ \n".
                "/*                          C_1_ERR                                                */ \n".
                "/*                          ..                                                     */ \n".
                "/*---------------------------------------------------------------------------------*/ \n".
                "#define rba_IoExtFscSrv_GetDiag(SIGNAL, PTR)   RBA_IOEXTFSCSRV_GETDIAG_##SIGNAL(PTR)  \n".
                "                                                                                      \n";
    foreach my $DiagName_s ( sort keys %DiagAll_h)
    {
        $fileH_s .= sprintf("#define RBA_IOEXTFSCSRV_GETDIAG_%-20s rba_IoExtFscSrv_GetDiagInfo(RBA_IOEXTFSCSRV_DIAGID_%-20s, PTR) \n",$DiagName_s."(PTR)",$DiagName_s);
    }
    $fileH_s .= "\n";

    #---------------------------------------------------------------------------------------
    # get the diagnosis count/maxindex of each config set
    #---------------------------------------------------------------------------------------
    my %DiagMaxIdx_h;
    # loop over all config sets
    foreach my $CfgIdx_s ( sort keys %Diag_h)
    {
        $DiagMaxIdx_h{$CfgIdx_s} = 0;
        foreach my $DiagName_s ( sort keys %{$Diag_h{$CfgIdx_s}})
        {
            if ($DiagMaxIdx_h{$CfgIdx_s} < $DiagAll_h{$DiagName_s} )
            {
                $DiagMaxIdx_h{$CfgIdx_s} = $DiagAll_h{$DiagName_s};
            }
        }
        $fileH_s .= "#define RBA_IOEXTFSCSRV_P".$CfgIdx_s."_MAX_DIAG   ".($DiagMaxIdx_h{$CfgIdx_s}  )."u\n";
        $fileH_s .= "#define RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_DIAG   ".($DiagMaxIdx_h{$CfgIdx_s}+1)."u\n";
    }
    $fileH_s .= "\n";
    $fileH_s .= "#define RBA_IOEXTFSCSRV_ALL_MAX_DIAG ".((scalar keys %DiagAll_h)-1)."u\n";
    $fileH_s .= "#define RBA_IOEXTFSCSRV_ALL_NUM_DIAG ". (scalar keys %DiagAll_h)   ."u\n\n";

    #---------------------------------------------------------------------------------------
    # create the RAM variable for the diagnosis instances (once for all config sets with max length)
    #---------------------------------------------------------------------------------------
    $fileC_s .= "#define RBA_IOEXTFSCSRV_START_SEC_VAR_CLEARED_UNSPECIFIED                             \n".
                "#include \"rba_IoExtFscSrv_MemMap.h\"                                                 \n".
                "rba_IoExtFscSrv_Diag_tst  rba_IoExtFscSrv_Diag_ast[RBA_IOEXTFSCSRV_ALL_NUM_DIAG];     \n".
                "#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED                              \n".
                "#include \"rba_IoExtFscSrv_MemMap.h\"                                               \n\n";
    #---------------------------------------------------------------------------------------
    # create the FLASH variable for the diagnosis instances (one for each config set)
    #---------------------------------------------------------------------------------------
    $fileH_s .= "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED        \n".
                "#include \"rba_IoExtFscSrv_MemMap.h\"                      \n";
    $fileC_s .= "#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED        \n".
                "#include \"rba_IoExtFscSrv_MemMap.h\"                      \n";
    foreach my $CfgIdx_s ( sort keys %Diag_h)
    {
        $fileH_s .= "extern const rba_IoExtFscSrv_DiagC_tst  rba_IoExtFscSrv_P".$CfgIdx_s."_Diag_cast[RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_DIAG];\n";

        $fileC_s .= "const rba_IoExtFscSrv_DiagC_tst  rba_IoExtFscSrv_P".$CfgIdx_s."_Diag_cast[RBA_IOEXTFSCSRV_P".$CfgIdx_s."_NUM_DIAG]= \n".
                    "{                                                                                                                  \n";
        # loop to maximum diag index of this config set
        foreach my $DiagIdx_s ( 0..$DiagMaxIdx_h{$CfgIdx_s})
        {
            # get the name which is located on this index
            my $DiagName_s = $DiagAllIdx_h{$DiagIdx_s};

            # check if this name is used in this config set
            if ( exists $Diag_h{$CfgIdx_s}{$DiagName_s} )
            {
                $fileC_s .= "    { 0x".sprintf("%04X",$Diag_h{$CfgIdx_s}{$DiagName_s})."u }, /* [".$DiagIdx_s."] ".$DiagName_s."  */  \n";
            }
            else
            {
                $fileC_s .= "    { RBA_IOEXTFSCSRV_DIAGC_TST_NULL }, /* [".$DiagIdx_s."] not used for this config set */  \n";
            }
        }
        $fileC_s .= "};                                                                                                               \n";
        # remove trailing comma because of the CCecker
        $fileC_s =~ s/(.+),/$1 /s;

    }
    $fileH_s .= "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED     \n".
                "#include \"rba_IoExtFscSrv_MemMap.h\"               \n\n";
    $fileC_s .= "#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED    \n".
                "#include \"rba_IoExtFscSrv_MemMap.h\"               \n\n";

    return($fileC_s , $fileH_s, $danger_s.$fileR_s );
}

#---------------------------------------------------------------------------------------------------
#
# DumpLocalHash
#
# This routine creates a dump of any hash (referenced by pointer $hashToDump)
# and writes it to the file with name $DumpFile.
#
# \param   [0]  dump-file
#          [1]  hash to dump
#
#---------------------------------------------------------------------------------------------------
sub DumpLocalHash
{
    # formal parameters
    my $DumpFile   = $_[0];          # file to generate
    my $hashToDump = $_[1];

    my $dumper = Data::Dumper->new([\%{$hashToDump}], ["*Var"]);
    $dumper->Sortkeys(1);
    $dumper->Indent(3);
    my $dump = $dumper->Dump;
    conf_process::GenerateFile($DumpFile,$dump);

}
#---------------------------------------------------------------------------------------------------
#
# DumpLocalArray
#
# This routine creates a dump of any array (referenced by pointer $arrayToDump)
# and writes it to the file with name $DumpFile.
#
# \param   [0]  dump-file
#          [1]  array to dump
#
#---------------------------------------------------------------------------------------------------
sub DumpLocalArray
{
    # formal parameters
    my $DumpFile    = $_[0];          # file to generate
    my $arrayToDump = $_[1];


    my $dumper = Data::Dumper->new([\@{$arrayToDump}], ["*Var"]);
    $dumper->Sortkeys(1);
    $dumper->Indent(3);
    my $dump = $dumper->Dump;

    conf_process::GenerateFile($DumpFile,$dump);

}
#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
    return(1);
}
