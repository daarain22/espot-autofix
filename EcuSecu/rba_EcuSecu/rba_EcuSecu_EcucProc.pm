#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:BASD$
# $Namespace_:\Comp\rba_EcuSecu$
# $Class_____:PM$
# $Name______:rba_EcuSecu_EcucProc$
# $Variant___:AR40.3.0.2$
# $Revision__:0$
#**********************************************************************************************************************
#</BASDKey>

package rba_EcuSecu_EcucProc;

#-- pragmas
use strict;
use warnings;

#-- modules
use conf_process;
use Data::Dumper;
use Math::BigInt;

#-- constants
use constant ECUSECUASW => 0;
use constant ECUSECUSRV => 1;
use constant HSM        => 2;

use constant HSM_START_OFFSET => 0x100;

#-- package local variables

#
# My own bool type; good for readability
#
my %xBool_h = qw(
  1           TRUE
  0           FALSE
);

#
# Config data prepared for log output
#
#  %cfgData_h =
#         (
#           'CPU_INFORMATION' => {
#                                  ...
#                                 },
#           'CRYPTOBJS' => [
#                            ...
#                           ],
#           'HSM_FREQUENCY' => {
#                                ...
#                              }
#           'MISC' => {
#                     ...
#                     }
#       );
#
#
my %cfgData_h = ();

#
# The hash cfgHexStruc_h contains the structure of the generated config hex file
#
#  %cfgHexStruc_h =
#         (
#          # flags and numbers
#          'NUM' => {}
#          'STFLAGS' => []
#
#           # crypto objects
#          'CRYPTOBJS' => []
#
#           # reference to crc32 digest
#          'REF_CRC32_DIGEST' => []
#
#           # usage mappings
#          'PROP_USAGEMAPSTRUC' => []
#          'PROP_USAGEMAPCRYOBJ' => []
#
#           # crypto objects properties
#          'PROP_M17PUB' => []
#          'PROP_M17SYM' => []
#          'PROP_AESKEY' => []
#          'PROP_CERTIF' => []
#          'PROP_OBJTID' => []
#          'PROP_RSAKEY' => []
#          'PROP_SECDAT' => []
#
#           # crypto object properties which contain arrays instead of scalar values
#          'PROP_M17PUB_MODULUS' => []
#          'PROP_M17SYM_MODULUS' => []
#          'PROP_AESKEY_TESTSTRING' => []
#          'PROP_CERTIF_SUBJ' => [],
#          'PROP_CERTIF_CERT' => [],
#          'PROP_OBJTID_CODED' => [],
#          'PROP_RSAKEY_KEY' => [],
#          'PROP_RSAKEY_EXP' => [],
#          'PROP_SECDAT_TESTSTRING' => []*
#
#           # crc32 digest
#          'CRC32_DIGEST' => []
#
#         )
#
my %cfgHexStruc_h = ();

#
# The hash ecucCryObjs_h contains the data of the crypto objects which has to be generated in the config hexfile:
#  - it contains in "ByName" all crypto object sorted by name; name is the enum element of rba_CryObj_xPreDefObject_ten
#  - it contains in "ByOrder" all crypto objects sorted order of storage in the generated hex file
#     - component CRYPTOBJS contains attributes which are common for each crypto object, like ObjectTypeId
#       and PreDefObjID
#  - element ECUSECUSRVFLAGS contain status bits which are used only in EcuSecuSrv
#  - element HSMFLAGS contain status bits which are used only in EcuSecuSrv
#  - element RTTD contains RTTD specific data
#  - element RAMOSWAIT contains wait time for RAM OS
#
# %ecucCryObjs_h = (
#         'ByName' => {
#                       'rba_CryObj_AESKey_16_2_10_e' => {}
#                       'rba_CryObj_AESKey_16_2_11_e' => {}
#                       'rba_CryObj_AESKey_16_2_12_e' => {}
#                       ...
#                     },
#         'ByOrder' => [
#                         #0
#                         {
#                           'CRYPTOBJS' => {
#                                          },
#                           'PROPERTIES' => {
#                                           }
#                         },
#                         #1
#                         {
#                         },
#                       ],
#         'ECUSECUSRVFLAGS' => 0,
#         'HSMFLAGS' => 26,
#         'RAMOSWAIT' => 30,
#         'RTTD' => {
#                   }
#       );
#
#
#
my %ecucCryObjs_h = ();

my $xBuildTypeStr_s;
my $xBuildType_s;
my $xMachineType_s;
my $xMachineSubType_s;
my $xMachineFam_s;
my $xHsmExists_s;

#
# The hash ecucCryObjs_h contains for each controller type the following data:
#  - MEMLAY data which has to be pushed directly in the 'rba_Memlay' config data
#  - SRCHEX data which contains data for "code hex file" of HSM and EcuSecuSrv; it is of the type HXT and it is copied
#    in the "_out" directory and renamed as "rba_EcuSecuSrv.hex" or "rba_EcuSecuHsm.hex";
#    if EMPTY is 1 it is generated an empty hex file (necessary because the SWB always needs a file, independent
#    if it exists or not)
#  - CFGHEX data which contains data for "configuration hex file" for HSM and EcuSecuSrv; it is generated in the "_out"
#    directory and named as  "rba_EcuSecuSrv.hex" or "rba_EcuSecuSrv.hex";
#    if EMPTY is 1 it is generated an empty hex file
#
my %xEcuSecuConf_h = (

  ########################################
  #     settings for IFX controllers     #
  ########################################

  #
  # IFX Device 2
  #
  "MCU_RB_IFX_UC1_DEV2_B" => {

    "MEMLAY" => [
      {
        "ID"        => "ECUSECUSRV0",
        "START_ADR" => 0x8000C000,
        "END_ADR"   => 0x80017FFF,
        "PROG_TYPE" => "Reserved",
      },
    ],
    "SRCHEX" => [
      {
        "COMP"         => "ECUSECUSRV",                     #
        "FILENAME_HXT" => "rba_EcuSecuSrv_ifx_dev2_b.hxt",    # TODO here:
        "EMPTY"        => 0,                                # 1) create a ecusecusrv hexfile
      },    #    which contains ECUSECUSRV0 and
      {
        "COMP"         => "HSM",                            #    and ECUSECUSRV1
        "FILENAME_HXT" => "rba_EcuSecuHsm_ifx_dev3_bst.hxt",    # 2) set COMP HSM to EMPTY=1
        "EMPTY"        => 0,                                #
      }
    ],
    "CFGHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_GEN" => "rba_EcuSecuSrv_Cfg.hex",
        "START_ADR"    => 0x80017900,
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_GEN" => "rba_EcuSecuHsm_Cfg.hex",
        "START_ADR"    => 0x80018300,
        "EMPTY"        => 1,
      },
    ],
  },


  #
  # IFX Device 3 B step
  #
  "MCU_RB_IFX_UC1_DEV3_B" => {

    "MEMLAY" => [
      {
        "ID"        => "ECUSECUSRV0",
        "START_ADR" => 0x80010000,
        "END_ADR"   => 0x80017FFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM0",
        "START_ADR" => 0x80018100,
        "END_ADR"   => 0x8001BFFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM1",
        "START_ADR" => 0x80060100,
        "END_ADR"   => 0x8007FFFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM0_VECT",
        "START_ADR" => 0x80018000,
        "END_ADR"   => 0x800180FF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM1_VECT",
        "START_ADR" => 0x80060000,
        "END_ADR"   => 0x800600FF,
        "PROG_TYPE" => "Reserved",
      },
    ],
    "SRCHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_HXT" => "rba_EcuSecuSrv_ifx_dev3_bst.hxt",
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_HXT" => "rba_EcuSecuHsm_ifx_dev3_bst.hxt",
        "EMPTY"        => 0,
      }
    ],
    "CFGHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_GEN" => "rba_EcuSecuSrv_Cfg.hex",
        "START_ADR"    => 0x80017A00,
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_GEN" => "rba_EcuSecuHsm_Cfg.hex",
        "START_ADR"    => 0x80018300,
        "EMPTY"        => 0,
      },
    ],
  },

  #
  # IFX Device 3 C step
  #
  "MCU_RB_IFX_UC1_DEV3_C" => {

    "MEMLAY" => [
      {
        "ID"        => "ECUSECUSRV0",
        "START_ADR" => 0x80010000,
        "END_ADR"   => 0x80017FFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM0",
        "START_ADR" => 0x80018100,
        "END_ADR"   => 0x8001BFFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM1",
        "START_ADR" => 0x80060100,
        "END_ADR"   => 0x8007FFFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM0_VECT",
        "START_ADR" => 0x80018000,
        "END_ADR"   => 0x800180FF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM1_VECT",
        "START_ADR" => 0x80060000,
        "END_ADR"   => 0x800600FF,
        "PROG_TYPE" => "Reserved",
      },
    ],
    "SRCHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_HXT" => "rba_EcuSecuSrv_ifx_dev3_bst.hxt",
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_HXT" => "rba_EcuSecuHsm_ifx_dev3_bst.hxt",
        "EMPTY"        => 0,
      }
    ],
    "CFGHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_GEN" => "rba_EcuSecuSrv_Cfg.hex",
        "START_ADR"    => 0x80017A00,
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_GEN" => "rba_EcuSecuHsm_Cfg.hex",
        "START_ADR"    => 0x80018300,
        "EMPTY"        => 0,
      },
    ],
  },

  #
  # IFX Device 3 D step
  #
  "MCU_RB_IFX_UC1_DEV3_D" => {

    "MEMLAY" => [
      {
        "ID"        => "ECUSECUSRV0",
        "START_ADR" => 0x80010000,
        "END_ADR"   => 0x80017FFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM0",
        "START_ADR" => 0x80018100,
        "END_ADR"   => 0x8001BFFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM1",
        "START_ADR" => 0x80060100,
        "END_ADR"   => 0x8007FFFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM0_VECT",
        "START_ADR" => 0x80018000,
        "END_ADR"   => 0x800180FF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM1_VECT",
        "START_ADR" => 0x80060000,
        "END_ADR"   => 0x800600FF,
        "PROG_TYPE" => "Reserved",
      },
    ],
    "SRCHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_HXT" => "rba_EcuSecuSrv_ifx_dev3_bst.hxt",
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_HXT" => "rba_EcuSecuHsm_ifx_dev3_bst.hxt",
        "EMPTY"        => 0,
      }
    ],
    "CFGHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_GEN" => "rba_EcuSecuSrv_Cfg.hex",
        "START_ADR"    => 0x80017A00,
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_GEN" => "rba_EcuSecuHsm_Cfg.hex",
        "START_ADR"    => 0x80018300,
        "EMPTY"        => 0,
      },
    ],
  },

  #
  # IFX Device 4 B
  #
  "MCU_RB_IFX_UC1_DEV4_B" => {

    "MEMLAY" => [
      {
        "ID"        => "ECUSECUSRV0",
        "START_ADR" => 0x80010000,
        "END_ADR"   => 0x80017FFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM0",
        "START_ADR" => 0x80018100,
        "END_ADR"   => 0x8001BFFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM1",
        "START_ADR" => 0x80060100,
        "END_ADR"   => 0x8007FFFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM0_VECT",
        "START_ADR" => 0x80018000,
        "END_ADR"   => 0x800180FF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM1_VECT",
        "START_ADR" => 0x80060000,
        "END_ADR"   => 0x800600FF,
        "PROG_TYPE" => "Reserved",
      },
    ],
    "SRCHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_HXT" => "rba_EcuSecuSrv_ifx_dev4_b.hxt",
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_HXT" => "rba_EcuSecuHsm_ifx_dev4_b.hxt",
        "EMPTY"        => 0,
      }
    ],
    "CFGHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_GEN" => "rba_EcuSecuSrv_Cfg.hex",
        "START_ADR"    => 0x80017A00,
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_GEN" => "rba_EcuSecuHsm_Cfg.hex",
        "START_ADR"    => 0x80018300,
        "EMPTY"        => 0,
      },
    ],
  },
  ########################################
  #     settings for JDP controllers     #
  ########################################


  #
  # JDP Device 2 Cut 2
  #
  "MCU_RB_JDP_UC1_DEV2_C2" => {

    "MEMLAY" => [
      {
        "ID"        => "ECUSECUSRV0",
        "START_ADR" => 0x08FCC000,
        "END_ADR"   => 0x08FD7FFF,
        "PROG_TYPE" => "Reserved",
      },

      #      {
      #        "ID"        => "ECUSECUSRV1",
      #        "START_ADR" => 0x08FE0000,
      #        "END_ADR"   => 0x08FFFFFF,
      #        "PROG_TYPE" => "Reserved",
      #      },
    ],
    "SRCHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_HXT" => "rba_EcuSecuSrv_jdp_dev2_c2.hxt",
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_HXT" => "rba_EcuSecuHsm_jdp_dev3_c2.hxt",
        "EMPTY"        => 1,
      },
    ],
    "CFGHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_GEN" => "rba_EcuSecuSrv_Cfg.hex",
        "START_ADR"    => 0x08FD7900,
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_GEN" => "rba_EcuSecuHsm_Cfg.hex",
        "START_ADR"    => 0x0060C300,
        "EMPTY"        => 1,
      },
    ],
  },


  #
  # JDP Device 3 Cut 2
  #
  "MCU_RB_JDP_UC1_DEV3_C2" => {

    "MEMLAY" => [
      {
        "ID"        => "ECUSECUSRV0",
        "START_ADR" => 0x08FD0000,
        "END_ADR"   => 0x08FD7FFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM0",
        "START_ADR" => 0x0060C100,
        "END_ADR"   => 0x0060FFFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM1",
        "START_ADR" => 0x00610100,
        "END_ADR"   => 0x0062FFFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM0_VECT",
        "START_ADR" => 0x0060C000,
        "END_ADR"   => 0x0060C0FF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM1_VECT",
        "START_ADR" => 0x00610000,
        "END_ADR"   => 0x006100FF,
        "PROG_TYPE" => "Reserved",
      },
    ],
    "SRCHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_HXT" => "rba_EcuSecuSrv_jdp_dev3_c2.hxt",
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_HXT" => "rba_EcuSecuHsm_jdp_dev3_c2.hxt",
        "EMPTY"        => 0,
      },
    ],
    "CFGHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_GEN" => "rba_EcuSecuSrv_Cfg.hex",
        "START_ADR"    => 0x08FD7A00,
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_GEN" => "rba_EcuSecuHsm_Cfg.hex",
        "START_ADR"    => 0x0060C300,
        "EMPTY"        => 0,
      },
    ],
  },

  #
  # JDP Device 4
  #

  #
  # JDP Device 4 Cut2
  #
  "MCU_RB_JDP_UC1_DEV4_C2" => {

    "MEMLAY" => [
      {
        "ID"        => "ECUSECUSRV0",
        "START_ADR" => 0x08FD0000,
        "END_ADR"   => 0x08FD7FFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM0",
        "START_ADR" => 0x0060C100,
        "END_ADR"   => 0x0060FFFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM1",
        "START_ADR" => 0x00610100,
        "END_ADR"   => 0x0062FFFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM0_VECT",
        "START_ADR" => 0x0060C000,
        "END_ADR"   => 0x0060C0FF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM1_VECT",
        "START_ADR" => 0x00610000,
        "END_ADR"   => 0x006100FF,
        "PROG_TYPE" => "Reserved",
      },
    ],
    "SRCHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_HXT" => "rba_EcuSecuSrv_jdp_dev4_c2.hxt",
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_HXT" => "rba_EcuSecuHsm_jdp_dev4_c2.hxt",
        "EMPTY"        => 0,
      }
    ],
    "CFGHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_GEN" => "rba_EcuSecuSrv_Cfg.hex",
        "START_ADR"    => 0x08FD7A00,
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_GEN" => "rba_EcuSecuHsm_Cfg.hex",
        "START_ADR"    => 0x0060C300,
        "EMPTY"        => 0,
      },
    ],
  },

  #
  # ST Device 3 Cut 1
  #
  "MCU_RB_ST_UC1_DEV3PLUS_C1" => {

    "MEMLAY" => [
      {
        "ID"        => "ECUSECUSRV0",
        "START_ADR" => 0x08FD0000,
        "END_ADR"   => 0x08FD7FFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM0",
        "START_ADR" => 0x0060C100,
        "END_ADR"   => 0x0060FFFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM1",
        "START_ADR" => 0x00610100,
        "END_ADR"   => 0x0062FFFF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM0_VECT",
        "START_ADR" => 0x0060C000,
        "END_ADR"   => 0x0060C0FF,
        "PROG_TYPE" => "Reserved",
      },
      {
        "ID"        => "HSM1_VECT",
        "START_ADR" => 0x00610000,
        "END_ADR"   => 0x006100FF,
        "PROG_TYPE" => "Reserved",
      },
    ],
    "SRCHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_HXT" => "rba_EcuSecuSrv_st_dev3plus_c1.hxt",
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_HXT" => "rba_EcuSecuHsm_st_dev3plus_c1.hxt",
        "EMPTY"        => 0,
      },
    ],
    "CFGHEX" => [
      {
        "COMP"         => "ECUSECUSRV",
        "FILENAME_GEN" => "rba_EcuSecuSrv_Cfg.hex",
        "START_ADR"    => 0x08FD7A00,
        "EMPTY"        => 0,
      },
      {
        "COMP"         => "HSM",
        "FILENAME_GEN" => "rba_EcuSecuHsm_Cfg.hex",
        "START_ADR"    => 0x0060C300,
        "EMPTY"        => 0,
      },
    ],
  },

);

#----------------------------------------------------------------------------------------------------------------------
# GetEcuSecuSwitch: Asks the rba_EcuSecu_switch.pm in which environment the actual swb is called:
# - HSM
# - EcuSecuSrv
# or
# - ASW swb (e.g. "Mx18")
#----------------------------------------------------------------------------------------------------------------------
sub GetEcuSecuSwitch
{

  # formal parameters
  my $dirScripts_s = $_[0];

  # local parameters
  my $envSwitch_s;

  require $dirScripts_s . "rba_EcuSecu_Switch.pm";
  $envSwitch_s = rba_EcuSecu_Switch->rba_EcuSecu_GetDevEnv();

  if ( $envSwitch_s == rba_EcuSecu_Switch->ECUSECUASW )
  {
    return ( ECUSECUASW, "ECUSECUASW" );
  }
  elsif ( $envSwitch_s == rba_EcuSecu_Switch->ECUSECUSRV )
  {
    return ( ECUSECUSRV, "ECUSECUSRV" );
  }
  else
  {
    return ( HSM, "HSM" );
  }
} ## end sub GetEcuSecuSwitch

#----------------------------------------------------------------------------------------------------------------------
# GetCpuInformations: Receives "Mcu" data by "Pop" and returns machine family, type and subtype
#
# Parameters:
# $_[0]: Pointer which will contain the "Mcu" config data [IN]
# $_[1]: Pointer to variable which will contain the machine family [IN]
# $_[1]: Pointer to variable which will contain the machine type [IN]
# $_[1]: Pointer to variable which will contain the machine subtype [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetCpuInformations
{
  # formal parameters
  my $ecucMcu_ph         = $_[0];    # config data of "Mcu" received by "Pop"
  my $xMachineFam_ps     = $_[1];    # machine family
  my $xMachineType_ps    = $_[2];    # machine type
  my $xMachineSubType_ps = $_[3];    # machine family

  if ( ( exists( $ecucMcu_ph->{McuRbCpuInformation} ) )
    && ( exists( $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineFam} ) )
    && ( exists( $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content} ) ) )
  {
    $$xMachineFam_ps = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content};
  }
  else
  {
    $$xMachineFam_ps = "no machine family found";
  }

  if ( ( exists( $ecucMcu_ph->{McuRbCpuInformation} ) )
    && ( exists( $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineType} ) )
    && ( exists( $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content} ) ) )
  {
    $$xMachineType_ps = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content};
  }
  else
  {
    $$xMachineType_ps = "no machine type found";
  }

  if ( ( exists( $ecucMcu_ph->{McuRbCpuInformation} ) )
    && ( exists( $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType} ) )
    && ( exists( $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content} ) ) )
  {
    $$xMachineSubType_ps = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content};
  }
  else
  {
    $$xMachineSubType_ps = "no machine subtype found";
  }
} ## end sub GetCpuInformations

#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to check configuration
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{

  # formal parameters
  my $dirScripts_s = $_[2];    # Path to this ECUC processor

  # local parameters
  my $ecucMcu_ph;              # config data of "Mcu" received by "Pop"
  my $nameAction_s;            # contains the caller name; it is normally "rba_EcuSecu_Process::Forward"
  my $xMemlay_pa;              # contains MEMLAY part of xEcuSecuConf_h
  my $xHash_ph;                # for loop variable for "sub" hashes
  my $startAdrOffset_s;        # Start adress of HSM infoblock (it contains offset to the physical address)
  my $startAdrOffsetHex_s;     # Start adress of HSM infoblock; string containing hex adress

  require( $dirScripts_s . 'rba_EcuSecu_CryObj_EcucProc.pm' );

  #    my $envSwitch_s;

  $nameAction_s = ( caller(0) )[3];
  conf_process::Log("Starting action \"$nameAction_s\".");

  $ecucMcu_ph = conf_process::Pop("Mcu");
  GetCpuInformations( $ecucMcu_ph, \$xMachineFam_s, \$xMachineType_s, \$xMachineSubType_s );

  conf_process::Log("xMachineFam_s:     $xMachineFam_s\n");
  conf_process::Log("xMachineType_s:    $xMachineType_s\n");
  conf_process::Log("xMachineSubType_s: $xMachineSubType_s\n");

  ( $xBuildType_s, $xBuildTypeStr_s ) = GetEcuSecuSwitch($dirScripts_s);

  if ( $xBuildType_s == ECUSECUASW )
  {
    #
    # actions to be done in EcuSecuAsw swb (also called "Mx18")
    #
    conf_process::Log("Forward: ECUSECUASW");
    conf_process::Log("Push: rba_EcuSecu -> rba_MemLay");

    if ( ( exists( $xEcuSecuConf_h{$xMachineType_s} ) )
      && ( exists( $xEcuSecuConf_h{$xMachineType_s}{MEMLAY} ) ) )
    {
      $xMemlay_pa = $xEcuSecuConf_h{$xMachineType_s}{MEMLAY};

      #
      # Push action: rba_EcuSecu -> rba_MemLay
      #
      for $xHash_ph ( @{$xMemlay_pa} )
      {
        conf_process::Log( "Push: " . $xHash_ph->{"ID"} . " --> rba_MemLay_Sec" );
        conf_process::Push(
          'rba_EcuSecu',
          ["rba_MemLay"],
          {
            rba_MemLay__KEY  => { content => "rba_MemLay" },
            rba_MemLayConfig => {
              rba_MemLayConfig__KEY => { content => "rba_MemLayConfig" },
              rba_MemLay_Sec        => {
                rba_MemLay_Sec__KEY => { content => $xHash_ph->{"ID"}, },
                rba_MemLay_Begin    => { content => $xHash_ph->{"START_ADR"} },
                rba_MemLay_End      => { content => $xHash_ph->{"END_ADR"} },
                rba_MemLay_ProgType => { content => $xHash_ph->{"PROG_TYPE"} },
                rba_MemLay_MemType  => { content => "Flash" },
              },
            },
          },
          '/RB/RBA/rba_MemLay/EcucModuleDefs'
        );
        if ( $xHash_ph->{"ID"} =~ /^HSM\d+$/ )
        {
          $startAdrOffset_s = ( $xHash_ph->{"START_ADR"} + HSM_START_OFFSET );
          $startAdrOffsetHex_s = sprintf( "0x%X", $startAdrOffset_s );
          conf_process::Log( "Push: " . $startAdrOffsetHex_s . " --> rba_MemLay_ExtraInfoBlockTrimming" );
          conf_process::Push(
            'rba_EcuSecu',
            ["rba_MemLay"],
            {
              rba_MemLay__KEY  => { content => "rba_MemLay" },
              rba_MemLayConfig => {
                rba_MemLayConfig__KEY             => { content => "rba_MemLayConfig" },
                rba_MemLay_ExtraInfoBlockTrimming => { content => $xHash_ph->{"START_ADR"} },
              },
            },
            '/RB/RBA/rba_MemLay/EcucModuleDefs'
          );

        } ## end if ( $xHash_ph->{"ID"}...)
      } ## end for $xHash_ph ( @{$xMemlay_pa...})
    } ## end if ( ( exists( $xEcuSecuConf_h...)))

    # Handle cryptographic objects
    rba_EcuSecu_CryObj_EcucProc::Forward( $dirScripts_s, 'ECUSECUASW' );

  } ## end if ( $xBuildType_s == ...)
  elsif ( $xBuildType_s == ECUSECUSRV )
  {

    #
    # actions to be done in EcuSecuSrv swb
    #
    conf_process::Log("Forward: ECUSECUSRV");

    # Handle cryptographic objects
    rba_EcuSecu_CryObj_EcucProc::Forward( $dirScripts_s, 'ECUSECUSRV' );
  }
  else    # ($xBuildType_s == HSM)
  {

    #
    # actions to be done in HSM swb
    #
    conf_process::Log("Forward: HSM");

    # Handle cryptographic objects
    rba_EcuSecu_CryObj_EcucProc::Forward( $dirScripts_s, 'HSM' );

  }

  # Create final log entry
  conf_process::Log("Ending action \"$nameAction_s\".");
} ## end sub Forward

#---------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#---------------------------------------------------------------------------------------------------

sub Generate
{

  # formal parameters
  my $dirSources_s = $_[1][0];    # target directory of generated source files
  my $dirHeaders_s = $_[1][1];    # target directory of generated header files
  my $dirReport_s  = $_[1][1];    # target directory of generated report files
  my $dirScripts_s = $_[2];       # source directory of this script

  # local parameters
  my $ecucEcuSecu_ph;             # config data of "rba_EcuSecu" received by "Pop"
  my $ecucMcu_ph;                 # config data of "Mcu" received by "Pop"

  my $xCfg_ph;                    # for loop variable for "sub" hashes of CFGHEX of %xEcuSecuConf_h
  my $xSrc_ph;
  my $key_s;
  my $fileSrcHexTpl_s;
  my $fileSrcHexGen_s;
  my $fileCfgHexGen_s;
  my $xShortName_s;
  my $xLongName_s;
  my $xComp_s;
  my $xLogTempl_s;
  my $xLog_s;
  my $crcRaw_s;
  my $idx_s;

  my $xHsmFrequency_s;

  # will be configurable in future
  my $startAdressCfgHex_s;

  ###################################################
  # Create Paths to all generated files and inputfiles
  ###################################################

  # input templates
  my $fileHeaderTplName_s = $dirScripts_s . 'rba_EcuSecu_Cfg.ht';
  my $fileReportTplName_s = $dirScripts_s . 'rba_EcuSecu_Report.rt';

  # generated files
  my $fileReportGenName_s        = $dirReport_s . 'rba_EcuSecu_Report.txt';
  my $fileCfgHexGen_EcuSecuSrv_s = $dirSources_s . 'rba_EcuSecuSrv_Cfg.hex';
  my $fileCfgHexGen_EcuSecuHsm_s = $dirSources_s . 'rba_EcuSecuHsm_Cfg.hex';
  my $fileSrcHexGen_EcuSecuSrv_s = $dirSources_s . 'rba_EcuSecuSrv.hex';
  my $fileSrcHexGen_EcuSecuHsm_s = $dirSources_s . 'rba_EcuSecuHsm.hex';
  my $fileDumpGenName1_s         = $dirReport_s . 'rba_EcuSecu_Dump_confHash.txt';
  my $fileDumpGenName2_s         = $dirReport_s . 'rba_EcuSecu_Dump_cfgData.txt';
  my $fileDumpGenName3_s         = $dirReport_s . 'rba_EcuSecu_Dump_cfgHexStruc.txt';
  my $fileDumpGenName4_s         = $dirReport_s . 'rba_EcuSecu_Dump_all.txt';
  my $fileHeaderGenName_s        = $dirSources_s . 'rba_EcuSecu_Cfg.h';
  my $fileCSrcGenName_s          = $dirSources_s . 'rba_EcuSecu_Cfg_c.txt';

  # Create initial log entry
  my $nameAction_s = ( caller(0) )[3];

  %cfgHexStruc_h = ();
  %ecucCryObjs_h = ();

  require( $dirScripts_s . 'rba_EcuSecu_CryObj_EcucProc.pm' );

  # For test purposes write the generated hash as text to a file
  conf_process::CreateDumpFile($fileDumpGenName1_s);

  $ecucMcu_ph     = conf_process::Pop("Mcu");
  $ecucEcuSecu_ph = conf_process::Pop("rba_EcuSecu");
  GetCpuInformations( $ecucMcu_ph, \$xMachineFam_s, \$xMachineType_s, \$xMachineSubType_s );

  $cfgData_h{CPU_INFORMATION}{MACHINE_FAM}  = $xMachineFam_s;
  $cfgData_h{CPU_INFORMATION}{MACHINE_TYPE} = $xMachineType_s;
  if ( $xMachineFam_s eq "MCU_RB_JDP_UC1" )
  {
    $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} = "BIG_ENDIAN";
  }
  else
  {
    $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} = "LITTLE_ENDIAN";
  }

  $xHsmExists_s = GetHsmExistence($xMachineType_s);
  conf_process::Log("xHsmExists_s: $xHsmExists_s\n");

  ( $xBuildType_s, $xBuildTypeStr_s ) = GetEcuSecuSwitch($dirScripts_s);
  if ( $xBuildType_s == ECUSECUASW )
  {
    #
    # actions to be done in EcuSecuAsw swb
    #
    conf_process::Log("Generate: ECUSECUASW");

    if ($xHsmExists_s)
    {
      $xHsmFrequency_s = GetHsmFrequency( $ecucMcu_ph, $xMachineFam_s, \$xShortName_s, \$xLongName_s );
      $cfgData_h{HSM_FREQUENCY}{LONGNAME}  = $xLongName_s;
      $cfgData_h{HSM_FREQUENCY}{SHORTNAME} = $xShortName_s;
      $cfgData_h{HSM_FREQUENCY}{VALUE}     = $xHsmFrequency_s;
      $cfgData_h{HSM_FREQUENCY}{LOCATION}  = "ECUSECUSRV";
    }
    else
    {
      #   	$cfgData_h{HSM_FREQUENCY} = undef;
    }

    # generate the EcusEcuSrv Code part
    $fileSrcHexTpl_s = $dirScripts_s . $xEcuSecuConf_h{$xMachineType_s}{SRCHEX}[0]{FILENAME_HXT};
    conf_process::GenerateFile( $fileSrcHexGen_EcuSecuSrv_s, GenerateSrcHex( $fileSrcHexTpl_s, 0 ) );

    # generate the HSM Code part
    $xSrc_ph         = $xEcuSecuConf_h{$xMachineType_s}{SRCHEX}[1];
    $fileSrcHexTpl_s = $dirScripts_s . $$xSrc_ph{FILENAME_HXT};
    conf_process::GenerateFile( $fileSrcHexGen_EcuSecuHsm_s, GenerateSrcHex( $fileSrcHexTpl_s, $$xSrc_ph{EMPTY} ) );

    # Handle cryptographic objects
    rba_EcuSecu_CryObj_EcucProc::Generate( $dirSources_s, $dirHeaders_s, $dirReport_s, $dirScripts_s, 'ECUSECUASW',
      \%ecucCryObjs_h );

    # default location is HSM
    # lster it should be configurable
    $cfgData_h{CRYPTOBJS} = [
      {
        "LOCATION" => "ECUSECUSRV",
        "ELEMS"    => [],
      },
      {
        "LOCATION" => "HSM",
        "ELEMS"    => [ @{ $ecucCryObjs_h{ByOrder} } ],
      },
    ];

    $cfgData_h{MISC} = [
      {
        "LOCATION"    => "ECUSECUSRV",
        "FLAGS"       => $ecucCryObjs_h{ECUSECUSRVFLAGS},
        "RTTD"        => undef,
        "CRC32DIGEST" => 0x00000000,
      },
      {
        "LOCATION"    => "HSM",
        "FLAGS"       => $ecucCryObjs_h{HSMFLAGS},
        "RAMOSWAIT"   => $ecucCryObjs_h{RAMOSWAIT},
        "RTTD"        => $ecucCryObjs_h{RTTD},
        "USAGES"      => $ecucCryObjs_h{USAGES},
        "CRC32DIGEST" => 0x00000000,
      },
    ];

    $cfgData_h{USAGES} = [
      {
        "LOCATION"    => "ECUSECUSRV",
        "ELEMS"    => [],
      },
      {
        "LOCATION"    => "HSM",
        "ELEMS"    => [ @{ $ecucCryObjs_h{UsageByShortName} } ],
      },
    ];


  } ## end if ( $xBuildType_s == ...)
  elsif ( $xBuildType_s == ECUSECUSRV )
  {

    #
    # actions to be done in EcuSecuSrv swb
    #
    conf_process::Log("Generate: ECUSECUSRV");

    # Handle cryptographic objects
    rba_EcuSecu_CryObj_EcucProc::Generate( $dirSources_s, $dirHeaders_s, $dirReport_s, $dirScripts_s, 'ECUSECUSRV',
      \%ecucCryObjs_h );
  }
  else    # ($xBuildType_s == rba_EcuSecu_Switch->HSM)
  {

    #
    # actions to be done in HSM swb
    #
    conf_process::Log("Generate: HSM");

    GenerateLinkerInc( $xMachineFam_s, $xMachineType_s, $xMachineSubType_s, $dirSources_s );

    # Handle cryptographic objects
    rba_EcuSecu_CryObj_EcucProc::Generate( $dirSources_s, $dirHeaders_s, $dirReport_s, $dirScripts_s, 'HSM',
      \%ecucCryObjs_h );
  }

  conf_process::Log("Starting action \"$nameAction_s\".");

  #---------------------------------------------------
  # Generate the HSM and EcusEcuSrv Conf part
  #---------------------------------------------------
  #
  # Iterate the CFGHEX part of the %xEcuSecuConf_h, e.g.
  #
  #    "CFGHEX" => [
  #    {
  #      "COMP"          => "ECUSECUSRV",
  #      "FILENAME_GEN"  => "rba_EcuSecuSrv_Cfg.hex",
  #      "START_ADR"     => 0x08FCF000,
  #      "EMPTY"         => 0,
  #    },
  #    {
  #      "COMP"          => "HSM",
  #      "FILENAME_GEN"  => "rba_EcuSecuHsm_Cfg.hex",
  #      "START_ADR"     => 0x0062F000,
  #      "EMPTY"         => 0,
  #    },
  #  ],
  #
  for $xCfg_ph ( @{ $xEcuSecuConf_h{$xMachineType_s}{CFGHEX} } )
  {
    $fileCfgHexGen_s     = $dirSources_s . $xCfg_ph->{FILENAME_GEN};
    $startAdressCfgHex_s = $xCfg_ph->{START_ADR};
    $xComp_s             = $xCfg_ph->{COMP};
    $crcRaw_s            = 0x00000000;

    $xLogTempl_s = "Create cfg hexfile for %s at start adress %x";
    $xLog_s = sprintf( $xLogTempl_s, $xComp_s, $startAdressCfgHex_s );
    conf_process::Log($xLog_s);

    CreateCfgHexStruc(
      $startAdressCfgHex_s,    # start adress of the generated cfg hexfile
      $xComp_s,                # HSM or ECUSECUSRV
      $xCfg_ph->{EMPTY},       # create empty hexfile or not
      $dirReport_s
    );

    conf_process::GenerateFile(
      $fileCfgHexGen_s,
      GenerateCfgHex(
        $startAdressCfgHex_s,    # start adress of
                                 # the generated cfg hexfile
        $xComp_s,                # HSM or ECUSECUSRV
        $xCfg_ph->{EMPTY},       # create empty hexfile or not
        \$crcRaw_s,
      )
    );

    # adapt hash %cfgData_h with CRC32 digest information
    if ( $xComp_s eq "ECUSECUSRV" )
    {
      $idx_s = 0;
    }
    else
    {
      $idx_s = 1;
    }
    $cfgData_h{"MISC"}[$idx_s]{"CRC32DIGEST"} = $crcRaw_s;

  } ## end for $xCfg_ph ( @{ $xEcuSecuConf_h...})
  conf_process::GenerateFile( $fileReportGenName_s, GenerateReport($fileReportTplName_s) );
  conf_process::GenerateFile( $fileHeaderGenName_s, GenerateHeader($fileHeaderTplName_s) );

  # crc32 afterrun
  if ( $xBuildType_s == ECUSECUASW )
  {
    # Handle cryptographic objects
    rba_EcuSecu_CryObj_EcucProc::GenerateCrc32( $dirSources_s, $dirScripts_s, 'ECUSECUASW', \%ecucCryObjs_h,
      $crcRaw_s );
  }

  conf_process::CreateDumpFileLocalHash( $fileDumpGenName2_s, \%cfgData_h );
  conf_process::CreateDumpFileLocalHash( $fileDumpGenName3_s, \%cfgHexStruc_h );
  conf_process::CreateDumpFile( $fileDumpGenName4_s, "rba_MemLay" );
} ## end sub Generate

#  $xHsmFrequency = GetHsmFrequency($ecucMcu_ph, $xMachineType_s);

#----------------------------------------------------------------------------------------------------------------------
# GetHsmExistence: Returns "1" when the configured controller is device 3 or 4, else "0".
#----------------------------------------------------------------------------------------------------------------------
sub GetHsmExistence
{
  my $xMachineType_s = $_[0];    # contains the machine type (e.g. MCU_RB_IFX_UC1_DEV2)

  if ( $xMachineType_s =~ /DEV[34]/ )
  {
    return 1;
  }
  return 0;
}

#----------------------------------------------------------------------------------------------------------------------
# GetHsmFrequency: Returns "1" when the configured controller is device 3 or 4, else "0".
#----------------------------------------------------------------------------------------------------------------------
sub GetHsmFrequency
{
  my $ecucMcu_ph                 = $_[0];    # contains MCU config data
  my $xMachineFam_s              = $_[1];    # contains the machine family
  my $xClockSearchStringShort_ps = $_[2];    # contains the short name of the frequency to be found
  my $xClockSearchStringLong_ps  = $_[3];    # contains the long description of the frequency to be found

  my $frq2Get_s;
  my $ecucPbCfg_ph;
  my $ecucMcuClkCfg_ph;
  my $ecucMcuClkRefPnt_ph;

  if ( $xMachineFam_s eq "MCU_RB_JDP_UC1" )
  {
    $$xClockSearchStringShort_ps = "F_PLL1";
    $$xClockSearchStringLong_ps  = "Phased Locked Loop Frequency";

  }
  elsif ( $xMachineFam_s eq "MCU_RB_IFX_UC1" )
  {
    $$xClockSearchStringShort_ps = "F_SPB";
    $$xClockSearchStringLong_ps  = "System Periferal Bus Frequency";
  }

  foreach my $ecucPbCfg_ph ( @{ $ecucMcu_ph->{McuModuleConfiguration} } )
  {
    foreach my $ecucMcuClkCfg_ph ( @{ $ecucPbCfg_ph->{McuClockSettingConfig} } )
    {
      foreach my $ecucMcuClkRefPnt_ph ( @{ $ecucMcuClkCfg_ph->{McuClockReferencePoint} } )
      {
        if ( $ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content} eq $$xClockSearchStringShort_ps )
        {
          if ( defined($frq2Get_s) )    #clock was found before, probably in different PbVar
          {
            if ( $frq2Get_s != $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content} )
            {
              conf_process::Exit( "ERROR in configuration script of"
                  . WhoAmI() . ":\n" . "\n"
                  . "  Found differing configurations of $xClockSearchStringShort_ps in MCU clock settings configuration.\n"
                  . "  ADC currently only supports one setting accross all PB variants." );
            }
          }
          else
          {
            $frq2Get_s = $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content};
          }
        } ## end if ( $ecucMcuClkRefPnt_ph...)
      } ## end foreach my $ecucMcuClkRefPnt_ph...
    } ## end foreach my $ecucMcuClkCfg_ph...
  } ## end foreach my $ecucPbCfg_ph ( ...)

  if ( !defined($frq2Get_s) )
  {
    conf_process::Exit( "ERROR in configuration script of"
        . WhoAmI() . ":\n" . "\n"
        . "  Could not find configuration of $xClockSearchStringShort_ps in MCU clock settings configuration." );
  }

  # in case of JDP devices we need the division value
  if ( $xMachineFam_s eq "MCU_RB_JDP_UC1" )
  {
    $frq2Get_s                   = ( $frq2Get_s / 100000000 ) - 1;    # hsmfreq is always 100 Mhz
    $$xClockSearchStringShort_ps = "(F_PLL1/100000000)-1";
    $$xClockSearchStringLong_ps  = "HSM Divider 0 Division Value";
  }
  return ($frq2Get_s);
} ## end sub GetHsmFrequency

#----------------------------------------------------------------------------------------------------------------------
# CreateCfgHexStruc: Creates a configuration structure in hex format for a given component ($xComp_s: HSM or ECUSECUSRV)
# and at a given start adress $startAdressCfgHex_s. For devices without HSM the configuration structure of HSM is empty
# given by parameter $bEmpty_s.
#----------------------------------------------------------------------------------------------------------------------
sub CreateCfgHexStruc
{
  my $startAdressCfgHex_s = $_[0];    # start adress of the generated cfg hexfile
  my $xComp_s             = $_[1];    # HSM or ECUSECUSRV
  my $bEmpty_s            = $_[2];    # create empty hexfile or not
  my $dirReport_s         = $_[3];

  if ( ( $xBuildType_s != ECUSECUASW ) || ($bEmpty_s) )
  {
    $cfgHexStruc_h{$xComp_s} = [];
    return;
  }
  my $startAdr = 0x00;

  my @certificateOrig_a;
  my @certificate_a;
  my $certificate_ph;
  my @cfgHexStruc_a;
  my @xCryptObjs_a;
  my $xCryptObjs_ph;
  my $xMisc_ph;
  my $numHash_ph;
  my $numCrc32_ph;
  my $numSubSubHash1_ph;
  my $numSubSubHash2_ph;
  my $numSubSubHash3_ph;
  my $numSubSubHash4_ph;
  my $nums_s;
  my $numCryptObjs_s;
  my $numIdObjs_s;
  my $numUsrMap_s;
  my $numElem2_s;

  #  my $numElem3_s;
  my $stFlags_s;
  my $RttdParam_ph;
  my $HSMRAMOSWait_s;
  my $usageMap_ph;
  my $idxCert_s;
  my $idxCryptObj_s;
  my $idxCryptObjSpec_s;
  my $idxComp_s;
  my $idx_s;
  my $idxElem0Comp2_s;
  my $idxCryptObj_pa;
  my $prefix_s;
  my $contentTpl_s;
  my $comp0_ph;
  my $comp2_ph;
  my $elem_s;
  my $elemX_s;
  my $comp_s;

  #  my $elem0_pa;
  my $elemCerts_ph;
  my $elemCryptObjs_ph;
  my $RTTDCryptObjs_ph;
  my $elemUsagePointers_ph;
  my $elemRefCrc32Digest_ph;
  my $usageCryptObjs_ph;
  my $usageArrCryptObjs_ph;
  my $elemStflags_ph;
  my $elemFlags_ph;
  my $elemCrc32_ph;
  my $elemCrcData_ph;
  my $elemPropAeskeyTeststr_ph;
  my $elemPropCertifCert_ph;
  my $elemPropObjtidCoded_ph;
  my $elemPropCertifSubj_ph;
  my $elemPropM17pub_ph;
  my $elemPropM17sym_ph;
  my $elemPropSecdat_ph;
  my $elemPropRsakey_ph;
  my $elemPropCertif_ph;
  my $elemPropAeskey_ph;
  my $elemPropObjtid_ph;
  my $elemPropM17pubMod_ph;
  my $elemPropM17symMod_ph;
  my $elemPropRsakeyKey_ph;
  my $elemPropRsakeyExp_ph;
  my $elemPropSecdatTeststr_ph;
  my $elemPropSecdatInitstr_ph;
  my $xKeyStr_s;
  my $xKeyExp_s;
  my $elem0Comp0_ph;
  my $elem0Comp2_ph;
  my $content_s;
  my $contentHex_s;
  my $contentCleaned_s;
  my $contentType_s;
  my $bit_s;
  my $xPreDefObj_s;
  my $xObjTypeInt_s;
  my $xType_s;
  my $xUserDefId_s;
  my $xCertClass_s;
  my $xObjectPropNr_s;
  my $xExponent_s;
  my $xModulus_s;
  my $xAESAlgo_s;
  my $xAESCheckMode_s;
  my $xAESUserDefId_s;
  my $xMasterKey_s;
  my $xEncrKey_s;
  my $xAESTestString_s;
  my $xSecdatTestString_s;
  my $xSecdatInitString_s;
  my $nrSubjectSize__s;
  my $nrCertSize_s;
  my $xSubject_s;
  my $xCertificate_s;
  my $xCertifSubj_s;
  my $xOIDCoded_s;
  my $bitSize_s;

  my $cfgHexSubStruc_ph;
  my $stFlag_ph;
  my $key_s;
  my @cfgHexSubStruc_a;
  my $cfgHexSubStruc_pa;
  my $cfgHexSubSubStruc_ph;
  my $elem1_s;
  my $elem2_s;
  my $elem3_s;
  my $fileDumpGenName1_s;
  my $fileDumpGenName2_s;
  my $fileDumpGenName3_s;

  ########################################################################
  # compute number of elem0, ... , elem3
  ########################################################################

  # @certificateOrig_a = @{ $ecucEcuSecu_ph->{rba_EcuSecu_Certificate} };

  # @certificate_a = ();

  $stFlags_s      = 0;
  $RttdParam_ph   = undef;
  $HSMRAMOSWait_s = undef;
  $usageMap_ph    = undef;
  $numCryptObjs_s = 0;
  $numIdObjs_s    = 0;
  $numUsrMap_s    = 0;
  $numElem2_s     = 0;

  for $xCryptObjs_ph ( @{ $cfgData_h{CRYPTOBJS} } )
  {
    if ( $$xCryptObjs_ph{LOCATION} eq $xComp_s )
    {
      @xCryptObjs_a = @{ $$xCryptObjs_ph{ELEMS} };
    }
  }
  $numCryptObjs_s = $#xCryptObjs_a + 1;

  for $xMisc_ph ( @{ $cfgData_h{MISC} } )
  {
    if ( $$xMisc_ph{LOCATION} eq $xComp_s )
    {
      $stFlags_s |= $$xMisc_ph{FLAGS};
      $HSMRAMOSWait_s = $$xMisc_ph{RAMOSWAIT};
      $RttdParam_ph   = $$xMisc_ph{RTTD};
      $usageMap_ph    = $$xMisc_ph{USAGES};
    }
  }

  if ( defined($usageMap_ph) )
  {
    $numUsrMap_s = $usageMap_ph->{NUMUSAGEMAP};
  }
  ########################################################################
  # create config structure header: create the flags
  ########################################################################

  if ( ( exists $cfgData_h{HSM_FREQUENCY} ) && ( $cfgData_h{HSM_FREQUENCY}{LOCATION} eq $xComp_s ) )
  {
    $stFlags_s |= 0x01;
  }

  ########################################################################
  # create config structure header: number of following elements
  ########################################################################

  $nums_s = sprintf( "%02X%02X%02X%02X", $stFlags_s, $numCryptObjs_s, $numUsrMap_s, $numElem2_s );

  $numHash_ph = {
    "NAME"        => "NUM",
    "STARTADR"    => $startAdr,
    "CONTENT_HEX" => $nums_s,
    "CONTENT_DEC" => hex($nums_s),
  };
  push( @cfgHexStruc_a, { "NUM" => $numHash_ph } );
  $startAdr += 4;

  $elemStflags_ph = { "STFLAGS" => [] };

  for $bit_s ( 0 .. 7 )
  {
    if ( ( $bit_s == 0 ) && ( $cfgData_h{HSM_FREQUENCY}{LOCATION} eq "ECUSECUSRV" ) )
    {
      if ( $stFlags_s & ( 2**$bit_s ) )
      {
        my $numSubSubHash_ph = {
          "NAME"        => "BIT" . "$bit_s",
          "STARTADR"    => $startAdr,
          "CONTENT_DEC" => $cfgData_h{HSM_FREQUENCY}{VALUE},
          "CONTENT_HEX" => ConvDec2Hex32( $cfgData_h{HSM_FREQUENCY}{VALUE}, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} ),
        };
        push( @{ $elemStflags_ph->{STFLAGS} }, $numSubSubHash_ph );
        $startAdr += 4;
      }
    }
  } ## end for $bit_s ( 0 .. 7 )
  push( @cfgHexStruc_a, $elemStflags_ph );

  # HSM RAM OS wait time
  if ( defined $HSMRAMOSWait_s )
  {
    my $numSubSubHash1_ph = {
      "NAME"         => "xRAMOSWait_u16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint16",
      "CONTENT"      => $HSMRAMOSWait_s,
      "CONTENT_HEX"  => ConvDec2Hex16( $HSMRAMOSWait_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
    };
    push( @cfgHexStruc_a, { "RAMOSWAIT" => $numSubSubHash1_ph } );
    $startAdr += 2;
  }

  #RTTD related configuration
  $RTTDCryptObjs_ph = { "RTTD" => [] };
  if ( defined $RttdParam_ph )
  {

    # data of xBlockSize_u16
    my $numSubSubHash1_ph = {
      "NAME"         => "xBlockSize_u16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint16",
      "CONTENT"      => $RttdParam_ph->{rba_EcuSecu_rttd_Blocksize},
      "CONTENT_HEX" =>
        ConvDec2Hex16( $RttdParam_ph->{rba_EcuSecu_rttd_Blocksize}, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
    };
    push( @{ $RTTDCryptObjs_ph->{RTTD}[0] }, $numSubSubHash1_ph );
    $startAdr += 2;

    # data of xDebounce_u8
    my $numSubSubHash2_ph = {
      "NAME"         => "xDebounce_u8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8",
      "CONTENT"      => $RttdParam_ph->{rba_EcuSecu_rttd_Debounce},
      "CONTENT_HEX" =>
        ConvDec2Hex8( $RttdParam_ph->{rba_EcuSecu_rttd_Debounce}, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
    };
    push( @{ $RTTDCryptObjs_ph->{RTTD}[1] }, $numSubSubHash2_ph );
    $startAdr += 1;

    # data of xDelay_u8
    my $numSubSubHash3_ph = {
      "NAME"         => "xDelay_u8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8",
      "CONTENT"      => $RttdParam_ph->{rba_EcuSecu_rttd_Delay},
      "CONTENT_HEX"  => ConvDec2Hex8( $RttdParam_ph->{rba_EcuSecu_rttd_Delay}, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
    };
    push( @{ $RTTDCryptObjs_ph->{RTTD}[2] }, $numSubSubHash3_ph );
    $startAdr += 1;
  } ## end if ( defined $RttdParam_ph...)
  push( @cfgHexStruc_a, $RTTDCryptObjs_ph );

  #------------------------------------------------------------------------------------------------------------------

  # pointers from the main structure to usage mapping structure arrays
  $elemUsagePointers_ph = { "USAGEPTRS" => [] };

  # Consider only if usages are configured by the project
  if ( defined($usageMap_ph) )
  {

    my $numSubSubHash1_ph = {
      "NAME"         => "rba_CryObj_xUsageMap_pcast",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "ref",
      "CONTENT"      => "ref_PROP_USAGEMAPSTRUC[0]",
      "CONTENT_HEX"  => "FFFFFFFF",
    };
    push( @{ $elemUsagePointers_ph->{USAGEPTRS}[0] }, $numSubSubHash1_ph );
    $startAdr += 4;

    my $numSubSubHash2_ph = {
      "NAME"         => "rba_CryObj_xUsageMapCryObj_pcast",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "ref",
      "CONTENT"      => "ref_PROP_USAGEMAPCRYOBJ[0]",
      "CONTENT_HEX"  => "FFFFFFFF",
    };
    push( @{ $elemUsagePointers_ph->{USAGEPTRS}[1] }, $numSubSubHash2_ph );
    $startAdr += 4;
  } ## end if ( defined($usageMap_ph...))
  else
  {

    # Create entries only for HSM configuration (not required for EcuSecuSrv Configuration)
    if ( $xComp_s eq "HSM" )
    {
      my $numSubSubHash1_ph = {
        "NAME"         => "rba_CryObj_xUsageMap_pcast",
        "STARTADR"     => $startAdr,
        "CONTENT_TYPE" => "uint32",
        "CONTENT"      => "00000000",
        "CONTENT_HEX"  => "00000000",
      };
      push( @{ $elemUsagePointers_ph->{USAGEPTRS}[0] }, $numSubSubHash1_ph );
      $startAdr += 4;

      my $numSubSubHash2_ph = {
        "NAME"         => "rba_CryObj_xUsageMapCryObj_pcast",
        "STARTADR"     => $startAdr,
        "CONTENT_TYPE" => "uint32",
        "CONTENT"      => "00000000",
        "CONTENT_HEX"  => "00000000",
      };
      push( @{ $elemUsagePointers_ph->{USAGEPTRS}[1] }, $numSubSubHash2_ph );
      $startAdr += 4;
    } ## end if ( $xComp_s eq "HSM"...)

  } ## end else [ if ( defined($usageMap_ph...))]
  push( @cfgHexStruc_a, $elemUsagePointers_ph );

  ########################################################################
  # create pointer to CRC32_DIGEST data
  ########################################################################

  # pointer from the main structure to crc32 digest data
  $elemCrcData_ph = { "REF_CRC32_DIGEST" => [] };

  $elemRefCrc32Digest_ph = {
    "NAME"         => "REF_CRC32_DIGEST",
    "STARTADR"     => $startAdr,
    "CONTENT"      => "ref_CRC32_DIGEST[0]",
    "CONTENT_TYPE" => "ref",
    "CONTENT_HEX"  => "00000000",
  };
  $startAdr += 4;
  push( @{ $elemCrcData_ph->{REF_CRC32_DIGEST}[0] }, $elemRefCrc32Digest_ph );

  push( @cfgHexStruc_a, $elemCrcData_ph );

  ########################################################################
  # create array of CRYPTOBJS records;
  # each record contains components xPreDefObj_u16, xObjType_u8, xProp_pv
  ########################################################################

  $elemCryptObjs_ph = { "CRYPTOBJS" => [] };

  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xPreDefObj_s    = $xCryptObjs_a[$idxCryptObj_s]{CRYPTOBJS}{rba_EcuSecu_PreDefObjID};
    $xObjTypeInt_s   = $xCryptObjs_a[$idxCryptObj_s]{CRYPTOBJS}{rba_EcuSecu_ObjectTypeId};
    $xType_s         = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};
    $xObjectPropNr_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};

    # data of xPreDefObj_u16
    my $numSubSubHash1_ph = {
      "NAME"         => "xPreDefObj_u16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint16",
      "CONTENT"      => $xPreDefObj_s,
      "CONTENT_HEX"  => ConvDec2Hex16( $xPreDefObj_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
    };
    push( @{ $elemCryptObjs_ph->{CRYPTOBJS}[$idxCryptObj_s] }, $numSubSubHash1_ph );
    $startAdr += 2;

    # data of xObjType_u8
    my $numSubSubHash2_ph = {
      "NAME"         => "xObjType_u8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8",
      "CONTENT"      => $xObjTypeInt_s,
      "CONTENT_HEX"  => ConvDec2Hex8( $xObjTypeInt_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
    };
    push( @{ $elemCryptObjs_ph->{CRYPTOBJS}[$idxCryptObj_s] }, $numSubSubHash2_ph );
    $startAdr += 1;

    # data of xProp_pv
    $contentTpl_s = "ref_PROP_%s[%d]";

    my $numSubSubHash3_ph = {
      "NAME"         => "xProp_pv",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "ref",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $xObjectPropNr_s ),
      "CONTENT_HEX"  => "FFFFFFFF",
    };
    push( @{ $elemCryptObjs_ph->{CRYPTOBJS}[$idxCryptObj_s] }, $numSubSubHash3_ph );
    $startAdr += 4;
  } ## end for $idxCryptObj_s ( 0 ...)
  push( @cfgHexStruc_a, $elemCryptObjs_ph );

  #####################################
  # usages mapping structure array
  #####################################

  #Usage related configuration
  $usageCryptObjs_ph = { "PROP_USAGEMAPSTRUC" => [] };

  #Usage Array
  $usageArrCryptObjs_ph = { "PROP_USAGEMAPCRYOBJ" => [] };

  my $loopIdx_s = 0;

  # Consider only if usages are configured by the project
  if ( defined($usageMap_ph) )
  {

    # loop the usages structure elements
    foreach my $usages_ph ( @{ $usageMap_ph->{'usagemapst'} } )
    {

      # data of xUsage_u8
      my $numSubSubHash1_ph = {
        "NAME"         => "xUsage_u8",
        "STARTADR"     => $startAdr,
        "CONTENT_TYPE" => "uint8",
        "CONTENT"      => $usages_ph->{'usage'},
        "CONTENT_HEX"  => ConvDec2Hex8( $usages_ph->{'usage'}, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
      };
      push( @{ $usageCryptObjs_ph->{PROP_USAGEMAPSTRUC}[$loopIdx_s] }, $numSubSubHash1_ph );
      $startAdr += 1;

      # data of xNumMapEntries_u8
      my $numSubSubHash2_ph = {
        "NAME"         => "xNumMapEntries_u8",
        "STARTADR"     => $startAdr,
        "CONTENT_TYPE" => "uint8",
        "CONTENT"      => $usages_ph->{'nument'},
        "CONTENT_HEX"  => ConvDec2Hex8( $usages_ph->{'nument'}, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
      };
      push( @{ $usageCryptObjs_ph->{PROP_USAGEMAPSTRUC}[$loopIdx_s] }, $numSubSubHash2_ph );
      $startAdr += 1;

      # data of xArrayIdx_u8
      my $numSubSubHash3_ph = {
        "NAME"         => "xArrayIdx_u8",
        "STARTADR"     => $startAdr,
        "CONTENT_TYPE" => "uint8",
        "CONTENT"      => $usages_ph->{'arridx'},
        "CONTENT_HEX"  => ConvDec2Hex8( $usages_ph->{'arridx'}, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
      };
      push( @{ $usageCryptObjs_ph->{PROP_USAGEMAPSTRUC}[$loopIdx_s] }, $numSubSubHash3_ph );
      $startAdr += 1;

      $loopIdx_s++;
    } ## end foreach my $usages_ph ( @{ ...})
    push( @cfgHexStruc_a, $usageCryptObjs_ph );

    #############################################
    # usages mapping cryptographic objects array
    #############################################

    $loopIdx_s = 0;

    # loop the usages array elements
    for my $usagesArr_ph ( @{ $usageMap_ph->{'usagemaparr'} } )
    {

      # data of xUserDefId_s16
      my $numSubSubHash1_ph = {
        "NAME"         => "xUserDefId_s16",
        "STARTADR"     => $startAdr,
        "CONTENT_TYPE" => "sint16",
        "CONTENT"      => $usagesArr_ph->{'userId'},
        "CONTENT_HEX"  => ConvDec2Hex16( $usagesArr_ph->{'userId'}, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER}, "SIGNED" )

      };
      push( @{ $usageArrCryptObjs_ph->{PROP_USAGEMAPCRYOBJ}[$loopIdx_s] }, $numSubSubHash1_ph );
      $startAdr += 2;

      # data of xObjType_u8
      my $numSubSubHash2_ph = {
        "NAME"         => "xObjType_u8",
        "STARTADR"     => $startAdr,
        "CONTENT_TYPE" => "uint8",
        "CONTENT"      => $usagesArr_ph->{'CryTyp'},
        "CONTENT_HEX"  => ConvDec2Hex8( $usagesArr_ph->{'CryTyp'}, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
      };
      push( @{ $usageArrCryptObjs_ph->{PROP_USAGEMAPCRYOBJ}[$loopIdx_s] }, $numSubSubHash2_ph );
      $startAdr += 1;

      $loopIdx_s++;
    } ## end for my $usagesArr_ph ( ...)
    push( @cfgHexStruc_a, $usageArrCryptObjs_ph );
  }    #if ( defined($usageMap_ph) )

  ########################################################################
  # create array of all PROPERTIES records;
  ########################################################################

  #####################################
  # PROPERTIES of M17PUB
  #####################################
  $elemPropM17pub_ph = { "PROP_M17PUB" => [] };

  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "M17PUB" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xExponent_s       = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Exponent};
    $xUserDefId_s      = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_IdNum};

    # data of nrExponent_u32
    my $numSubSubHash1_ph = {
      "NAME"         => "nrExponent_u32",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint32",
      "CONTENT"      => $xExponent_s,
      "CONTENT_HEX"  => ConvDec2Hex32( $xExponent_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
    };
    push( @{ $elemPropM17pub_ph->{PROP_M17PUB}[$idxCryptObjSpec_s] }, $numSubSubHash1_ph );
    $startAdr += 4;

    # data of xUserDefId_s16;
    my $numSubSubHash2_ph = {
      "NAME"         => "xUserDefId_s16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "sint16",
      "CONTENT"      => $xUserDefId_s,
      "CONTENT_HEX"  => ConvDec2Hex16( $xUserDefId_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER}, "SIGNED" )
    };
    push( @{ $elemPropM17pub_ph->{PROP_M17PUB}[$idxCryptObjSpec_s] }, $numSubSubHash2_ph );
    $startAdr += 2;

    # data of xModSize_u8
    $contentTpl_s = "len8_PROP_%s_MODULUS[%d]";
    my $numSubSubHash3_ph = {
      "NAME"         => "xModSize_u8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "FF",
    };
    push( @{ $elemPropM17pub_ph->{PROP_M17PUB}[$idxCryptObjSpec_s] }, $numSubSubHash3_ph );
    $startAdr += 1;

    # data of xModulus_au8
    $contentTpl_s = "ref_PROP_%s_MODULUS[%d]";

    my $numSubSubHash4_ph = {
      "NAME"         => "xModulus_au8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "ref",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABBCCDD",
    };
    push( @{ $elemPropM17pub_ph->{PROP_M17PUB}[$idxCryptObjSpec_s] }, $numSubSubHash4_ph );
    $startAdr += 4;
  } ## end for $idxCryptObj_s ( 0 ...)

  #  push( @cfgHexStruc_a, $elemPropM17pubMod_ph );
  push( @cfgHexStruc_a, $elemPropM17pub_ph );

  #####################################
  # PROPERTIES of M17SYM
  #####################################
  $elemPropM17sym_ph = { "PROP_M17SYM" => [] };

  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "M17SYM" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xExponent_s       = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Exponent};
    $xUserDefId_s      = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_IdNum};

    # data of nrExponent_u32
    my $numSubSubHash1_ph = {
      "NAME"         => "nrExponent_u32",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint32",
      "CONTENT"      => $xExponent_s,
      "CONTENT_HEX"  => ConvDec2Hex32( $xExponent_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
    };
    push( @{ $elemPropM17sym_ph->{PROP_M17SYM}[$idxCryptObjSpec_s] }, $numSubSubHash1_ph );
    $startAdr += 4;

    # data of xUserDefId_s16;
    my $numSubSubHash2_ph = {
      "NAME"         => "xUserDefId_s16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "sint16",
      "CONTENT"      => $xUserDefId_s,
      "CONTENT_HEX"  => ConvDec2Hex16( $xUserDefId_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER}, "SIGNED" )
    };
    push( @{ $elemPropM17sym_ph->{PROP_M17SYM}[$idxCryptObjSpec_s] }, $numSubSubHash2_ph );
    $startAdr += 2;

    # data of xModSize_u8
    $contentTpl_s = "len8_PROP_%s_MODULUS[%d]";
    my $numSubSubHash3_ph = {
      "NAME"         => "xModSize_u8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "FF",
    };
    push( @{ $elemPropM17sym_ph->{PROP_M17SYM}[$idxCryptObjSpec_s] }, $numSubSubHash3_ph );
    $startAdr += 1;

    # data of xModulus_au8
    $contentTpl_s = "ref_PROP_%s_MODULUS[%d]";
    my $numSubSubHash4_ph = {
      "NAME"         => "xModulus_au8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "ref",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABBCCDD",
    };
    push( @{ $elemPropM17sym_ph->{PROP_M17SYM}[$idxCryptObjSpec_s] }, $numSubSubHash4_ph );
    $startAdr += 4;
  } ## end for $idxCryptObj_s ( 0 ...)

  #  push( @cfgHexStruc_a, $elemPropM17pubMod_ph );
  push( @cfgHexStruc_a, $elemPropM17sym_ph );

  #####################################
  # PROPERTIES of AESKEY
  #####################################
  $elemPropAeskey_ph = { "PROP_AESKEY" => [] };

  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "AESKEY" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xAESAlgo_s        = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_AES_AlgoIdentId};
    $xUserDefId_s      = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_IdNum};
    $xMasterKey_s      = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_AES_MasterKeyId};
    $xAESCheckMode_s   = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_AES_CheckModeId};
    $xEncrKey_s        = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_AES_EncrKeyId};

    # data of xAESAlgo_u8
    my $numSubSubHash1_ph = {
      "NAME"         => "xAESAlgo_u8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8",
      "CONTENT"      => $xAESAlgo_s,
      "CONTENT_HEX"  => ConvDec2Hex8( $xAESAlgo_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
    };
    push( @{ $elemPropAeskey_ph->{PROP_AESKEY}[$idxCryptObjSpec_s] }, $numSubSubHash1_ph );
    $startAdr += 1;

    # data of xAESCkMode_u8
    my $numSubSubHash2_ph = {
      "NAME"         => "xAESCkMode_u8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8",
      "CONTENT"      => $xAESCheckMode_s,
      "CONTENT_HEX"  => ConvDec2Hex8( $xAESCheckMode_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
    };
    push( @{ $elemPropAeskey_ph->{PROP_AESKEY}[$idxCryptObjSpec_s] }, $numSubSubHash2_ph );
    $startAdr += 1;

    # data of xUserDefId_s16
    my $numSubSubHash3_ph = {
      "NAME"         => "xUserDefId_s16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "sint16",
      "CONTENT"      => $xUserDefId_s,
      "CONTENT_HEX"  => ConvDec2Hex16( $xUserDefId_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER}, "SIGNED" )
    };
    push( @{ $elemPropAeskey_ph->{PROP_AESKEY}[$idxCryptObjSpec_s] }, $numSubSubHash3_ph );
    $startAdr += 2;

    # data of xMasterKey_u16
    my $numSubSubHash4_ph = {
      "NAME"         => "xMasterKey_u16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint16",
      "CONTENT"      => $xMasterKey_s,
      "CONTENT_HEX"  => ConvDec2Hex16( $xMasterKey_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
    };
    push( @{ $elemPropAeskey_ph->{PROP_AESKEY}[$idxCryptObjSpec_s] }, $numSubSubHash4_ph );
    $startAdr += 2;

    # data of xEncrKey_u16
    my $numSubSubHash5_ph = {
      "NAME"         => "xEncrKey_u16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint16",
      "CONTENT"      => $xEncrKey_s,
      "CONTENT_HEX"  => ConvDec2Hex16( $xEncrKey_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
    };
    push( @{ $elemPropAeskey_ph->{PROP_AESKEY}[$idxCryptObjSpec_s] }, $numSubSubHash5_ph );
    $startAdr += 2;

    $contentTpl_s = "ref_PROP_%s_TESTSTRING[%d]";
    my $numSubSubHash6_ph = {
      "NAME"         => "xAESTestString_pu8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "ref",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABBCCDD",
    };
    push( @{ $elemPropAeskey_ph->{PROP_AESKEY}[$idxCryptObjSpec_s] }, $numSubSubHash6_ph );
    $startAdr += 4;

    # data of xMasterKey_u16

  } ## end for $idxCryptObj_s ( 0 ...)

  #  push( @cfgHexStruc_a, $elemPropM17pubMod_ph );
  push( @cfgHexStruc_a, $elemPropAeskey_ph );

  #####################################
  # PROPERTIES of CERTIF
  #####################################
  $elemPropCertif_ph = { "PROP_CERTIF" => [] };

  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "CERTIF" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xUserDefId_s      = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_IdNum};
    $xCertClass_s      = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Certificate_ClassId};

    # data of nrSubjectSize_u16
    $contentTpl_s = "len16_PROP_%s_SUBJ[%d]";
    my $numSubSubHash1_ph = {
      "NAME"         => "nrSubjectSize_u16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint16",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABB",
    };
    push( @{ $elemPropCertif_ph->{PROP_CERTIF}[$idxCryptObjSpec_s] }, $numSubSubHash1_ph );
    $startAdr += 2;

    # data of xUserDefId_s16
    my $numSubSubHash2_ph = {
      "NAME"         => "xUserDefId_s16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "sint16",
      "CONTENT"      => $xUserDefId_s,
      "CONTENT_HEX"  => ConvDec2Hex16( $xUserDefId_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER}, "SIGNED" )
    };
    push( @{ $elemPropCertif_ph->{PROP_CERTIF}[$idxCryptObjSpec_s] }, $numSubSubHash2_ph );
    $startAdr += 2;

    # data of xSubject_pau8
    $contentTpl_s = "ref_PROP_%s_SUBJ[%d]";
    my $numSubSubHash3_ph = {
      "NAME"         => "xSubject_pau8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "ref",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABBCCDD",
    };
    push( @{ $elemPropCertif_ph->{PROP_CERTIF}[$idxCryptObjSpec_s] }, $numSubSubHash3_ph );
    $startAdr += 4;

    # data of nrCertSize_u16
    $contentTpl_s = "len16_PROP_%s_CERT[%d]";
    my $numSubSubHash4_ph = {
      "NAME"         => "nrCertSize_u16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint16",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABB",
    };
    push( @{ $elemPropCertif_ph->{PROP_CERTIF}[$idxCryptObjSpec_s] }, $numSubSubHash4_ph );
    $startAdr += 2;

    # data of xCertifcate_pau8
    $contentTpl_s = "ref_PROP_%s_CERT[%d]";
    my $numSubSubHash5_ph = {
      "NAME"         => "xCertifcate_pau8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "ref",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABBCCDD",
    };
    push( @{ $elemPropCertif_ph->{PROP_CERTIF}[$idxCryptObjSpec_s] }, $numSubSubHash5_ph );
    $startAdr += 4;

    # data of xCertFlags_u8
    my $numSubSubHash6_ph = {
      "NAME"         => "xCertFlags_u8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8",
      "CONTENT"      => $xCertClass_s,
      "CONTENT_HEX"  => ConvDec2Hex8( $xCertClass_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
    };

    push( @{ $elemPropCertif_ph->{PROP_CERTIF}[$idxCryptObjSpec_s] }, $numSubSubHash6_ph );
    $startAdr += 1;

  } ## end for $idxCryptObj_s ( 0 ...)

  push( @cfgHexStruc_a, $elemPropCertif_ph );

  #####################################
  # PROPERTIES of OBJTID
  #####################################
  $elemPropObjtid_ph = { "PROP_OBJTID" => [] };

  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "OBJTID" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xUserDefId_s      = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_IdNum};

    # data of nrCodedOIDSize_u16
    $contentTpl_s = "len16_PROP_%s_CODED[%d]";

    my $numSubSubHash1_ph = {
      "NAME"         => "nrCodedOIDSize_u16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint32",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABB",
    };
    push( @{ $elemPropObjtid_ph->{PROP_OBJTID}[$idxCryptObjSpec_s] }, $numSubSubHash1_ph );
    $startAdr += 2;

    # data of xUserDefId_s16
    my $numSubSubHash2_ph = {
      "NAME"         => "xUserDefId_s16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "sint16",
      "CONTENT"      => $xUserDefId_s,
      "CONTENT_HEX"  => ConvDec2Hex16( $xUserDefId_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER}, "SIGNED" )
    };
    push( @{ $elemPropObjtid_ph->{PROP_OBJTID}[$idxCryptObjSpec_s] }, $numSubSubHash2_ph );
    $startAdr += 2;

    # data of xCodedOID_pau8
    $contentTpl_s = "ref_PROP_%s_CODED[%d]";

    my $numSubSubHash3_ph = {
      "NAME"         => "xCodedOID_pau8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "ref",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABBCCDD",
    };
    push( @{ $elemPropObjtid_ph->{PROP_OBJTID}[$idxCryptObjSpec_s] }, $numSubSubHash3_ph );
    $startAdr += 4;

  } ## end for $idxCryptObj_s ( 0 ...)
  push( @cfgHexStruc_a, $elemPropObjtid_ph );

  #####################################
  # PROPERTIES of RSAKEY
  #####################################
  $elemPropRsakey_ph = { "PROP_RSAKEY" => [] };

  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "RSAKEY" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xUserDefId_s      = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_IdNum};

    # data of nrRSAKeySize_u16
    $contentTpl_s = "len16_PROP_%s_KEY[%d]";
    my $numSubSubHash1_ph = {
      "NAME"         => "nrRSAKeySize_u16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint16",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABB",
    };
    push( @{ $elemPropRsakey_ph->{PROP_RSAKEY}[$idxCryptObjSpec_s] }, $numSubSubHash1_ph );
    $startAdr += 2;

    # data of nrRSAExSize_u16
    $contentTpl_s = "len16_PROP_%s_EXP[%d]";
    my $numSubSubHash2_ph = {
      "NAME"         => "nrRSAExSize_u16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint16",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABB",
    };
    push( @{ $elemPropRsakey_ph->{PROP_RSAKEY}[$idxCryptObjSpec_s] }, $numSubSubHash2_ph );
    $startAdr += 2;

    # data of xUserDefId_s16
    my $numSubSubHash3_ph = {
      "NAME"         => "xUserDefId_s16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "sint16",
      "CONTENT"      => $xUserDefId_s,
      "CONTENT_HEX"  => ConvDec2Hex16( $xUserDefId_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER}, "SIGNED" )
    };
    push( @{ $elemPropRsakey_ph->{PROP_RSAKEY}[$idxCryptObjSpec_s] }, $numSubSubHash3_ph );
    $startAdr += 2;

    # data of xRSAKey_pau8
    $contentTpl_s = "ref_PROP_%s_KEY[%d]";
    my $numSubSubHash4_ph = {
      "NAME"         => "xRSAKey_pau8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "ref",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABBCCDD",
    };
    push( @{ $elemPropRsakey_ph->{PROP_RSAKEY}[$idxCryptObjSpec_s] }, $numSubSubHash4_ph );
    $startAdr += 4;

    # data of xRSAEx_pau8
    $contentTpl_s = "ref_PROP_%s_EXP[%d]";
    my $numSubSubHash5_ph = {
      "NAME"         => "xRSAEx_pau8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "ref",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABBCCDD",
    };
    push( @{ $elemPropRsakey_ph->{PROP_RSAKEY}[$idxCryptObjSpec_s] }, $numSubSubHash5_ph );
    $startAdr += 4;

  } ## end for $idxCryptObj_s ( 0 ...)
  push( @cfgHexStruc_a, $elemPropRsakey_ph );

  #####################################
  # PROPERTIES of SECDAT
  #####################################
  $elemPropSecdat_ph = { "PROP_SECDAT" => [] };

  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "SECDAT" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xUserDefId_s      = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_IdNum};
    my $cntSecDataLen_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_SecData_len};

    # data of nrSecretDataSize_u16
    my $numSubSubHash1_ph = {
      "NAME"         => "nrSecretDataSize_u16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint16",
      "CONTENT"      => $cntSecDataLen_s,
      "CONTENT_HEX"  => ConvDec2Hex16( $cntSecDataLen_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )
    };
    push( @{ $elemPropSecdat_ph->{PROP_SECDAT}[$idxCryptObjSpec_s] }, $numSubSubHash1_ph );
    $startAdr += 2;

    # data of xUserDefId_s16
    my $numSubSubHash2_ph = {
      "NAME"         => "xUserDefId_s16",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "sint16",
      "CONTENT"      => $xUserDefId_s,
      "CONTENT_HEX"  => ConvDec2Hex16( $xUserDefId_s, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER}, "SIGNED" )
    };
    push( @{ $elemPropSecdat_ph->{PROP_SECDAT}[$idxCryptObjSpec_s] }, $numSubSubHash2_ph );
    $startAdr += 2;

    # data of xTestData_pau8
    $contentTpl_s = "ref_PROP_%s_TESTSTRING[%d]";
    my $numSubSubHash3_ph = {
      "NAME"         => "xTestData_pau8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "ref",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABBCCDD",
    };
    push( @{ $elemPropSecdat_ph->{PROP_SECDAT}[$idxCryptObjSpec_s] }, $numSubSubHash3_ph );
    $startAdr += 4;

    # data of xTestData_pau8
    $contentTpl_s = "ref_PROP_%s_INITSTRING[%d]";
    my $numSubSubHash4_ph = {
      "NAME"         => "xInitData_pau8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "ref",
      "CONTENT"      => sprintf( $contentTpl_s, $xType_s, $idxCryptObjSpec_s ),
      "CONTENT_HEX"  => "AABBCCDD",
    };
    push( @{ $elemPropSecdat_ph->{PROP_SECDAT}[$idxCryptObjSpec_s] }, $numSubSubHash4_ph );
    $startAdr += 4;
  } ## end for $idxCryptObj_s ( 0 ...)
  push( @cfgHexStruc_a, $elemPropSecdat_ph );

  ########################################################################
  # create array of all PROPERTIES subrecords;
  ########################################################################

  #####################################
  # PROPERTIES of PROP_M17PUB_MODULUS
  #####################################
  $elemPropM17pubMod_ph = { "PROP_M17PUB_MODULUS" => [] };
  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "M17PUB" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xModulus_s        = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Modulus};

    # data of xModulus_au8
    my $numSubSubHash1_ph = {
      "NAME"         => "xModulus_au8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint32",
      "CONTENT"      => $xModulus_s,
      "CONTENT_HEX"  => $xModulus_s,
    };
    $startAdr += GetHexSeqByteLength($xModulus_s);
    push( @{ $elemPropM17pubMod_ph->{PROP_M17PUB_MODULUS}[$idxCryptObjSpec_s] }, $numSubSubHash1_ph );

    #    $startAdr += 4;
  } ## end for $idxCryptObj_s ( 0 ...)
  push( @cfgHexStruc_a, $elemPropM17pubMod_ph );

  #####################################
  # PROPERTIES of PROP_M17SYM_MODULUS
  #####################################
  $elemPropM17symMod_ph = { "PROP_M17SYM_MODULUS" => [] };
  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "M17SYM" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xModulus_s        = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Modulus};

    # data of xModulus_au8
    my $numSubSubHash1_ph = {
      "NAME"         => "xModulus_au8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint32",
      "CONTENT"      => $xModulus_s,
      "CONTENT_HEX"  => $xModulus_s,
    };
    $startAdr += GetHexSeqByteLength($xModulus_s);

    #    $startAdr += length($xModulus_s) / 2;
    push( @{ $elemPropM17symMod_ph->{PROP_M17SYM_MODULUS}[$idxCryptObjSpec_s] }, $numSubSubHash1_ph );
  } ## end for $idxCryptObj_s ( 0 ...)
  push( @cfgHexStruc_a, $elemPropM17symMod_ph );

  #####################################
  # PROPERTIES of PROP_AESKEY_TESTSTRING
  #####################################
  $elemPropAeskeyTeststr_ph = { "PROP_AESKEY_TESTSTRING" => [] };
  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "AESKEY" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xAESTestString_s  = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_AES_TestString};

    if ( !defined $xAESTestString_s )
    {
      next;
    }

    # data of xAESTestString_pu8
    my $numSubSubHash2_ph = {
      "NAME"         => "xAESTestString_pu8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8*",
      "CONTENT"      => $xAESTestString_s,
      "CONTENT_HEX"  => $xAESTestString_s,
    };
    $startAdr += GetHexSeqByteLength($xAESTestString_s);

    #    $startAdr += length($xAESTestString_s)/2;
    push( @{ $elemPropAeskeyTeststr_ph->{PROP_AESKEY_TESTSTRING}[$idxCryptObjSpec_s] }, $numSubSubHash2_ph );
  } ## end for $idxCryptObj_s ( 0 ...)

  push( @cfgHexStruc_a, $elemPropAeskeyTeststr_ph );

  #####################################
  # PROPERTIES of PROP_CERTIF_SUBJ
  #####################################
  $elemPropCertifSubj_ph = { "PROP_CERTIF_SUBJ" => [] };
  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {

    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "CERTIF" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xCertifSubj_s     = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Certificate_Subject};

    # data of xSubject_pau8
    $contentHex_s = uc( unpack( "H*", $xCertifSubj_s ) );
    my $numSubSubHash1_ph = {
      "NAME"         => "xSubject_pau8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8*",
      "CONTENT"      => $xCertifSubj_s,
      "CONTENT_HEX"  => $contentHex_s,
    };
    $startAdr += GetHexSeqByteLength($contentHex_s);

    #    $startAdr += length($contentHex_s)/2;
    push( @{ $elemPropCertifSubj_ph->{PROP_CERTIF_SUBJ}[$idxCryptObjSpec_s] }, $numSubSubHash1_ph );
  } ## end for $idxCryptObj_s ( 0 ...)

  push( @cfgHexStruc_a, $elemPropCertifSubj_ph );

  #####################################
  # PROPERTIES of PROP_CERTIF_CERT
  #####################################
  $elemPropCertifCert_ph = { "PROP_CERTIF_CERT" => [] };
  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "CERTIF" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xCertificate_s    = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Certificate_Cont};

    $contentHex_s = uc($xCertificate_s);
    $contentHex_s =~ s/\s+//g;

    # data of xCertifcate_pau8
    my $numSubSubHash2_ph = {
      "NAME"         => "xCertifcate_pau8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8*",
      "CONTENT"      => $xCertificate_s,
      "CONTENT_HEX"  => $contentHex_s,
    };
    $startAdr += GetHexSeqByteLength($contentHex_s);

    #    $startAdr += length($contentHex_s)/2;
    push( @{ $elemPropCertifCert_ph->{PROP_CERTIF_CERT}[$idxCryptObjSpec_s] }, $numSubSubHash2_ph );
  } ## end for $idxCryptObj_s ( 0 ...)

  push( @cfgHexStruc_a, $elemPropCertifCert_ph );

  #####################################
  # PROPERTIES of PROP_OBJTID_CODED
  #####################################
  $elemPropObjtidCoded_ph = { "PROP_OBJTID_CODED" => [] };
  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "OBJTID" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xOIDCoded_s       = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_OID_Packed};

    #if (!defined $xAESTestString_s)
    #{
    #  next;
    #}

    $contentHex_s = uc($xOIDCoded_s);
    $contentHex_s =~ s/\s+//g;

    # data of xCodedOID_pau8
    my $numSubSubHash2_ph = {
      "NAME"         => "xCodedOID_pau8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8*",
      "CONTENT"      => $xOIDCoded_s,
      "CONTENT_HEX"  => $contentHex_s,
    };
    $startAdr += GetHexSeqByteLength($contentHex_s);

    #    $startAdr += length($contentHex_s)/2;
    push( @{ $elemPropObjtidCoded_ph->{PROP_OBJTID_CODED}[$idxCryptObjSpec_s] }, $numSubSubHash2_ph );
  } ## end for $idxCryptObj_s ( 0 ...)
  push( @cfgHexStruc_a, $elemPropObjtidCoded_ph );

  #####################################
  # PROPERTIES of PROP_RSAKEY_KEY
  #####################################
  $elemPropRsakeyKey_ph = { "PROP_RSAKEY_KEY" => [] };
  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "RSAKEY" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xKeyStr_s         = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Modulus};

    # data of xRSAKey_pau8
    my $numSubSubHash1_ph = {
      "NAME"         => "xRSAKey_pau8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8*",
      "CONTENT"      => $xKeyStr_s,
      "CONTENT_HEX"  => $xKeyStr_s,
    };
    $startAdr += GetHexSeqByteLength($xKeyStr_s);

    #    $startAdr += length($xKeyStr_s) / 2;
    push( @{ $elemPropRsakeyKey_ph->{PROP_RSAKEY_KEY}[$idxCryptObjSpec_s] }, $numSubSubHash1_ph );
  } ## end for $idxCryptObj_s ( 0 ...)
  push( @cfgHexStruc_a, $elemPropRsakeyKey_ph );

  #####################################
  # PROPERTIES of PROP_RSAKEY_EXP
  #####################################
  $elemPropRsakeyExp_ph = { "PROP_RSAKEY_EXP" => [] };
  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "RSAKEY" )
    {
      next;
    }

    $idxCryptObjSpec_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xKeyExp_s         = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Exponent};

    # data of xRSAEx_pau8
    my $numSubSubHash1_ph = {
      "NAME"         => "xRSAEx_pau8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8*",
      "CONTENT"      => $xKeyExp_s,
      "CONTENT_HEX"  => $xKeyExp_s,
    };

    #    $startAdr += length($xKeyExp_s) / 2;
    $startAdr += GetHexSeqByteLength($xKeyExp_s);
    push( @{ $elemPropRsakeyExp_ph->{PROP_RSAKEY_EXP}[$idxCryptObjSpec_s] }, $numSubSubHash1_ph );
  } ## end for $idxCryptObj_s ( 0 ...)
  push( @cfgHexStruc_a, $elemPropRsakeyExp_ph );

  #####################################
  # PROPERTIES of PROP_SECDAT_TESTSTRING
  #####################################
  $elemPropSecdatTeststr_ph = { "PROP_SECDAT_TESTSTRING" => [] };
  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "SECDAT" )
    {
      next;
    }

    $idxCryptObjSpec_s   = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xSecdatTestString_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_SecData_TestString};

    if ( !defined $xSecdatTestString_s )
    {
      next;
    }

    # data of xTestData_pau8
    my $numSubSubHash1_ph = {
      "NAME"         => "xTestData_pau8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8*",
      "CONTENT"      => $xSecdatTestString_s,
      "CONTENT_HEX"  => $xSecdatTestString_s,
    };
    $startAdr += GetHexSeqByteLength($xSecdatTestString_s);
    push( @{ $elemPropSecdatTeststr_ph->{PROP_SECDAT_TESTSTRING}[$idxCryptObjSpec_s] }, $numSubSubHash1_ph );
  } ## end for $idxCryptObj_s ( 0 ...)
  push( @cfgHexStruc_a, $elemPropSecdatTeststr_ph );

  #####################################
  # PROPERTIES of PROP_SECDAT_INITSTRING
  #####################################
  $elemPropSecdatInitstr_ph = { "PROP_SECDAT_INITSTRING" => [] };
  for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
  {
    $xType_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

    if ( $xType_s ne "SECDAT" )
    {
      next;
    }

    $idxCryptObjSpec_s   = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
    $xSecdatInitString_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_SecData_ValuesInit};

    if ( !defined $xSecdatInitString_s )
    {
      next;
    }

    # data of xInitData_pau8
    my $numSubSubHash1_ph = {
      "NAME"         => "xInitData_pau8",
      "STARTADR"     => $startAdr,
      "CONTENT_TYPE" => "uint8*",
      "CONTENT"      => $xSecdatInitString_s,
      "CONTENT_HEX"  => $xSecdatInitString_s,
    };
    $startAdr += GetHexSeqByteLength($xSecdatInitString_s);
    push( @{ $elemPropSecdatInitstr_ph->{PROP_SECDAT_INITSTRING}[$idxCryptObjSpec_s] }, $numSubSubHash1_ph );

  } ## end for $idxCryptObj_s ( 0 ...)
  push( @cfgHexStruc_a, $elemPropSecdatInitstr_ph );

  #####################################
  # Create a crc32 digest at the end
  #####################################
  $elemCrc32_ph = { "CRC32_DIGEST" => [] };
  $numCrc32_ph = {
    "NAME"         => "CRC32_DIGEST",
    "STARTADR"     => $startAdr,
    "CONTENT_TYPE" => "uint32",
    "CONTENT_HEX"  => "CC32CC32",
    "CONTENT"      => 0xCC32CC32,
  };
  $startAdr += 4;
  push( @{ $elemCrc32_ph->{CRC32_DIGEST}[0] }, $numCrc32_ph );

  push( @cfgHexStruc_a, $elemCrc32_ph );

  $fileDumpGenName1_s = $dirReport_s . 'rba_EcuSecu_Dump_cfgHexStruc1.txt';
  conf_process::CreateDumpFileLocalHash( $fileDumpGenName1_s, \@cfgHexStruc_a );

  ########################################################################
  # resolve references to comp elements
  ########################################################################

  for $idx_s ( 0 .. $#cfgHexStruc_a )
  {

    # Avoid check objects that don't have references
    if (
         ( exists $cfgHexStruc_a[$idx_s]{"NUM"} )
      || ( exists $cfgHexStruc_a[$idx_s]{"STFLAGS"} )
      || ( exists $cfgHexStruc_a[$idx_s]{"RAMOSWAIT"} )
      || ( exists $cfgHexStruc_a[$idx_s]{"RTTD"} )

      || ( exists $cfgHexStruc_a[$idx_s]{"CRC32_DIGEST"} )
      || ( exists $cfgHexStruc_a[$idx_s]{"PROP_USAGEMAPSTRUC"} )
      || ( exists $cfgHexStruc_a[$idx_s]{"PROP_USAGEMAPCRYOBJ"} )
      )
    {
      next;
    }
    else
    {
      $cfgHexSubStruc_ph = $cfgHexStruc_a[$idx_s];
      @cfgHexSubStruc_a  = %{$cfgHexSubStruc_ph};
      $key_s             = $cfgHexSubStruc_a[0];     # contains CRYOBJS, PROP_M17PUB, ...
      for $cfgHexSubStruc_pa ( @{ $cfgHexStruc_a[$idx_s]{$key_s} } )
      {
        for $cfgHexSubSubStruc_ph ( @{$cfgHexSubStruc_pa} )
        {
          $content_s = $cfgHexSubSubStruc_ph->{CONTENT};
          if ( $content_s =~ /^ref_(\w+)_(\w+)\[(\d+)\]*/ )
          {
            $elem1_s   = $1;
            $elem2_s   = $2;
            $idxComp_s = $3;
            $elem_s    = $elem1_s . "_" . $elem2_s;

            $cfgHexSubSubStruc_ph->{CONTENT} = GetRefAdr( \@cfgHexStruc_a, $elem_s, $idxComp_s );

            $cfgHexSubSubStruc_ph->{CONTENT_HEX} =
              ConvDec2Hex32( $cfgHexSubSubStruc_ph->{CONTENT}, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )

          }
          elsif ( $content_s =~ /^len(\d+)_([A-Z]+)_([A-Z0-9_]+)\[(\d+)\]*/ )
          {
            $bitSize_s = $1;
            $elem1_s   = $2;
            $elem2_s   = $3;
            $idxComp_s = $4;
            $elem_s    = $elem1_s . "_" . $elem2_s;

            $cfgHexSubSubStruc_ph->{CONTENT} = GetHexSeqByteFromPropStruc( \@cfgHexStruc_a, $elem_s, $idxComp_s );

            if ( $bitSize_s == 8 )
            {
              $cfgHexSubSubStruc_ph->{CONTENT_HEX} =
                ConvDec2Hex8( $cfgHexSubSubStruc_ph->{CONTENT}, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} );
            }
            elsif ( $bitSize_s == 16 )
            {
              $cfgHexSubSubStruc_ph->{CONTENT_HEX} =
                ConvDec2Hex16( $cfgHexSubSubStruc_ph->{CONTENT}, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} );
            }
            else
            {
              $cfgHexSubSubStruc_ph->{CONTENT_HEX} =
                ConvDec2Hex32( $cfgHexSubSubStruc_ph->{CONTENT}, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} )

            }
          } ## end elsif ( $content_s =~ /^len(\d+)_([A-Z]+)_([A-Z0-9_]+)\[(\d+)\]*/...)

        } ## end for $cfgHexSubSubStruc_ph...
      } ## end for $cfgHexSubStruc_pa ...
    } ## end else [ if ( ( exists $cfgHexStruc_a...))]
  } ## end for $idx_s ( 0 .. $#cfgHexStruc_a...)

  $fileDumpGenName2_s = $dirReport_s . 'rba_EcuSecu_Dump_cfgHexStruc2.txt';
  conf_process::CreateDumpFileLocalHash( $fileDumpGenName2_s, \@cfgHexStruc_a );

  ###########################################################################################################
  # add start adress to references. Also subsitutes relative addresses with actual addresses for some cryobjs.
  # These actual start addresses are redundant for hex generation
  # They arecalcuated only for manual verification of the hex generation.
  ###########################################################################################################

  for $idx_s ( 0 .. $#cfgHexStruc_a )
  {

    # As NUM,STFLAGS and RAMOSWAIT are not array type avoid looping on them.
    # The sideaffect is that their redundant start address is not calculated.
    if ( ( exists $cfgHexStruc_a[$idx_s]{"NUM"} )
      || ( exists $cfgHexStruc_a[$idx_s]{"STFLAGS"} )
      || ( exists $cfgHexStruc_a[$idx_s]{"RAMOSWAIT"} ) )

    {
      next;
    }
    else
    {
      $cfgHexSubStruc_ph = $cfgHexStruc_a[$idx_s];
      @cfgHexSubStruc_a  = %{$cfgHexSubStruc_ph};
      $key_s             = $cfgHexSubStruc_a[0];
      for $cfgHexSubStruc_pa ( @{ $cfgHexStruc_a[$idx_s]{$key_s} } )
      {
        for $cfgHexSubSubStruc_ph ( @{$cfgHexSubStruc_pa} )
        {
          if ( exists $cfgHexSubSubStruc_ph->{STARTADR} )
          {
            $cfgHexSubSubStruc_ph->{STARTADR} += $startAdressCfgHex_s;
            $cfgHexSubSubStruc_ph->{STARTADR_HEX} = sprintf( "%08X", $cfgHexSubSubStruc_ph->{STARTADR} );
          }

          if ( ( exists $cfgHexSubSubStruc_ph->{CONTENT_TYPE} )
            && ( exists $cfgHexSubSubStruc_ph->{CONTENT} ) )
          {
            $contentType_s = $cfgHexSubSubStruc_ph->{CONTENT_TYPE};
            $content_s     = $cfgHexSubSubStruc_ph->{CONTENT};
            if ( ( $contentType_s =~ /^ref$/ ) && ( $content_s != 0 ) )
            {
              $cfgHexSubSubStruc_ph->{CONTENT} += $startAdressCfgHex_s;

              $cfgHexSubSubStruc_ph->{"CONTENT_HEX"} =
                ConvDec2Hex32( $cfgHexSubSubStruc_ph->{CONTENT}, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} );
            }
          }
        } ## end for $cfgHexSubSubStruc_ph...
      } ## end for $cfgHexSubStruc_pa ...
    } ## end else [ if ( ( exists $cfgHexStruc_a...))]
  } ## end for $idx_s ( 0 .. $#cfgHexStruc_a...)

  $fileDumpGenName3_s = $dirReport_s . 'rba_EcuSecu_Dump_cfgHexStruc3.txt';
  conf_process::CreateDumpFileLocalHash( $fileDumpGenName3_s, \@cfgHexStruc_a );

  $cfgHexStruc_h{$xComp_s} = \@cfgHexStruc_a;
} ## end sub CreateCfgHexStruc

#----------------------------------------------------------------------------------------------------------------------
# GetRefAdr: Gets the start adress (value of "STARTADR") of a component in a crypto objects property.
#----------------------------------------------------------------------------------------------------------------------
sub GetRefAdr
{
  my $cfgHexStruc_pa = $_[0];

  my $elemX_s   = $_[1];    # e.g  PROP_M17PUB, PROP...M17PUB_MODULUS
  my $idxComp_s = $_[2];

  my $idx_s;
  my @cfgHexStruc_a;
  my @cfgHexSubStruc_a;
  my $cfgHexSubStruc_ph;
  my $cfgHexSubStruc_pa;
  my $cfgHexSubSubStruc_ph;
  my %cfgHexSubSubStruc_ph;
  my $key_s;
  my $xRetVal_s = 0;

  @cfgHexStruc_a = @{$cfgHexStruc_pa};
  for $idx_s ( 0 .. $#cfgHexStruc_a )
  {

    # Avoid checking objects that are not referenced
    if ( exists $cfgHexStruc_a[$idx_s]{"NUM"} )
    {
      ;
    }
    elsif ( $cfgHexStruc_a[$idx_s]{"STFLAGS"} )
    {
      ;
    }
    elsif ( $cfgHexStruc_a[$idx_s]{"RAMOSWAIT"} )
    {
      ;
    }
    elsif ( $cfgHexStruc_a[$idx_s]{"RTTD"} )
    {
      ;
    }
    elsif ( $cfgHexStruc_a[$idx_s]{"USAGEPTRS"} )
    {
      ;
    }
    elsif ( $cfgHexStruc_a[$idx_s]{"CRYPTOBJS"} )
    {
      ;
    }
    else
    {
      #
      #         'HSM' => [
      #
      #      $idx_s ->     #0
      #                    {
      #                      'NUM' => {
      #                                 ...
      #                                }
      #                    },
      #      $idx_s ->     #1
      #                    {
      #                      'STFLAGS' => []
      #                    },
      #      $idx_s ->     #2
      #                    {
      #         $key_s ->    'CRYPTOBJS' => [
      #
      #              $idxComp_s ->            #0
      #                                       [
      #                                         #0
      #                                         {
      #                                           'CONTENT' => ..
      #                                           'STARTADR' => ..
      #                                         },
      #                    #3
      #                    {
      #        $key_s ->     'PROP_USAGEMAPSTRUC' => []
      #                    },
      #
      #
      $cfgHexSubStruc_ph = $cfgHexStruc_a[$idx_s];

      #
      # The hash $cfgHexSubStruc_ph always contains only one key->value combination; so
      # the index 0 of the resulting is always clear
      #
      @cfgHexSubStruc_a = %{$cfgHexSubStruc_ph};
      $key_s            = $cfgHexSubStruc_a[0];

      if ( $key_s eq $elemX_s )
      {
        if ( ( exists $cfgHexStruc_a[$idx_s]{$key_s}[$idxComp_s][0] )
          && ( defined $cfgHexStruc_a[$idx_s]{$key_s}[$idxComp_s][0]{CONTENT} ) )
        {
          $xRetVal_s = $cfgHexStruc_a[$idx_s]{$key_s}[$idxComp_s][0]{STARTADR};
          last;
        }
      }
    } ## end else [ if ( exists $cfgHexStruc_a...)]
  } ## end for $idx_s ( 0 .. $#cfgHexStruc_a...)

  return $xRetVal_s;
} ## end sub GetRefAdr

#----------------------------------------------------------------------------------------------------------------------
# GetHexSeqByteFromPropStruc: Get the hex sequence of a property hash like PROP_M17PUB_MODULUS.
# For example GetLength(..., PROP_M17PUB_MODULUS, 0 ) returns the byte sequence of the modulus of the crypto object
# M17PUB of index 0.
#----------------------------------------------------------------------------------------------------------------------
sub GetHexSeqByteFromPropStruc
{
  my $cfgHexStruc_pa = $_[0];
  my $elemX_s        = $_[1];    # e.g  PROP_M17SYM_MODULUS  or PROP_M17PUB_MODULUS
  my $idxComp_s      = $_[2];
  my $xHexSeq_ps     = $_[3];

  my $idx_s;
  my @cfgHexStruc_a;
  my @cfgHexSubStruc_a;
  my $cfgHexSubStruc_ph;
  my $cfgHexSubStruc_pa;
  my $cfgHexSubSubStruc_ph;
  my %cfgHexSubSubStruc_ph;
  my $key_s;
  my $xRetVal_s = 0;

  @cfgHexStruc_a = @{$cfgHexStruc_pa};
  for $idx_s ( 0 .. $#cfgHexStruc_a )
  {

    #  Avoid objects that are noz property strucutres with C arrays.
    if ( exists $cfgHexStruc_a[$idx_s]{"NUM"} )
    {
      ;
    }
    elsif ( $cfgHexStruc_a[$idx_s]{"STFLAGS"} )
    {
      ;
    }
    elsif ( $cfgHexStruc_a[$idx_s]{"RAMOSWAIT"} )
    {
      ;
    }
    elsif ( $cfgHexStruc_a[$idx_s]{"RTTD"} )
    {
      ;
    }
    elsif ( $cfgHexStruc_a[$idx_s]{"CRYPTOBJS"} )
    {
      ;
    }
    elsif ( $cfgHexStruc_a[$idx_s]{"PROP_USAGEMAPSTRUC"} )
    {
      ;
    }
    elsif ( $cfgHexStruc_a[$idx_s]{"PROP_USAGEMAPCRYOBJ"} )
    {
      ;
    }
    else
    {
      $cfgHexSubStruc_ph = $cfgHexStruc_a[$idx_s];
      @cfgHexSubStruc_a  = %{$cfgHexSubStruc_ph};
      $key_s             = $cfgHexSubStruc_a[0];

      if ( $key_s eq $elemX_s )
      {
        if ( ( exists $cfgHexStruc_a[$idx_s]{$key_s}[$idxComp_s][0] )
          && ( defined $cfgHexStruc_a[$idx_s]{$key_s}[$idxComp_s][0]{CONTENT} ) )
        {
          $$xHexSeq_ps = $cfgHexStruc_a[$idx_s]{$key_s}[$idxComp_s][0]{CONTENT_HEX};
          $xRetVal_s   = GetHexSeqByteLength($$xHexSeq_ps);
          last;
        }
      }
    } ## end else [ if ( exists $cfgHexStruc_a...)]
  } ## end for $idx_s ( 0 .. $#cfgHexStruc_a...)
  return $xRetVal_s;
} ## end sub GetHexSeqByteFromPropStruc

#----------------------------------------------------------------------------------------------------------------------
# GetHexSeqByteLength: Gets the lenght of a hex sequence; e.g. the sequence "AB00" leads to the value 2.
#----------------------------------------------------------------------------------------------------------------------
sub GetHexSeqByteLength
{
  my $xHexSeq_s = $_[0];    # e.g  "C1DFA5D6AA57EFD6B7442BBBA451463"

  my $xRetVal_s;

  $xHexSeq_s =~ s/\s+//g;
  $xRetVal_s = length($xHexSeq_s) / 2;

  return $xRetVal_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgHex: Generates the cfg hexfile
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated hex file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgHex
{

  # formal parameters
  my $startAdressCfgHex_s = $_[0];    # start adress of the generated cfg hexfile
  my $key_s               = $_[1];    # HSM or ECUSECUSRV
  my $bEmpty_s            = $_[2];    # create empty hexfile or not
  my $crcRaw_ps           = $_[3];

  # local parameters
  my $CfgHex_s;
  my $hexExtLinAdrRec_s;
  my $hexDataAdrChk_s;
  my $hexEOFRec_s;
  my $hexStr_s;
  my $startAdr_s;
  my @cfgHexStruc_a;

  my $idx_s;
  my $cfgHexSubStruc_ph;

  @cfgHexStruc_a = @{ $cfgHexStruc_h{$key_s} };

  $startAdr_s = ( $startAdressCfgHex_s & 0x0000FFFF );

  $hexExtLinAdrRec_s = CreateExtLinAdrRecString($startAdressCfgHex_s);
  $hexEOFRec_s       = ":00000001FF";

  $hexStr_s = CreateCfgHexString( \@cfgHexStruc_a );

  #####################################################################################################################
  # add crc32 to cfg hex string and to internal structures
  #####################################################################################################################
  if ( !$bEmpty_s )    # ($#cfgHexStruc_a > -1)
  {

    # compute CRC32 digest of the whole cfg hextring
    my $crcRaw = HexSeq2Crc32($hexStr_s);    # dec format
    my $crc1 = sprintf( "%x", $crcRaw );     # hex format
    conf_process::Log("crc of the generated cfg hexdata ($key_s) = $crc1\n");
    my $crc2 = ConvDec2Hex32( $crcRaw, $cfgData_h{CPU_INFORMATION}{BYTE_ORDER} );

    # adapt the CRC32 digest entry in the structure %cfgHexStruc_h
    for $idx_s ( 0 .. $#cfgHexStruc_a )
    {
      # Avoid check objects that don't have references
      if ( exists $cfgHexStruc_a[$idx_s]{"CRC32_DIGEST"} )
      {
        $cfgHexSubStruc_ph                  = $cfgHexStruc_a[$idx_s]{"CRC32_DIGEST"}[0][0];
        $cfgHexSubStruc_ph->{"CONTENT"}     = $crcRaw;
        $cfgHexSubStruc_ph->{"CONTENT_HEX"} = $crc2;
      }
    }

    # give crc32 value to formal parameter
    $$crcRaw_ps = $crcRaw;

    # add crc32 as last element of the hex sequence
    $hexStr_s .= $crc2;

  } ## end if ( !$bEmpty_s )

  #####################################################################################################################
  # create hexfile content from hex string
  #####################################################################################################################
  if ( $hexStr_s ne "" )
  {
    $hexDataAdrChk_s = AddAdressAndChksumInfo( $startAdr_s, $hexStr_s );
    $CfgHex_s = $hexExtLinAdrRec_s . "\n" . $hexDataAdrChk_s . "\n" . $hexEOFRec_s;
  }
  else
  {
    $CfgHex_s = $hexExtLinAdrRec_s . "\n" . $hexEOFRec_s;
  }
  $CfgHex_s .= "\n";

  return $CfgHex_s;
} ## end sub GenerateCfgHex

#---------------------------------------------------------------------------------------------------
# CreateExtLinAdrRecString
#
# Computes the extended linear adress of the generated data records.
# In internal flash it's
#     :020000048001FA
#---------------------------------------------------------------------------------------------------
sub CreateExtLinAdrRecString
{

  # formal parameters
  my $startGenHexAdress_s = $_[0];

  # local parameters
  my $resHex_s;           # contains the computed result
  my $numberOfBytes_s;    # contains the number of bytes of this record
  my $recordType_s;       # contains the record type of this record
  my $blockAdr_s;         # contains the significant prefix of start adress
                          # of the gen. hex file (0x8080xxxx or 0x8001xxxx)
  my $checksum_s;         # contains the resulting checksum of the generated record
  my $offset_s;           # contains the adress offset data
  my $temp;

  $numberOfBytes_s = 0x02;      # the pure data has length 2 Bytes (=len($blockAdr_s))
  $recordType_s    = 0x04;      # '0x04' is record type 'adress'
  $offset_s        = 0x0000;    # adress offset is always '0x0000' for record type 'adress'

  #    printf ("startGenHexAdress_s: %x\n", $startGenHexAdress_s);
  $temp = ( $startGenHexAdress_s & 0xFFFF0000 );

  #    printf ("temp: %x\n", $temp);
  $blockAdr_s = ( $startGenHexAdress_s & 0xFFFF0000 ) >> 16;

  #    printf ("blockAdr_s: %x\n", $blockAdr_s);
  $checksum_s =
    $numberOfBytes_s + $recordType_s + ( 0x00FF & $blockAdr_s ) + ( ( 0xFF00 & $blockAdr_s ) >> 8 );
  $checksum_s = ( ~($checksum_s) + 1 ) & 0x00FF;
  $resHex_s = sprintf( ":%02X%04X%02X%04X%02X", $numberOfBytes_s, $offset_s, $recordType_s, $blockAdr_s, $checksum_s );
  return ($resHex_s);
} ## end sub CreateExtLinAdrRecString

#----------------------------------------------------------------------------------------------------------------------
# AddAdressAndChksumInfo: Takes a hex sequence as input and adds adress and checksum data to each line;
# For example:
#          1A1F0000001E0800031E0100020060C3 is converted to
# :10C300001A1F0000001E0800031E0100020060C387
# where :       -> start character
#       10      -> length of the sequence (0x10 bytes)
#       C300    -> offset
#       00      -> record type data
#       1A...C3 -> the real hex sequence
#       87      -> the checksum
#----------------------------------------------------------------------------------------------------------------------
sub AddAdressAndChksumInfo
{

  # formal parameters
  my $startAdr_s      = $_[0];    # start base adress of the gen. hex file
  my $hexStrToCompute = $_[1];    # input hex string

  # local parameters
  my $partHexStr_s;               # loop variable through the 16 byte portions of the
                                  # input hex string
  my $partHexStr2_s;              # temporary storage of $partHexStr_s
  my @partHexStr_a;               # array containing each byte of the actual 16 byte portion
  my $resHex_s;                   # resulting hex string enriched with prefixes and postfixes
  my $numberOfBytes_s;            # byte counter (for the prefix data)
  my $recordType_s;               # contains the record type of each computed (always '0x00')
  my $num_s;                      # loop variable through each entry of @partHexStr_a
  my $checksum_s;                 # variable containing the computed checksum of each record

  while ( $hexStrToCompute =~ /(\w{1,32})/gs )
  {
    $partHexStr_s = $1;

    $numberOfBytes_s = 0x00;
    $recordType_s    = 0x00;            # '0x00' is record type 'data'
    $partHexStr2_s   = $partHexStr_s;
    $partHexStr2_s =~ s/(\w{2})/$1 /gs;
    @partHexStr_a = split / /, $partHexStr2_s;

    $checksum_s = $recordType_s + ( 0x00FF & $startAdr_s ) + ( ( 0xFF00 & $startAdr_s ) >> 8 );
    foreach $num_s (@partHexStr_a)
    {
      $numberOfBytes_s++;
      $checksum_s += hex($num_s);
    }
    $checksum_s += $numberOfBytes_s;
    $checksum_s = ( ~($checksum_s) + 1 ) & 0x00FF;
    $resHex_s .=
      sprintf( ":%02X%04X%02X%-s%02X\n", $numberOfBytes_s, $startAdr_s, $recordType_s, $partHexStr_s, $checksum_s );
    $startAdr_s += 0x10;
  } ## end while ( $hexStrToCompute ...)
  $resHex_s =~ s/\n$//sg;
  return ($resHex_s);
} ## end sub AddAdressAndChksumInfo

#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates the content of the report file.
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReport
{

  # formal parameters
  my $tplFile = $_[0];

  # local parmaters
  my $outFile_s;
  my $generalConfig_s;
  my $hsmConfig_s;
  my $memlayConfig_s;
  my $cryptoObjConfig_s = "";

  my $xMemlay_pa;
  my $usage_pa;
  my $xHash_ph;
  my $cfgHexSubStruc_ph;
  my $idxUsage_s;
  my $xAssocCryptObjs_a;

  my $xCfg_ph;
  my $xComp_s;
  my $idx_s;
  my $key_s;
  my $cfgHexSubStruc_pa;
  my $cfgHexSubSubStruc_ph;
  my @cfgHexStruc_a    = ();
  my @cfgHexSubStruc_a = ();

  my $xCryptObjs_ph;
  my $xMisc_ph;
  my @xCryptObjs_a = ();
  my $idxCryptObj_s;
  my $xPreDefObj_s;
  my $xObjTypeInt_s;
  my $xObjectPropNr_s;
  my $xType_s;
  my $xUserDefId_s;
  my $usageObjConfig_s;

  my @xUsages_a;
  my $xUsage_ph;
  my @xUsage_a;
  my $xUsageShortName_s;

  my $xPubKeyName_s;
  my $xSymKeyName_s;
  my $xExponent_s;
  my $xModulus_s;
  my $xModulusSample_s;
  my $xModulusLength_s;
  my $xCert_s;
  my $xCertSample_s;
  my $xCertLength_s;
  my $xContent_s;
  my $xHolderRef_s;

  my $ObjName_s;
  my $ObjShortName_s;
  my $ObjectType_s;
  my $UserDefNum_s;
  my $xPreDefObjNm_s;

  my $xMode_s;
  my $xKeyCheck_s;
  my $xReadBack_s;
  my $xMaster_s;
  my $xPAVChoice_s;
  my $xPAVString_s;
  my $xTestString_s;
  my $xAESTestStr_s;
  my $xInitString_s;
  my $xSecDataTestStr_s;
  my $xSecDataInitStr_s;
  my $xSecDataLength_s;
  my $GenericFlags;
  my $HSMResetSup_s    = "";
  my $SHESup_s         = "";
  my $SwithOverEn_s    = "";
  my $SerialState_s    = "";
  my $MaxTimeFlsProg_s = "";
  my $RTTDBlockSize_s  = "";
  my $RTTDDEbCounter_s = "";
  my $RTTDDebTime_s    = "";
  my $RTTDOn_s         = "";
  my $GenericFlags_s   = "";
  my $RTTDValues_s     = "";

  open( TEMPLATE, '<', $tplFile ) or conf_process::Exit("ERROR: Could not open $tplFile.");
  {

    # Read entire file at once
    local $/;
    $outFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  my $generalConfigTpl_s = << "GENERALCONFIGTPL";
     Build type:              %s
     CPU type:                %s
     CPU subtype:             %s
     HSM configured:          %s
GENERALCONFIGTPL

  my $hsmConfigTpl_s = << "HSMCONFIGTPL";
     HSM frequency:           %s   [%s, %s]
HSMCONFIGTPL

  my $memlayConfigTpl_s = << "MEMLAYCONFIGTPL";
     %-12s   [0x%08X, 0x%08X]
MEMLAYCONFIGTPL

  my $CryptoGeneralTpl_s = << "CRYPTOGENERALCONFIGTPL";

     HSM Core Reset Support:   %s
     SHE Support:              %s
     Switch-Over enabled:      %s
     Emulate Serial State:     %s
     Max. Flash Prog. duration %s

CRYPTOGENERALCONFIGTPL

  my $RTTDTpl_s = << "RTTDCONFIGTPL";
     RTTD Settings :
       RTTD Supported:         %s
       Block Size:             %d
       Debounce Counter:       %d
       Debounce Time:          %d

RTTDCONFIGTPL

  my $UsageTpl_s = << "USAGETPL";
     %-28s --> %-s
USAGETPL

  $generalConfig_s =
    sprintf( $generalConfigTpl_s, $xBuildTypeStr_s, $xMachineType_s, $xMachineSubType_s, $xBool_h{$xHsmExists_s} );

  $hsmConfig_s = "";
  if ( $xBuildType_s == ECUSECUASW )
  {

    if ($xHsmExists_s)
    {
      $hsmConfig_s = sprintf( $hsmConfigTpl_s,
        $cfgData_h{HSM_FREQUENCY}{VALUE},
        $cfgData_h{HSM_FREQUENCY}{LONGNAME},
        $cfgData_h{HSM_FREQUENCY}{SHORTNAME} );
    }

    #Get general flags and RTTD entries
    for $xMisc_ph ( @{ $cfgData_h{MISC} } )
    {
      $xComp_s = $$xMisc_ph{LOCATION};
      if ( $xComp_s eq "HSM" )
      {
        $HSMResetSup_s    = "False";
        $SHESup_s         = "False";
        $SwithOverEn_s    = "False";
        $MaxTimeFlsProg_s = "No Time Limit Set. This is not a good security practice";
        $RTTDBlockSize_s  = 0;
        $RTTDDEbCounter_s = 0;
        $RTTDDebTime_s    = 0;
        $RTTDOn_s         = 0;

        $GenericFlags = $$xMisc_ph{FLAGS};

        if ( $GenericFlags & 0x02 )
        {
          $RTTDOn_s = "True";
        }

        if ( $GenericFlags & 0x04 )
        {
          $HSMResetSup_s = "True";
        }

        if ( $GenericFlags & 0x08 )
        {
          $SHESup_s = "True";
        }

        if ( $GenericFlags & 0x10 )
        {
          $SwithOverEn_s = "True";
        }

        my $RTTD_ph = $$xMisc_ph{RTTD};

        $RTTDBlockSize_s  = $RTTD_ph->{rba_EcuSecu_rttd_Blocksize};
        $RTTDDEbCounter_s = $RTTD_ph->{rba_EcuSecu_rttd_Debounce};
        $RTTDDebTime_s    = $RTTD_ph->{rba_EcuSecu_rttd_Delay};

        if ( $$xMisc_ph{RAMOSWAIT} )
        {
          $MaxTimeFlsProg_s = $$xMisc_ph{RAMOSWAIT} . " Minutes";
        }
      } ## end if ( $xComp_s eq "HSM"...)
      elsif ( $xComp_s eq "ECUSECUSRV" )
      {
        $GenericFlags = $$xMisc_ph{FLAGS};

        $SerialState_s = "False";

        if ( $GenericFlags & 0x02 )
        {
          $SerialState_s = "True";
        }
      }
    } ## end for $xMisc_ph ( @{ $cfgData_h...})
  } ## end if ( $xBuildType_s == ...)

  if ( $xBuildType_s == ECUSECUASW )
  {
    $GenericFlags_s =
      sprintf( $CryptoGeneralTpl_s, $HSMResetSup_s, $SHESup_s, $SwithOverEn_s, $SerialState_s, $MaxTimeFlsProg_s );
    $RTTDValues_s = sprintf( $RTTDTpl_s, $RTTDOn_s, $RTTDBlockSize_s, $RTTDDEbCounter_s, $RTTDDebTime_s );
  }

  $outFile_s =~ s/<\/GENERAL\/>/$generalConfig_s$hsmConfig_s$GenericFlags_s$RTTDValues_s/ig;

  $memlayConfig_s = "";
  if ( $xBuildType_s == ECUSECUASW )
  {
    if ( ( exists( $xEcuSecuConf_h{$xMachineType_s} ) )
      && ( exists( $xEcuSecuConf_h{$xMachineType_s}{MEMLAY} ) ) )
    {
      $xMemlay_pa = $xEcuSecuConf_h{$xMachineType_s}{MEMLAY};

      #        conf_process::Log("xMemlay_pa: $xMemlay_pa");
      for $xHash_ph ( @{$xMemlay_pa} )
      {
        $memlayConfig_s .=
          sprintf( $memlayConfigTpl_s, $xHash_ph->{"ID"}, $xHash_ph->{"START_ADR"}, $xHash_ph->{"END_ADR"} );
      }
    }
  }

  # Handle memlay objects
  if ( $memlayConfig_s eq "" )
  {
    $memlayConfig_s = "[none]";
  }
  $outFile_s =~ s/<\/MEMLAY\/>/$memlayConfig_s/ig;

  # Handle usage objects
  $usageObjConfig_s = "";
  if ( $xBuildType_s == ECUSECUASW )
  {
      for $xCryptObjs_ph ( @{ $cfgData_h{USAGES} } )
      {
        @xUsages_a = @{ $$xCryptObjs_ph{ELEMS} };
        for $idxUsage_s ( 0 .. $#xUsages_a )
		{
            conf_process::Log( "idxUsage_s: $idxUsage_s\n" );
            @xUsage_a = %{$xUsages_a[$idxUsage_s]};
            $xUsageShortName_s = $xUsage_a[0];
            conf_process::Log( "xUsageShortName_s: $xUsageShortName_s\n" );

            my $idxAssocCryptObj_s;
            my @xAssocCryptObjs_a;
            my $xAssocCryptObjPreDefId_s;
			@xAssocCryptObjs_a = @{ $xUsage_a[1] };
			for $idxAssocCryptObj_s ( 0 .. $#xAssocCryptObjs_a )
			{
                conf_process::Log( " idxAssocCryptObj_s: $idxAssocCryptObj_s\n" );
				if ($idxAssocCryptObj_s > 0)
				{
					$xUsageShortName_s = "";
				}
				$xAssocCryptObjPreDefId_s = $xAssocCryptObjs_a[$idxAssocCryptObj_s]->{"preDefID"};
				$usageObjConfig_s .= sprintf($UsageTpl_s, $xUsageShortName_s,  $xAssocCryptObjPreDefId_s);
			}
        }
      }
  }
  # Handle memlay objects
  if ( $usageObjConfig_s eq "" )
  {
    $usageObjConfig_s = "[none]";
  }
  $outFile_s =~ s/<\/USAGES\/>/$usageObjConfig_s/ig;



  # Handle cryptographic objects
  my $cryptoObjTpl_s = << "CRYPTOOBJ";

  ********
     Object Name:           %s
     Object Short Name:     %s
     Object Type:           %s
     Predefined Object Id:  %s
     Predef Object Number:  %d
     User Defined Id:       %d
     Internal Object Type:  %d (%s)
     --------
CRYPTOOBJ

  my $cryptoObj_M17PUB_Tpl_s = << "CRYPTOOBJ_M17PUB";
        Exponent:           %d
        Modulus:            %s
        Modulus Size:       %d
CRYPTOOBJ_M17PUB

  my $cryptoObj_M17SYM_Tpl_s = << "CRYPTOOBJ_M17SYM";
        Exponent:           %d
        Modulus:            %s
        Modulus Length:     %d
CRYPTOOBJ_M17SYM

  my $cryptoObj_OBJTID_Tpl_s = << "CRYPTOOBJ_OBJTID";
        Dotted:            %s
CRYPTOOBJ_OBJTID

  my $cryptoObj_CERTIF_Tpl_s = << "CRYPTOOBJ_CERTIF";
        Holder Reference:   %s
        Certificate:        %s
        Certificate Length: %d
CRYPTOOBJ_CERTIF

  my $cryptoObj_RSA_Tpl_s = << "CRYPTOOBJ_RSAKEY";
        Exponent:           %s
        Modulus:            %s
        Modulus Size:       %d
CRYPTOOBJ_RSAKEY

  my $cryptoObj_AES_Tpl_s = << "CRYPTOOBJ_AESKEY";
        AES Mode:           %s
        Key Check Policy:   %s
        Read Back Policy:   %s
        Key Update Policy:  %s
        PAV Choice:         %s
        PAV String:         %s
        Test String:        %s
CRYPTOOBJ_AESKEY

  my $cryptoObj_SecData_Tpl_s = << "CRYPTOOBJ_SECDATA";
        Length:             %d
        PAV Choice:         %s
        PAV String:         %s
        Init String:        %s
        Test String:        %s
CRYPTOOBJ_SECDATA

  #certificateHolderReference
  #     -------

  for $xCryptObjs_ph ( @{ $cfgData_h{CRYPTOBJS} } )
  {
    $xComp_s      = $$xCryptObjs_ph{LOCATION};
    @xCryptObjs_a = @{ $$xCryptObjs_ph{ELEMS} };
    for $idxCryptObj_s ( 0 .. $#xCryptObjs_a )
    {
      $xPreDefObjNm_s = $xCryptObjs_a[$idxCryptObj_s]{CRYPTOBJS}{rba_EcuSecu_PreDefObjID};
      $xObjTypeInt_s  = $xCryptObjs_a[$idxCryptObj_s]{CRYPTOBJS}{rba_EcuSecu_ObjectTypeId};
      $ObjName_s      = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Name};
      $ObjShortName_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_KEY};
      $ObjectType_s   = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Type};
      $xPreDefObj_s   = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_PreDefObj};
      $UserDefNum_s   = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_IdNum};
      $xType_s        = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{type};

      $cryptoObjConfig_s .= sprintf( $cryptoObjTpl_s,
        $ObjName_s,      $ObjShortName_s, $ObjectType_s,  $xPreDefObj_s,
        $xPreDefObjNm_s, $UserDefNum_s,   $xObjTypeInt_s, $xType_s );

      if ( $xType_s eq "M17PUB" )
      {
        $xObjectPropNr_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
        $xExponent_s     = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Exponent};
        $xModulus_s      = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Modulus};

        $xModulusLength_s =
          GetHexSeqByteFromPropStruc( $cfgHexStruc_h{$xComp_s}, "PROP_M17PUB_MODULUS", $xObjectPropNr_s, \$xModulus_s );
        $xModulusSample_s = substr( $xModulus_s, 0, 8 ) . " ... " . substr( $xModulus_s, -8 );

        $cryptoObjConfig_s .= sprintf( $cryptoObj_M17PUB_Tpl_s, $xExponent_s, $xModulusSample_s, $xModulusLength_s );
      }
      elsif ( $xType_s eq "M17SYM" )
      {
        $xObjectPropNr_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
        $xExponent_s     = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Exponent};
        $xModulus_s      = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Modulus};

        $xModulusSample_s = substr( $xModulus_s, 0, 12 ) . ".." . substr( $xModulus_s, -12 );
        $xModulusLength_s =
          GetHexSeqByteFromPropStruc( $cfgHexStruc_h{$xComp_s}, "PROP_M17SYM_MODULUS", $xObjectPropNr_s );

        $cryptoObjConfig_s .= sprintf( $cryptoObj_M17SYM_Tpl_s, $xExponent_s, $xModulusSample_s, $xModulusLength_s );
      }
      elsif ( $xType_s eq "OBJTID" )
      {
        $xObjectPropNr_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
        $xContent_s      = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_OID_Dotted};

        if ( $xContent_s =~ /1\.4\.0$/ )
        {
          $xContent_s .= " " . "(Common)";
        }
        elsif ( $xContent_s =~ /1\.7\.0\.0$/ )
        {
          $xContent_s .= " " . "(Dummy)";
        }
        $cryptoObjConfig_s .= sprintf( $cryptoObj_OBJTID_Tpl_s, $xContent_s, );
      }
      elsif ( $xType_s eq "CERTIF" )
      {
        $xObjectPropNr_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
        $xHolderRef_s    = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Certificate_Subject};
        $xCertLength_s =
          GetHexSeqByteFromPropStruc( $cfgHexStruc_h{$xComp_s}, "PROP_CERTIF_CERT", $xObjectPropNr_s, \$xCert_s );
        $xCertSample_s = substr( $xCert_s, 0, 12 ) . " ... " . substr( $xCert_s, -12 );

        $cryptoObjConfig_s .= sprintf( $cryptoObj_CERTIF_Tpl_s, $xHolderRef_s, $xCertSample_s, $xCertLength_s );
      }
      elsif ( $xType_s eq "RSAKEY" )
      {
        $xObjectPropNr_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
        $xExponent_s     = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Exponent};
        $xModulus_s      = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_Modulus};

        $xModulusSample_s = substr( $xModulus_s, 0, 12 ) . ".." . substr( $xModulus_s, -12 );
        $xModulusLength_s = GetHexSeqByteFromPropStruc( $cfgHexStruc_h{$xComp_s}, "PROP_RSAKEY_KEY", $xObjectPropNr_s );

        $cryptoObjConfig_s .= sprintf( $cryptoObj_RSA_Tpl_s, $xExponent_s, $xModulusSample_s, $xModulusLength_s );
      }
      elsif ( $xType_s eq "AESKEY" )
      {
        $xMode_s       = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_AES_AlgoIdent};
        $xKeyCheck_s   = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_AES_CheckMode};
        $xReadBack_s   = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_AES_EncrKey};
        $xMaster_s     = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_AES_MasterKey};
        $xPAVChoice_s  = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_PavChoice};
        $xPAVString_s  = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_PavString};
        $xTestString_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_AES_TestString};

        # Map internal type to human readable string
        my %Mode_h = (
          RBA_CRYOBJ_AES_ECB_128_E  => "Electronic Code Book (ECB)",
          RBA_CRYOBJ_AES_CBC_128_E  => "Cipher Block Chaining (CBC)",
          RBA_CRYOBJ_AES_OFB_128_E  => "Output Feedback Mode (OFB)",
          RBA_CRYOBJ_AES_CFB_128_E  => "Cipher Feedback Mode (CFB)",
          RBA_CRYOBJ_AES_CTR_128_E  => "Counter Mode (CTR)",
          RBA_CRYOBJ_AES_XTS_128_E  => "XEX-based tweaked-codebook mode with ciphertext stealing (XTS)",
          RBA_CRYOBJ_AES_CMAC_128_E => "Cipher-based MAC (CMAC)",
          RBA_CRYOBJ_AES_GCM_128_E  => "Galois/Counter Mode (GCM)"
        );

        $xMode_s = $Mode_h{$xMode_s};

        # Map internal type to human readable string
        my %KeyCheck_h = (
          rba_CryObj_AESKey_Allowed_e   => "rba_CoSecu_CheckKey() function call supported!!!",
          rba_CryObj_AESKey_Forbidden_e => "rba_CoSecu_CheckKey() function call not supported!!!",
        );

        $xKeyCheck_s = $KeyCheck_h{$xKeyCheck_s};

        # Map internal type to human readable string
        my %PAVChoice_h = (
          rba_CryObj_PAV_Relevant_e => "PAV relevant : Inform Project Offline",
          rba_CryObj_PAV_Ignore_e   => "Ignored by PAV",
        );

        $xPAVChoice_s = $PAVChoice_h{$xPAVChoice_s};

        if ( defined $xTestString_s )
        {
          $xAESTestStr_s = substr( $xTestString_s, 0, 12 ) . ".." . substr( $xTestString_s, -12 );
        }
        else
        {
          $xAESTestStr_s = "No Test Values Configured!!!!";
        }

        if ( $xReadBack_s eq "rba_CryObj_AESKey_None_e" )
        {
          $xReadBack_s = "Read Back Not Allowed for this AES Key!!!";
        }
        else
        {
          $xReadBack_s = "Key used for rba_CoSecu_EncryptKey(): " . $xReadBack_s;
        }

        if ( $xMaster_s eq "rba_CryObj_AESKey_Master_e" )
        {
          $xMaster_s = "I am the Master Key!!!";
        }
        elsif ( $xMaster_s eq "rba_CryObj_AESKey_SafeKey_e" )
        {
          $xMaster_s = "Safe Key :Cannot be updated using rba_CoSecu_UpdateKey()!!!";
        }
        elsif ( $xMaster_s eq "rba_CryObj_AESKey_UnsafeKey_e" )
        {
          $xMaster_s = "UnSafe Key : Can be updated using rba_CoSecu_UpdateKey()!!!";
        }
        else
        {
          $xMaster_s = "Slave Key: My Master is :" . $xMaster_s;
        }

        $cryptoObjConfig_s .= sprintf( $cryptoObj_AES_Tpl_s,
          $xMode_s, $xKeyCheck_s, $xReadBack_s, $xMaster_s, $xPAVChoice_s, $xPAVString_s, $xAESTestStr_s );
      } ## end elsif ( $xType_s eq "AESKEY"...)
      elsif ( $xType_s eq "SECDAT" )
      {
        $xObjectPropNr_s  = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_ObjectPropNr};
        $xPAVChoice_s     = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_SecData_PavChoice};
        $xPAVString_s     = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_SecData_PavString};
        $xTestString_s    = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_SecData_TestString};
        $xInitString_s    = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_SecData_ValuesInit};
        $xSecDataLength_s = $xCryptObjs_a[$idxCryptObj_s]{PROPERTIES}{rba_EcuSecu_SecData_len};

        # Map internal type to human readable string
        my %PAVChoice_h = (
          "rba_CryObj_PAV_Relevant_e" => "PAV relevant : Inform Project Offline",
          "rba_CryObj_PAV_Ignore_e"   => "Ignored by PAV",
        );

        $xPAVChoice_s = $PAVChoice_h{$xPAVChoice_s};

        if ( defined $xTestString_s )
        {
          $xSecDataTestStr_s = substr( $xTestString_s, 0, 12 ) . ".." . substr( $xTestString_s, -12 );
        }
        else
        {
          $xSecDataTestStr_s = "No test values configured !!!";
        }

        if ( defined $xInitString_s )
        {
          $xSecDataInitStr_s = substr( $xInitString_s, 0, 12 ) . ".." . substr( $xInitString_s, -12 );
        }
        else
        {
          $xSecDataInitStr_s = "No initial values configured!!!!";
        }

        $cryptoObjConfig_s .= sprintf( $cryptoObj_SecData_Tpl_s,
          $xSecDataLength_s, $xPAVChoice_s, $xPAVString_s, $xSecDataInitStr_s, $xSecDataTestStr_s );
      } ## end elsif ( $xType_s eq "SECDAT"...)

      #$cryptoObjConfig_s .= ( " " x 4 ) . ( "-" x 5 ) . ("\n");

      #        }
    } ## end for $idxCryptObj_s ( 0 ...)
  } ## end for $xCryptObjs_ph ( @{...})

  if ( $cryptoObjConfig_s eq "" )
  {
    $cryptoObjConfig_s = "[none]";
  }

  $outFile_s =~ s/<\/CRYPTOBJ\/>/$cryptoObjConfig_s/ig;

  return $outFile_s;
} ## end sub GenerateReport

#----------------------------------------------------------------------------------------------------------------------
# GenerateSrcHex: Generates the content of a generated hex file. If $xEmpty_s is set an empty hexfile with start and end
# record is created.
#----------------------------------------------------------------------------------------------------------------------
sub GenerateSrcHex
{

  # formal parameters
  my $tplFile_s = $_[0];
  my $xEmpty_s  = $_[1];

  # local parameters
  my $outFile_s;
  my $hexEOFRec_s;

  open( TEMPLATE, '<', $tplFile_s ) or conf_process::Exit("ERROR: Could not open $tplFile_s.");
  {

    # Read entire file at once
    local $/;
    $outFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  if ($xEmpty_s)
  {
    $outFile_s =~ s/([:]02000004[\w]+?)\n(.*)\n([:]00000001FF)/$1\n$3/s;
  }

  return $outFile_s;
} ## end sub GenerateSrcHex

#----------------------------------------------------------------------------------------------------------------------
# GenerateHeader: Generates the content of the generated header file.
#----------------------------------------------------------------------------------------------------------------------
sub GenerateHeader
{

  # formal parameters
  my $tplFile = $_[0];

  # local parameters
  my $outFile_s;
  my %xBuildType;
  my $xEcuSecuConfigStartAddress_s = 0;
  my $xEcuSecuConfigHsmCrc32_s     = "";
  my $xEcuSecuConfigSrvCrc32_s     = "";

  open( TEMPLATE, '<', $tplFile ) or conf_process::Exit("ERROR: Could not open $tplFile.");
  {

    # Read entire file at once
    local $/;
    $outFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  #  $outFile_s =~ /[\/][\/] swb environments  \n # comment of swb section
  #                 #define (\w+) (\w+)\n
  #                 #define (\w+) (\w+)\n
  #                 #define (\w+) (\w+)\n
  #                /gx;

  # get the macro names and the values of the swb environments
  $outFile_s =~ /[\/]{2}[\s]swb[\s]environments\n
                 [#]define\s+(\w+)\s+(\w+)\n
                 [#]define\s+(\w+)\s+(\w+)\n
                 [#]define\s+(\w+)\s+(\w+)\n
                /gx;

  # create a hash of the type
  #
  #    0 => macro name of swb ECUSECUASW
  #    1 => macro name of swb ECUSECUSRV
  #    2 => macro name of swb HSM
  #
  %xBuildType = ( $2, $1, $4, $3, $6, $5 );

  # replace SWB_ENV with the right macro name
  $outFile_s =~ s/<\/SWB_ENV\/>/$xBuildType{$xBuildType_s}/ig;

  for my $xCfg_ph ( @{ $xEcuSecuConf_h{$xMachineType_s}{CFGHEX} } )
  {
    my $startAdressCfgHex_s = $xCfg_ph->{START_ADR};
    my $xComp_s             = $xCfg_ph->{COMP};

    # Generate the EcuSecuSrv configuration start address for HSM and EcuSecuSrv build
    if ( ( $xComp_s eq "ECUSECUSRV" ) and ( $xBuildType_s != ECUSECUASW ) )
    {
      $xEcuSecuConfigStartAddress_s = $startAdressCfgHex_s;
      $xEcuSecuConfigStartAddress_s = sprintf( "0x%08x", $xEcuSecuConfigStartAddress_s );
    }

    #
    my $xMisc_ph;
    if ( $xBuildType_s == ECUSECUASW )
    {
      for $xMisc_ph ( @{ $cfgData_h{MISC} } )
      {
        if ( ( $$xMisc_ph{LOCATION} eq "ECUSECUSRV" ) && ( $$xMisc_ph{CRC32DIGEST} != 0x00000000 ) )
        {
          $xEcuSecuConfigSrvCrc32_s = sprintf( "0x%08X", $$xMisc_ph{CRC32DIGEST} );
        }
        elsif ( ( $$xMisc_ph{LOCATION} eq "HSM" ) && ( $$xMisc_ph{CRC32DIGEST} != 0x00000000 ) )
        {
          $xEcuSecuConfigHsmCrc32_s = sprintf( "0x%08X", $$xMisc_ph{CRC32DIGEST} );
        }
      }
    }
  } ## end for my $xCfg_ph ( @{ $xEcuSecuConf_h...})

  #If a non zero value is obtained for the EcuSecuSrv configuration start address
  if ($xEcuSecuConfigStartAddress_s)
  {

    # EcuSecuSrv configuration start address
    $outFile_s =~ s/<\/ECUSECUCONFIG_STARTADDR\/>/#define __ECUSECUSRV0_CONFIG_START $xEcuSecuConfigStartAddress_s/;
  }
  else
  {
    $outFile_s =~ s/<\/ECUSECUCONFIG_STARTADDR\/>//;
  }

  if ($xEcuSecuConfigHsmCrc32_s)
  {

    # HSM configuration crc32 digest
    $outFile_s =~ s/<\/ECUSECUCONFIG_HSMCRC32\/>/#define RBA_ECUSECU_CFG_HSM_CRC32 $xEcuSecuConfigHsmCrc32_s/;
  }
  else
  {
    # HSM configuration crc32 digest
    $outFile_s =~ s/<\/ECUSECUCONFIG_HSMCRC32\/>//;
  }

  if ($xEcuSecuConfigSrvCrc32_s)
  {
    # EcuSecuSrv
    $outFile_s =~ s/<\/ECUSECUCONFIG_SRVCRC32\/>/#define RBA_ECUSECU_CFG_SRV_CRC32 $xEcuSecuConfigSrvCrc32_s/;
  }
  else
  {
    $outFile_s =~ s/<\/ECUSECUCONFIG_SRVCRC32\/>//;
  }

  return $outFile_s;
} ## end sub GenerateHeader

#----------------------------------------------------------------------------------------------------------------------
# CreateCfgHexString: Iterates the the configuration structure of %cfgHexStruc_h and generates a hex string;
# This hex string is part of the hexfile to be generated
#----------------------------------------------------------------------------------------------------------------------
sub CreateCfgHexString
{

  # formal parameters
  my $cfgHexStruc_pa = $_[0];

  # local parameters
  my @cfgHexStruc_a = @{$cfgHexStruc_pa};
  my $hexStr_s;    # output hex string
  my $idx_s;
  my $tmpCfgHash_ph;
  my $cfgHexSubStruc_ph;
  my $stFlag_ph;
  my $key_s;
  my @cfgHexSubStruc_a;
  my $cfgHexSubStruc_pa;
  my $cfgHexSubSubStruc_ph;

  if ( $xBuildType_s == ECUSECUSRV )
  {
    $hexStr_s = "00000000";
  }
  elsif ( $xBuildType_s == HSM )
  {
    $hexStr_s = "00000000";
  }
  elsif ( $#cfgHexStruc_a == -1 )
  {
    $hexStr_s = "";
  }
  else
  {
    $hexStr_s = "00000000";
    for $idx_s ( 0 .. $#cfgHexStruc_a )
    {

      # Avoid looping single element objects
      if ( exists $cfgHexStruc_a[$idx_s]{"NUM"} )
      {
        $tmpCfgHash_ph = $cfgHexStruc_a[$idx_s]{"NUM"};
        $hexStr_s      = $tmpCfgHash_ph->{"CONTENT_HEX"};
      }
      elsif ( $cfgHexStruc_a[$idx_s]{"STFLAGS"} )
      {
        for $stFlag_ph ( @{ $cfgHexStruc_a[$idx_s]{"STFLAGS"} } )
        {
          $hexStr_s .= $stFlag_ph->{CONTENT_HEX};
        }
      }
      elsif ( $cfgHexStruc_a[$idx_s]{"RAMOSWAIT"} )
      {
        $tmpCfgHash_ph = $cfgHexStruc_a[$idx_s]{"RAMOSWAIT"};
        $hexStr_s .= $tmpCfgHash_ph->{CONTENT_HEX};
      }
      elsif ( exists $cfgHexStruc_a[$idx_s]{"CRC32_DIGEST"} )
      {
        # noop
        # the computation of the crc32 digest will done at a later moment
        # (in function GenerateCfgHex)
      }
      else
      {
        $cfgHexSubStruc_ph = $cfgHexStruc_a[$idx_s];
        @cfgHexSubStruc_a  = %{$cfgHexSubStruc_ph};
        $key_s             = $cfgHexSubStruc_a[0];

        for $cfgHexSubStruc_pa ( @{ $cfgHexStruc_a[$idx_s]{$key_s} } )
        {
          for $cfgHexSubSubStruc_ph ( @{$cfgHexSubStruc_pa} )
          {
            $hexStr_s .= $cfgHexSubSubStruc_ph->{CONTENT_HEX};
          }
        }
      }
    } ## end for $idx_s ( 0 .. $#cfgHexStruc_a...)

  } ## end else [ if ( $xBuildType_s == ...)]
  return $hexStr_s;
} ## end sub CreateCfgHexString

#----------------------------------------------------------------------------------------------------------------------
# ConvDec2Hex32: Converts a decimal number to hexadecimal seuquence of 32 Bit
#----------------------------------------------------------------------------------------------------------------------
sub ConvDec2Hex32
{

  # formal parameters
  my $dec_s       = $_[0];
  my $byteOrder_s = $_[1];

  # local parameters
  my $hex_s;

  #
  # pack options:
  #
  # N: An unsigned long (32-bit) in "network" (big-endian) order.
  # V: An unsigned long (32-bit) in "VAX" (little-endian) order.
  # H8: A hex string (high nybble first) with length 8 characters.
  #
  if ( $byteOrder_s eq "BIG_ENDIAN" )
  {
    $hex_s = uc( unpack( "H8", pack( "N", $dec_s ) ) );
  }
  else    # ($byteOrder_s eq "LITTLE_ENDIAN")
  {
    $hex_s = uc( unpack( "H8", pack( "V", $dec_s ) ) );
  }
  return $hex_s;
} ## end sub ConvDec2Hex32

#----------------------------------------------------------------------------------------------------------------------
# ConvDec2Hex16: Converts a decimal number to hexadecimal seuquence of 16 Bit
#----------------------------------------------------------------------------------------------------------------------
sub ConvDec2Hex16
{

  # formal parameters
  my $dec_s         = $_[0];
  my $byteOrder_s   = $_[1];    # "BIG_ENDIAN" or "LITTLE_ENDIAN"
  my $xSignedness_s = $_[2];    # "SIGNED" or "UNSIGNED"

  if ( !defined $xSignedness_s )
  {
    $xSignedness_s = "UNSIGNED";
  }

  # local parameters
  my $hex_s;

  if ( ( defined $xSignedness_s ) && ( $xSignedness_s eq "SIGNED" ) )
  {
    if ( $byteOrder_s eq "BIG_ENDIAN" )
    {
      $hex_s = uc( unpack( "H4", reverse pack( "s", $dec_s ) ) );
    }
    else    # ($byteOrder_s eq "LITTLE_ENDIAN")
    {
      $hex_s = uc( unpack( "H4", pack( "s", $dec_s ) ) );
    }
  }
  else      # "UNSIGNED"
  {
    #
    # pack options:
    #
    # n: An unsigned short (16-bit) in "network" (big-endian) order.
    # v: An unsigned short (16-bit) in "VAX" (little-endian) order.
    #
    if ( $byteOrder_s eq "BIG_ENDIAN" )
    {
      $hex_s = uc( unpack( "H4", pack( "n", $dec_s ) ) );
    }
    else    # ($byteOrder_s eq "LITTLE_ENDIAN")
    {
      $hex_s = uc( unpack( "H4", pack( "v", $dec_s ) ) );
    }
  } ## end else [ if ( ( defined $xSignedness_s...))]
  return $hex_s;
} ## end sub ConvDec2Hex16

#----------------------------------------------------------------------------------------------------------------------
# ConvDec2Hex8: Converts a decimal number to hexadecimal sequence of 8 Bit
#----------------------------------------------------------------------------------------------------------------------
sub ConvDec2Hex8
{

  # formal parameters
  my $dec_s = $_[0];

  #  my $byteOrder_s = $_[1];

  # local parameters
  my $hex_s;

  #  if ($byteOrder_s eq "BIG_ENDIAN")
  #  {
  $hex_s = uc( unpack( "H2", pack( "C", $dec_s ) ) );

  #  }
  #  else # ($byteOrder_s eq "LITTLE_ENDIAN")
  #  {
  #     $hex_s = uc(unpack("H2", pack("V", $dec_s)));
  #  }
  return $hex_s;
} ## end sub ConvDec2Hex8

#----------------------------------------------------------------------------------------------------------------------
# HexSeq2Crc32: Computes the crc32 digest of a hexadecimal sequence
#----------------------------------------------------------------------------------------------------------------------
sub HexSeq2Crc32
{
  #  my ( $input, $init_value, $polynomial ) = @_;
  my $input_s      = $_[0];
  my $initValue_s  = $_[1];
  my $polynomial_s = $_[2];

  $initValue_s  = 0          unless ( defined $initValue_s );
  $polynomial_s = 0xedb88320 unless ( defined $polynomial_s );

  my @bytes;
  my @lookupTable_a;
  my $crc_s;

  for ( my $i = 0; $i < 256; $i++ )
  {
    my $x = $i;
    for ( my $j = 0; $j < 8; $j++ )
    {
      if ( $x & 1 )
      {
        $x = ( $x >> 1 ) ^ $polynomial_s;
      }
      else
      {
        $x = $x >> 1;
      }
    }
    push @lookupTable_a, $x;
  } ## end for ( my $i = 0; $i < 256...)

  $crc_s = $initValue_s ^ 0xffffffff;
  @bytes = $input_s =~ /(..)/sg;
  foreach my $x (@bytes)
  {
    $crc_s = ( ( $crc_s >> 8 ) & 0xffffff ) ^ $lookupTable_a[ ( $crc_s ^ hex($x) ) & 0xff ];
  }

  $crc_s = $crc_s ^ 0xffffffff;

  return $crc_s;
} ## end sub HexSeq2Crc32

#----------------------------------------------------------------------------------------------------------------------
# GenerateLinkerInc: Generate linker command file for arm compiler with flash 0 start adress
#----------------------------------------------------------------------------------------------------------------------
sub GenerateLinkerInc
{
  my $MachFam_s    = $_[0];
  my $MachTyp_s    = $_[1];
  my $MachSubTyp_s = $_[2];
  my $DirSources_s = $_[3];

  my $FilenameLd_s   = "variant_specifics.ld";
  my $GeneratedLD_s  = $DirSources_s . $FilenameLd_s;
  my $GenLdContent_s = "";
  my $Flash0_s       = "";

  # Set variant specific definitions only for IFX linker file
  if ( $MachFam_s eq 'MCU_RB_IFX_UC1' )
  {

    #print "Generate ". $FilenameLd_s."\n";
    conf_process::Log( "Generate " . $FilenameLd_s . "\n" );

    # Delete the old file
    unlink($GeneratedLD_s);

    if ( $MachTyp_s eq 'MCU_RB_IFX_UC1_DEV3' )
    {
      $Flash0_s = "0xF8002008";
    }
    elsif ( ( $MachTyp_s eq 'MCU_RB_IFX_UC1_DEV3_B' )
      or ( $MachTyp_s eq 'MCU_RB_IFX_UC1_DEV3_C' )
      or ( $MachTyp_s eq 'MCU_RB_IFX_UC1_DEV3_D' )
      or ( $MachTyp_s eq 'MCU_RB_IFX_UC1_DEV4' )
      or ( $MachTyp_s eq 'MCU_RB_IFX_UC1_DEV4_B' ) )
    {
      $Flash0_s = "0xF8001000";
    }
    else
    {
      conf_process::Exit("ERROR: unknown machine type $MachTyp_s !");
    }

    $GenLdContent_s = << "HEREDOC";
/* Variant specific definitions for IFX devices  */
/* $MachTyp_s */
FLASH0 = $Flash0_s;
HEREDOC

    # Create new file
    if ( not open( FILE, ">", $GeneratedLD_s ) )
    {
      conf_process::Exit("ERROR: cannot open $GeneratedLD_s !");
    }
    else
    {
      print FILE $GenLdContent_s;
      close FILE;
    }
  } ## end if ( $MachFam_s eq 'MCU_RB_IFX_UC1'...)
} ## end sub GenerateLinkerInc

#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{

# ToDo since BCT dos not print the path to file where the error occured it might be usefull to have the full path available here
#use File::Basename;
# return name of component file
#return basename(__FILE__)
  return __FILE__;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
  1;
}
