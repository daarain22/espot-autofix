# <BASDKey>
# **********************************************************************************************************************
#
# COPYRIGHT RESERVED, 2013 Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
# **********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:BASD$
# $Namespace_:\Comp\rba_EcuSecu$
# $Class_____:PM$
# $Name______:rba_EcuSecu_CryObj_EcucProc$
# $Variant___:AR40.3.0.2$
# $Revision__:0$
# **********************************************************************************************************************
# </BASDKey>

package rba_EcuSecu_CryObj_EcucProc;
use warnings;
use strict;
use conf_process;
use File::Compare;
use File::Copy;
use Data::Dumper;


# This flag decides if the DFlash Encryption is Active or not.
# Enabling the DFlash Encryption will increase the size of the FEE configuration. This in turn decreases the write cycles
my $DFlashEncryptionActive_s = 'FALSE';

# All information with global scope.
my %GlobHash_h;

my %CryObjTypes_h = (
  'AESKEY' => { ObjectType => 'RBA_CRYOBJ_AESKEY_E',            Id => 0, Tx => 'AES Key' },
  'CERTIF' => { ObjectType => 'RBA_CRYOBJ_CERTIFICATE_E',       Id => 1, Tx => 'Certificate' },
  'M17PUB' => { ObjectType => 'RBA_CRYOBJ_MEDC17_PUBLICKEY_E',  Id => 2, Tx => 'Legacy Public Key' },
  'M17SYM' => { ObjectType => 'RBA_CRYOBJ_MEDC17_SYMMETKEY_E',  Id => 3, Tx => 'Legacy Symmetric Key' },
  'OBJTID' => { ObjectType => 'RBA_CRYOBJ_OBJECT_IDENTIFIER_E', Id => 4, Tx => 'Object Identifier' },
  'RSAKEY' => { ObjectType => 'RBA_CRYOBJ_RSAKEY_E',            Id => 5, Tx => 'RSA Key' },
  'SECDAT' => { ObjectType => 'RBA_CRYOBJ_SECRETDATA_E',        Id => 6, Tx => 'Secret Data' },
);

my %CryObjUsagess_h = (
  RBA_CRYOBJ_CBPROGAUTH_E      => 0,
  RBA_CRYOBJ_HSMDUMP_E         => 1,
  RBA_CRYOBJ_SIGGENMEMLAY_E    => 2,
  RBA_CRYOBJ_RBPROGAUTH_E      => 3,
  RBA_CRYOBJ_SIGGENTSW_E       => 4,
  RBA_CRYOBJ_TSWPROGAUTHMDG1_E => 5,
  RBA_CRYOBJ_TSWPROGAUTHLEG_E  => 6
);

# ----------------------------------------------------- MAC table size configuration---------------------------------------
# Maximum number of blocks supported in MDG1 for MAC
my $NumofMemlaySections_s = 16;

# Size of the MAC Tag.
my $MacTagSize_s = 16;

# 1 byte to store the memlay block ID
my $MacBlockIDSize_s = 1;

# Number of MAC tags per memory section
my $NumofMacTagsPerMemSection_s = 1;

# Max CMAC table size on the DFLASH
my $MaxCMACTab_Size_s =
  ( $NumofMemlaySections_s * ( $MacTagSize_s + $MacBlockIDSize_s ) * $NumofMacTagsPerMemSection_s );

# DFlash Integrity check related
# Truncated CMAC length.
my $TruncCMACLen_s = 8;

# Truncated CMAC length + the "integrity check done"" flag.
my $TruncCMACPAVFlagLen_s = 9;

# -----------------------------------------------------Static configuration hash for all cryptographic objects ---------------------------------------
# Properties of each HSM Cryptographic Object.
# GlobalCommonID is the enum generated for the cryptographic object. This will be the PreDefined Object number. Never change them as the users might have hard coded these values in the ASW.
# Type : The type of the PreDefined Object. This information is used during the generation of the configuration hex file.
# Flags : Each bit denotes a property of the FEE block.
# Bit 0 : Internal FEE block or not. i.e. The FEE block contents are not dependent on the user configuration or usage. Set 1 for internal FEE block.
my $InternalFEE_s = 0x01;

# FEE relevant crypto objects will have FEE properties as part of the Hash.
# DataLength : The length of the data that corresponds to the PreDefined Object.
# FeeWriteCycles: pushed as FEE Configuration : Number of approximate writes to the FEE block.
# FEE length: The size of the PreDefined Object that is stored in the FEE. If the Encryption is active the stored data should be a multiple of 16.The value is calculated on the fly by ForwardToFee.
# Extra 8 byte truncated CMAC and 1 byte PAV Flag is considered.
# SecurityLevel :pushed as FEE Configuration : Number of copies of the FEE block.
# DataFeePersistentID : Never change the Persistent ID of a particular FEE relevant cryptographic object. For a new FEE relevant cryptographic object use a fresh Persistent ID. Never reuse it.

###################################################### Caution #########################################################################################################################################
#For FEE Stored blocks
#Dont ever change the existing value of DataLength and the Persistent ID. This will lead to compatibility problems if the ECU DFLASH has a older FEE layout.
# Keep the range of the GlobalCommonID and the DataFeePersistentID separate. For GlobalCommonID always less than 0x4100 and DataFeePersistentID always greater than 0x4100
########################################################################################################################################################################################################

my %ArrangeObjId_h = (

  # MEDC17 legacy Public keys Stored in PFLASH.
  'rba_CryObj_MEDC17_PublicKey_1_e' => { Type => 'M17PUB', Flags => 0, GlobalCommonID => 0x100, DataLength => 128 },
  'rba_CryObj_MEDC17_PublicKey_2_e' => { Type => 'M17PUB', Flags => 0, GlobalCommonID => 0x101, DataLength => 128 },
  'rba_CryObj_MEDC17_PublicKey_3_e' => { Type => 'M17PUB', Flags => 0, GlobalCommonID => 0x102, DataLength => 128 },
  'rba_CryObj_MEDC17_PublicKey_4_e' => { Type => 'M17PUB', Flags => 0, GlobalCommonID => 0x103, DataLength => 128 },

  # Certificates Stored in PFLASH.
  'rba_CryObj_Certificate_1_e' => { Type => 'CERTIF', Flags => 0, GlobalCommonID => 0x109 },
  'rba_CryObj_Certificate_2_e' => { Type => 'CERTIF', Flags => 0, GlobalCommonID => 0x10A },
  'rba_CryObj_Certificate_3_e' => { Type => 'CERTIF', Flags => 0, GlobalCommonID => 0x10B },
  'rba_CryObj_Certificate_4_e' => { Type => 'CERTIF', Flags => 0, GlobalCommonID => 0x10C },

  # MEDC17 legacy Symmetric keys Stored in PFLASH.
  'rba_CryObj_MEDC17_SymmKey_1_e' => { Type => 'M17SYM', Flags => 0, GlobalCommonID => 0x112, DataLength => 16 },
  'rba_CryObj_MEDC17_SymmKey_2_e' => { Type => 'M17SYM', Flags => 0, GlobalCommonID => 0x113, DataLength => 16 },
  'rba_CryObj_MEDC17_SymmKey_3_e' => { Type => 'M17SYM', Flags => 0, GlobalCommonID => 0x114, DataLength => 16 },
  'rba_CryObj_MEDC17_SymmKey_4_e' => { Type => 'M17SYM', Flags => 0, GlobalCommonID => 0x115, DataLength => 16 },

  # Object Identifiers stored in PFLASH.
  'rba_CryObj_OID_1_e' => { Type => 'OBJTID', Flags => 0, GlobalCommonID => 0x11B },
  'rba_CryObj_OID_2_e' => { Type => 'OBJTID', Flags => 0, GlobalCommonID => 0x11C },
  'rba_CryObj_OID_3_e' => { Type => 'OBJTID', Flags => 0, GlobalCommonID => 0x11D },
  'rba_CryObj_OID_4_e' => { Type => 'OBJTID', Flags => 0, GlobalCommonID => 0x11E },

  # 128 byte RSA Keys stored in PFLASH.
  'rba_CryObj_RSAKey_128_1_e' => { Type => 'RSAKEY', Flags => 0, GlobalCommonID => 0x124, DataLength => 128 },
  'rba_CryObj_RSAKey_128_2_e' => { Type => 'RSAKEY', Flags => 0, GlobalCommonID => 0x125, DataLength => 128 },
  'rba_CryObj_RSAKey_128_3_e' => { Type => 'RSAKEY', Flags => 0, GlobalCommonID => 0x126, DataLength => 128 },
  'rba_CryObj_RSAKey_128_4_e' => { Type => 'RSAKEY', Flags => 0, GlobalCommonID => 0x127, DataLength => 128 },
  'rba_CryObj_RSAKey_128_5_e' => { Type => 'RSAKEY', Flags => 0, GlobalCommonID => 0x128, DataLength => 128 },
  'rba_CryObj_RSAKey_128_6_e' => { Type => 'RSAKEY', Flags => 0, GlobalCommonID => 0x129, DataLength => 128 },

  # 256 byte RSA Keys stored in PFLASH
  'rba_CryObj_RSAKey_256_1_e' => { Type => 'RSAKEY', Flags => 0, GlobalCommonID => 0x130, DataLength => 256 },
  'rba_CryObj_RSAKey_256_2_e' => { Type => 'RSAKEY', Flags => 0, GlobalCommonID => 0x131, DataLength => 256 },
  'rba_CryObj_RSAKey_256_3_e' => { Type => 'RSAKEY', Flags => 0, GlobalCommonID => 0x132, DataLength => 256 },
  'rba_CryObj_RSAKey_256_4_e' => { Type => 'RSAKEY', Flags => 0, GlobalCommonID => 0x133, DataLength => 256 },
  'rba_CryObj_RSAKey_256_5_e' => { Type => 'RSAKEY', Flags => 0, GlobalCommonID => 0x134, DataLength => 256 },
  'rba_CryObj_RSAKey_256_6_e' => { Type => 'RSAKEY', Flags => 0, GlobalCommonID => 0x135, DataLength => 256 },

  # 256 byte secret data stored in DFLASH (FEE). Security level 1
  'rba_CryObj_SecData_256_1_1_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x13A,
    DataFeePersistentID => 0x4100,
    FeeWriteCycles      => 1,
    DataLength          => 256,
    SecurityLevel       => 1
  },
  'rba_CryObj_SecData_256_1_2_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x13B,
    DataFeePersistentID => 0x4101,
    FeeWriteCycles      => 1,
    DataLength          => 256,
    SecurityLevel       => 1
  },
  'rba_CryObj_SecData_256_1_3_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x13C,
    DataFeePersistentID => 0x4102,
    FeeWriteCycles      => 1,
    DataLength          => 256,
    SecurityLevel       => 1
  },

  # 128 byte secret data stored in DFLASH (FEE). Security level 1
  'rba_CryObj_SecData_128_1_1_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x142,
    DataFeePersistentID => 0x4108,
    FeeWriteCycles      => 1,
    DataLength          => 128,
    SecurityLevel       => 1
  },
  'rba_CryObj_SecData_128_1_2_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x143,
    DataFeePersistentID => 0x4109,
    FeeWriteCycles      => 1,
    DataLength          => 128,
    SecurityLevel       => 1
  },
  'rba_CryObj_SecData_128_1_3_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x144,
    DataFeePersistentID => 0x410A,
    FeeWriteCycles      => 1,
    DataLength          => 128,
    SecurityLevel       => 1
  },

  # 64 byte secret data stored in DFLASH (FEE). Security level 1
  'rba_CryObj_SecData_64_1_1_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x14A,
    DataFeePersistentID => 0x4110,
    FeeWriteCycles      => 1,
    DataLength          => 64,
    SecurityLevel       => 1
  },
  'rba_CryObj_SecData_64_1_2_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x14B,
    DataFeePersistentID => 0x4111,
    FeeWriteCycles      => 1,
    DataLength          => 64,
    SecurityLevel       => 1
  },
  'rba_CryObj_SecData_64_1_3_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x14C,
    DataFeePersistentID => 0x4112,
    FeeWriteCycles      => 1,
    DataLength          => 64,
    SecurityLevel       => 1
  },

  # 32 byte secret data stored in DFLASH (FEE). Security level 1
  'rba_CryObj_SecData_32_1_1_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x152,
    DataFeePersistentID => 0x411A,
    FeeWriteCycles      => 1,
    DataLength          => 32,
    SecurityLevel       => 1
  },
  'rba_CryObj_SecData_32_1_2_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x153,
    DataFeePersistentID => 0x411B,
    FeeWriteCycles      => 1,
    DataLength          => 32,
    SecurityLevel       => 1
  },
  'rba_CryObj_SecData_32_1_3_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x154,
    DataFeePersistentID => 0x411C,
    FeeWriteCycles      => 1,
    DataLength          => 32,
    SecurityLevel       => 1
  },

  # 256 byte secret data stored in DFLASH (FEE). Security level 2
  'rba_CryObj_SecData_256_2_1_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x15B,
    DataFeePersistentID => 0x4122,
    FeeWriteCycles      => 1,
    DataLength          => 256,
    SecurityLevel       => 2
  },
  'rba_CryObj_SecData_256_2_2_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x15C,
    DataFeePersistentID => 0x4123,
    FeeWriteCycles      => 1,
    DataLength          => 256,
    SecurityLevel       => 2
  },

  # 128 byte secret data stored in DFLASH (FEE). Security level 2
  'rba_CryObj_SecData_128_2_1_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x162,
    DataFeePersistentID => 0x412A,
    FeeWriteCycles      => 1,
    DataLength          => 128,
    SecurityLevel       => 2
  },
  'rba_CryObj_SecData_128_2_2_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x163,
    DataFeePersistentID => 0x412B,
    FeeWriteCycles      => 1,
    DataLength          => 128,
    SecurityLevel       => 2
  },

  # 64 byte secret data stored in DFLASH (FEE). Security level 2
  'rba_CryObj_SecData_64_2_1_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x169,
    DataFeePersistentID => 0x4131,
    FeeWriteCycles      => 1,
    DataLength          => 64,
    SecurityLevel       => 2
  },
  'rba_CryObj_SecData_64_2_2_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x16A,
    DataFeePersistentID => 0x4132,
    FeeWriteCycles      => 1,
    DataLength          => 64,
    SecurityLevel       => 2
  },

  # 32 byte secret data stored in DFLASH (FEE). Security level 2
  'rba_CryObj_SecData_32_2_1_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x170,
    DataFeePersistentID => 0x4138,
    FeeWriteCycles      => 1,
    DataLength          => 32,
    SecurityLevel       => 2
  },
  'rba_CryObj_SecData_32_2_2_e' => {
    Type                => 'SECDAT',
    Flags               => 0,
    GlobalCommonID      => 0x171,
    DataFeePersistentID => 0x4139,
    FeeWriteCycles      => 1,
    DataLength          => 32,
    SecurityLevel       => 2
  },

  # MAC Table stored in DFLASH (FEE). Security level 1
  'rba_CryObj_MAC_TABLE_e' => {
    Type                => 'MACTAB',
    Flags               => $InternalFEE_s,
    GlobalCommonID      => 0x175,
    DataFeePersistentID => 0x413F,
    FeeWriteCycles      => 0,
    DataLength          => $MaxCMACTab_Size_s,
    SecurityLevel       => 1
  },

  # 22 byte AES Key stored in DFLASH (FEE). Security level 2. 16 byte keys and 6 bytes status
  'rba_CryObj_AESKey_16_2_1_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x17A,
    DataFeePersistentID => 0x4150,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_2_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x17B,
    DataFeePersistentID => 0x4151,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_3_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x17C,
    DataFeePersistentID => 0x4152,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_4_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x17D,
    DataFeePersistentID => 0x4153,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_5_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x17E,
    DataFeePersistentID => 0x4154,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_6_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x17F,
    DataFeePersistentID => 0x4155,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_7_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x180,
    DataFeePersistentID => 0x4156,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_8_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x181,
    DataFeePersistentID => 0x4157,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_9_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x182,
    DataFeePersistentID => 0x4158,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_10_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x183,
    DataFeePersistentID => 0x4159,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_11_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x184,
    DataFeePersistentID => 0x415A,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_12_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x185,
    DataFeePersistentID => 0x415B,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_13_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x186,
    DataFeePersistentID => 0x415C,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_14_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x187,
    DataFeePersistentID => 0x415D,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_15_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x188,
    DataFeePersistentID => 0x415E,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_16_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x189,
    DataFeePersistentID => 0x415F,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_17_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x18A,
    DataFeePersistentID => 0x4160,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_18_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x18B,
    DataFeePersistentID => 0x4161,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_19_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x18C,
    DataFeePersistentID => 0x4162,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_16_2_20_e' => {
    Type                => 'AESKEY',
    Flags               => 0,
    GlobalCommonID      => 0x18D,
    DataFeePersistentID => 0x4163,
    FeeWriteCycles      => 1,
    DataLength          => 22,
    SecurityLevel       => 2
  },
  'rba_CryObj_AESKey_None_e' => { Type => 'AESGENRIC', Flags => 0, GlobalCommonID => 0x1A0 },

  # Internal Hardware AES Keys
  'rba_CryObj_AESKey_HW00_e' => { Type => 'AESKEYINT', Flags => 0, GlobalCommonID => 0x1A1 },
  'rba_CryObj_AESKey_HW01_e' => { Type => 'AESKEYINT', Flags => 0, GlobalCommonID => 0x1A2 },

  # The below enums are just indicators for differentiating SIA and non SIA Key
  'rba_CryObj_AESKey_Master_e'    => { Type => 'AESGENRIC', Flags => 0, GlobalCommonID => 0x1A5 },
  'rba_CryObj_AESKey_SafeKey_e'   => { Type => 'AESGENRIC', Flags => 0, GlobalCommonID => 0x1A6 },
  'rba_CryObj_AESKey_UnsafeKey_e' => { Type => 'AESGENRIC', Flags => 0, GlobalCommonID => 0x1A7 },

  # These keys are generating during runtime using KDF. These are never stored in the permanant memory
  'rba_CryObj_AESKey_Internal_Integrity_e' =>
    { Type => 'AESKEYGEN', Flags => 0, GlobalCommonID => 0x1B0, DataLength => 16 },
  'rba_CryObj_AESKey_Internal_Encryption_e' =>
    { Type => 'AESKEYGEN', Flags => 0, GlobalCommonID => 0x1B1, DataLength => 16 },
  'rba_CryObj_AESKey_Internal_RTTDMAC_e' =>
    { Type => 'AESKEYGEN', Flags => 0, GlobalCommonID => 0x1B2, DataLength => 16 },

  # Non Cryptographic Object FEE Configuration
  # Admin Data for MAC Table
  'rba_CryObj_MAC_Admin_e' => {
    Type                => 'MACTAB',
    Flags               => $InternalFEE_s,
    GlobalCommonID      => 0x1C0,
    DataFeePersistentID => 0x41A0,
    FeeWriteCycles      => 1,
    DataLength          => 5,
    SecurityLevel       => 1
  },

  # Marker that stores if the data written in plain text at the Bosch plant is now encrpyted and integrity checked
  'rba_CryObj_PAVFlag_e' => {
    Type                => 'PAVRELATED',
    Flags               => $InternalFEE_s,
    GlobalCommonID      => 0x1C1,
    DataFeePersistentID => 0x41A1,
    FeeWriteCycles      => 1,
    DataLength          => 1,
    SecurityLevel       => 1
  },

  # Silent Alarm entries
  'rba_CryObj_SilentAlarm_1_e' => {
    Type                => 'SILENTAL',
    Flags               => $InternalFEE_s,
    GlobalCommonID      => 0x1C5,
    DataFeePersistentID => 0x41A5,
    FeeWriteCycles      => 1,
    DataLength          => 6,
    SecurityLevel       => 1
  },
  'rba_CryObj_SilentAlarm_2_e' => {
    Type                => 'SILENTAL',
    Flags               => $InternalFEE_s,
    GlobalCommonID      => 0x1C6,
    DataFeePersistentID => 0x41A6,
    FeeWriteCycles      => 1,
    DataLength          => 6,
    SecurityLevel       => 1
  },
  'rba_CryObj_SilentAlarm_3_e' => {
    Type                => 'SILENTAL',
    Flags               => $InternalFEE_s,
    GlobalCommonID      => 0x1C7,
    DataFeePersistentID => 0x41A7,
    FeeWriteCycles      => 1,
    DataLength          => 6,
    SecurityLevel       => 1
  },

  # Event logging entries
  'rba_CryObj_EventLogging_1_e' => {
    Type                => 'EVENTLOG',
    Flags               => $InternalFEE_s,
    GlobalCommonID      => 0x1D0,
    DataFeePersistentID => 0x41B0,
    FeeWriteCycles      => 1,
    DataLength          => 21,
    SecurityLevel       => 1
  },
  'rba_CryObj_EventLogging_2_e' => {
    Type                => 'EVENTLOG',
    Flags               => $InternalFEE_s,
    GlobalCommonID      => 0x1D1,
    DataFeePersistentID => 0x41B1,
    FeeWriteCycles      => 1,
    DataLength          => 21,
    SecurityLevel       => 1
  },
  'rba_CryObj_EventLogging_3_e' => {
    Type                => 'EVENTLOG',
    Flags               => $InternalFEE_s,
    GlobalCommonID      => 0x1D2,
    DataFeePersistentID => 0x41B2,
    FeeWriteCycles      => 1,
    DataLength          => 21,
    SecurityLevel       => 1
  },
  'rba_CryObj_EventLogging_4_e' => {
    Type                => 'EVENTLOG',
    Flags               => $InternalFEE_s,
    GlobalCommonID      => 0x1D3,
    DataFeePersistentID => 0x41B3,
    FeeWriteCycles      => 1,
    DataLength          => 21,
    SecurityLevel       => 1
  },
  'rba_CryObj_EventLogging_5_e' => {
    Type                => 'EVENTLOG',
    Flags               => $InternalFEE_s,
    GlobalCommonID      => 0x1D4,
    DataFeePersistentID => 0x41B4,
    FeeWriteCycles      => 1,
    DataLength          => 21,
    SecurityLevel       => 1
  },

  'rba_CryObj_EventLogging_General_e' => {
    Type                => 'EVENTLOG',
    Flags               => $InternalFEE_s,
    GlobalCommonID      => 0x1D5,
    DataFeePersistentID => 0x41B5,
    FeeWriteCycles      => 1,
    DataLength          => 6,
    SecurityLevel       => 1
  },

  # Block to store switchover information
  'rba_CryObj_SwitchOver_e' => {
    Type                => 'SWITCHOVER',
    Flags               => $InternalFEE_s,
    GlobalCommonID      => 0x1DA,
    DataFeePersistentID => 0x41BA,
    FeeWriteCycles      => 0,
    DataLength          => 40,
    SecurityLevel       => 2
  },
    'rba_CryObj_ErrLog_ExceptionData_e' => {
        Type                => 'ERRLOG',
        Flags               => $InternalFEE_s,
        GlobalCommonID      => 0x200,
        DataFeePersistentID => 0x4200,
        FeeWriteCycles      => 1,
        DataLength          => 56,
        SecurityLevel       => 1
        
    }
);

# The order of the generated configuration
# The above hash does not guarantee the order of parsing. Hence the below array is used for that.
my @ArrangeObjId_a = (

  'rba_CryObj_MEDC17_PublicKey_1_e',
  'rba_CryObj_MEDC17_PublicKey_2_e',
  'rba_CryObj_MEDC17_PublicKey_3_e',
  'rba_CryObj_MEDC17_PublicKey_4_e',

  'rba_CryObj_Certificate_1_e',
  'rba_CryObj_Certificate_2_e',
  'rba_CryObj_Certificate_3_e',
  'rba_CryObj_Certificate_4_e',

  'rba_CryObj_MEDC17_SymmKey_1_e',
  'rba_CryObj_MEDC17_SymmKey_2_e',
  'rba_CryObj_MEDC17_SymmKey_3_e',
  'rba_CryObj_MEDC17_SymmKey_4_e',

  'rba_CryObj_OID_1_e',
  'rba_CryObj_OID_2_e',
  'rba_CryObj_OID_3_e',
  'rba_CryObj_OID_4_e',

  'rba_CryObj_RSAKey_128_1_e',
  'rba_CryObj_RSAKey_128_2_e',
  'rba_CryObj_RSAKey_128_3_e',
  'rba_CryObj_RSAKey_128_4_e',
  'rba_CryObj_RSAKey_128_5_e',
  'rba_CryObj_RSAKey_128_6_e',

  'rba_CryObj_RSAKey_256_1_e',
  'rba_CryObj_RSAKey_256_2_e',
  'rba_CryObj_RSAKey_256_3_e',
  'rba_CryObj_RSAKey_256_4_e',
  'rba_CryObj_RSAKey_256_5_e',
  'rba_CryObj_RSAKey_256_6_e',

  'rba_CryObj_SecData_256_1_1_e',
  'rba_CryObj_SecData_256_1_2_e',
  'rba_CryObj_SecData_256_1_3_e',

  'rba_CryObj_SecData_128_1_1_e',
  'rba_CryObj_SecData_128_1_2_e',
  'rba_CryObj_SecData_128_1_3_e',

  'rba_CryObj_SecData_64_1_1_e',
  'rba_CryObj_SecData_64_1_2_e',
  'rba_CryObj_SecData_64_1_3_e',

  'rba_CryObj_SecData_32_1_1_e',
  'rba_CryObj_SecData_32_1_2_e',
  'rba_CryObj_SecData_32_1_3_e',

  'rba_CryObj_SecData_256_2_1_e',
  'rba_CryObj_SecData_256_2_2_e',

  'rba_CryObj_SecData_128_2_1_e',
  'rba_CryObj_SecData_128_2_2_e',

  'rba_CryObj_SecData_64_2_1_e',
  'rba_CryObj_SecData_64_2_2_e',

  'rba_CryObj_SecData_32_2_1_e',
  'rba_CryObj_SecData_32_2_2_e',

  'rba_CryObj_MAC_TABLE_e',

  'rba_CryObj_AESKey_16_2_1_e',
  'rba_CryObj_AESKey_16_2_2_e',
  'rba_CryObj_AESKey_16_2_3_e',
  'rba_CryObj_AESKey_16_2_4_e',
  'rba_CryObj_AESKey_16_2_5_e',
  'rba_CryObj_AESKey_16_2_6_e',
  'rba_CryObj_AESKey_16_2_7_e',
  'rba_CryObj_AESKey_16_2_8_e',
  'rba_CryObj_AESKey_16_2_9_e',
  'rba_CryObj_AESKey_16_2_10_e',
  'rba_CryObj_AESKey_16_2_11_e',
  'rba_CryObj_AESKey_16_2_12_e',
  'rba_CryObj_AESKey_16_2_13_e',
  'rba_CryObj_AESKey_16_2_14_e',
  'rba_CryObj_AESKey_16_2_15_e',
  'rba_CryObj_AESKey_16_2_16_e',
  'rba_CryObj_AESKey_16_2_17_e',
  'rba_CryObj_AESKey_16_2_18_e',
  'rba_CryObj_AESKey_16_2_19_e',
  'rba_CryObj_AESKey_16_2_20_e',

  'rba_CryObj_AESKey_None_e',

  'rba_CryObj_AESKey_HW00_e',
  'rba_CryObj_AESKey_HW01_e',

  'rba_CryObj_AESKey_Master_e',
  'rba_CryObj_AESKey_SafeKey_e',
  'rba_CryObj_AESKey_UnsafeKey_e',
  'rba_CryObj_AESKey_Internal_Integrity_e',
  'rba_CryObj_AESKey_Internal_Encryption_e',
  'rba_CryObj_AESKey_Internal_RTTDMAC_e',

  'rba_CryObj_MAC_Admin_e',
  'rba_CryObj_PAVFlag_e',

  'rba_CryObj_SilentAlarm_1_e',
  'rba_CryObj_SilentAlarm_2_e',
  'rba_CryObj_SilentAlarm_3_e',

  'rba_CryObj_EventLogging_1_e',
  'rba_CryObj_EventLogging_2_e',
  'rba_CryObj_EventLogging_3_e',
  'rba_CryObj_EventLogging_4_e',
  'rba_CryObj_EventLogging_5_e',

  'rba_CryObj_EventLogging_General_e',

    'rba_CryObj_SwitchOver_e',
    'rba_CryObj_ErrLog_ExceptionData_e'
);

my $EcuSecuSrv_Config = << "ECUSECUSRV_CONFIG";
/* EcuSecuSrv Configuration structure */
typedef struct
{
    /*Configuration flags*/
    uint8 stFlags_u8;
    /*Number of configured Cryptographic Objects*/
    uint8 nrCryptObjs_u8;
    /*Number of entries in the Mapping array structure*/
    uint8 nrUsageMapping_u8;
    /*Not used*/
    uint8 xUnused1_u8;
    /*clock Frequency divider for JDP*/
    uint32 xFreqDiv_u32;

} __attribute__((packed)) rba_EcuSecuSrv_xConfig_tst;
ECUSECUSRV_CONFIG

# ------------------------------------------------------------------ Typedefs generated in HSM context in rba_EcuSecu_CryObj_Cfg.h-----------------------------
# Theses typedefs will be generated when the script is running in the HSM context
my $HSMContextDefines_s = <<"HSMHEADERDEFS";

/*PreDefined Objects enumerations*/
typedef enum
{
CRYOBJ_PREDEFINES
} rba_CryObj_xPreDefObject_ten;

CRYOBJ_PREDEFINE_LENS

/* RTTD properties */
typedef struct
{
    /* Block Size */
    uint16 xBlockSize_u16;
    /* Debounce */
    uint8 xDebounce_u8;
    /* Delay */
    uint8 xDelay_u8;

} __attribute__((packed)) rba_CryObj_xRTTD_tst;

/*usages for cryptographic objects */
typedef enum
{
    RBA_CRYOBJ_CBPROGAUTH_E,
    RBA_CRYOBJ_HSMDUMP_E,
    RBA_CRYOBJ_SIGGENMEMLAY_E,
    RBA_CRYOBJ_RBPROGAUTH_E,
    RBA_CRYOBJ_SIGGENTSW_E,
    RBA_CRYOBJ_TSWPROGAUTH_E,
    RBA_CRYOBJ_TSWPROGAUTHMDG1_E,
    RBA_CRYOBJ_TSWPROGAUTHLEG_E
}rba_CryObj_xUsages_ten;

/* Usage Mapping */
typedef struct
{
    /* Usage */
    uint8 xUsage_u8;
    /* Number of entries */
    uint8 xNumMapEntries_u8;
    /* Index of the Array */
    uint8 xArrayIdx_u8;

} __attribute__((packed)) rba_CryObj_xUsageMap_tst;

/* Usage Cryptographic objects array entry type */
typedef struct
{
    /* User defined ID */
    sint16 xUserDefId_s16;
    /* Object Type */
    uint8 xObjType_u8;

} __attribute__((packed)) rba_CryObj_xUsageMapArrayType_tst;

/* Common table entry type */
typedef struct
{
    /* Predefined Object */
    uint16 xPreDefObj_u16;
    /* Object Type */
    uint8 xObjType_u8;
    /* Link to the type specific object */
    const void* xProp_pv;

} __attribute__((packed)) rba_CryObj_xMasterTabEntry_tst;

/* EcuSecu Configuration structure */
typedef struct
{
    /*Configuration flags*/
    uint8 stFlags_u8;
    /*Number of configured Cryptographic Objects*/
    uint8 nrCryptObjs_u8;
    /*Number of entries in the Mapping array structure*/
    uint8 nrUsageMapping_u8;
    /*Not used*/
    uint8 xUnused1_u8;
    /*Maximum wait in HSM RAM*/
    uint16 xRAMOSWait_u16;
    /*RTTD parameters*/
    rba_CryObj_xRTTD_tst rba_CryObj_xRTTD_st;
    /*Usage Mapping*/
    /*Always use nrUsageMapping_u8 for the correct size of the array*/
    const rba_CryObj_xUsageMap_tst (*rba_CryObj_xUsageMap_pcast)[];
    const rba_CryObj_xUsageMapArrayType_tst (*rba_CryObj_xUsageMapCryObj_pcast)[];
    /*CRC32 digest of all the config data */
    const uint32* rba_CryObj_xCrc32Digest_pu32;
    /*Always use nrCryptObjs_u8 for the correct size of the array*/
    /*Master Array with all the user configured cryptographic objects*/
    /* MISRA Constraint 0642 VIOLATION: Cannot know the size of the array as it is generated during the MX18 build
    Should be changed into a pointer later on to avoid the MISRA warning*/
    const rba_CryObj_xMasterTabEntry_tst xCryptObjs_s[];
} __attribute__((packed)) rba_EcuSecuHSM_xConfig_tst;

$EcuSecuSrv_Config

/*Types of cryptographic objects */
typedef enum
{
    RBA_CRYOBJ_AESKEY_E,
    RBA_CRYOBJ_CERTIFICATE_E,
    RBA_CRYOBJ_MEDC17_PUBLICKEY_E,
    RBA_CRYOBJ_MEDC17_SYMMETKEY_E,
    RBA_CRYOBJ_OBJECT_IDENTIFIER_E,
    RBA_CRYOBJ_RSAKEY_E,
    RBA_CRYOBJ_SECRETDATA_E
}rba_CryObj_xTypes_ten;

/*Types of AES Algorithm*/
typedef enum
{
    RBA_CRYOBJ_AES_ECB_128_E,
    RBA_CRYOBJ_AES_CBC_128_E,
    RBA_CRYOBJ_AES_OFB_128_E,
    RBA_CRYOBJ_AES_CFB_128_E,
    RBA_CRYOBJ_AES_CTR_128_E,
    RBA_CRYOBJ_AES_XTS_128_E,
    RBA_CRYOBJ_AES_CMAC_128_E,
    RBA_CRYOBJ_AES_GCM_128_E
}rba_CryObj_xAlgoIdent_ten;

/*Types of AES Check modes*/
typedef enum
{
    rba_CryObj_AESKey_Allowed_e,
    rba_CryObj_AESKey_Forbidden_e
}rba_CryObj_xCheckModes_ten;

/* AES specific properties */
typedef struct
{
    /* AES Algorithm Type */
    uint8 xAESAlgo_u8;
    /* Check mode */
    uint8 xAESCkMode_u8;
    /* User defined ID */
    sint16 xUserDefId_s16;
    /* Master Key */
    uint16 xMasterKey_u16;
    /* Encryption Key */
    uint16 xEncrKey_u16;
    /* Pointer to the Test String with status byte*/
    const uint8* xAESTestString_pu8;

} __attribute__((packed)) rba_CryObj_xAESTabEntry_tst;

/* MEDC17 Public Keys specific properties */
typedef struct
{
    uint32 nrExponent_u32;
    /* User defined ID */
    sint16 xUserDefId_s16;
    uint8 xModSize_u8;
    const uint8* xModulus_pau8;

} __attribute__((packed)) rba_CryObj_xPubKeyTabEntry_tst;

/* MEDC17 Symmetric Keys specific properties */
typedef struct
{
    uint32 nrExponent_u32;
    /* User defined ID */
    sint16 xUserDefId_s16;
    uint8 xModSize_u8;
    const uint8* xModulus_pau8;

}__attribute__((packed)) rba_CryObj_xSymmTabEntry_tst;

/*Certificate Class*/
typedef enum
{
    rba_CryObj_Certificate_Root_e,
    rba_CryObj_Certificate_User_e
}rba_CryObj_xCertClass_ten;

/* Certificate specific properties */
typedef struct
{
    uint16 nrSubjectSize_u16;
    /* User defined ID */
    sint16 xUserDefId_s16;
    uint8 const* xSubject_pau8;
    uint16 nrCertSize_u16;
    uint8 const* xCertifcate_pau8;
    uint8 xCertFlags_u8;

} __attribute__((packed)) rba_CryObj_xCertTabEntry_tst;

/* OID Table specific properties */
typedef struct
{
     uint16 nrCodedOIDSize_u16;
     /* User defined ID */
     sint16 xUserDefId_s16;
     uint8 const* xCodedOID_pau8;
}__attribute__((packed)) rba_CryObj_xOIDTabEntry_tst;

/* RSA Table specific properties */
typedef struct
{
    uint16 nrRSAKeySize_u16;
    uint16 nrRSAExSize_u16;
    /* User defined ID */
    sint16 xUserDefId_s16;
    uint8 const* xRSAKey_pau8;
    uint8 const* xRSAEx_pau8;

}__attribute__((packed)) rba_CryObj_xRSATabEntry_tst;

/* Secret Data specific properties */
typedef struct
{
    uint16 nrSecretDataSize_u16;
    /* User defined ID */
    sint16 xUserDefId_s16;
    /* Test data from User*/
    uint8 const* xTestData_pau8;
    /* Init data as fill bytes incase the FEE block is corrupt*/
    uint8 const* xInitData_pau8;

} __attribute__((packed)) rba_CryObj_xSecDataTabEntry_tst;

/* Table of static properties for each cryptographic object */
typedef struct
{
    /*FEE presistent ID */
    uint16 xFEEPersistentID_u16;
    /* Predefined Object */
    uint16 xPreDefObj_u16;
    /* FEE Index */
    uint16 idxFEE_u16;
    /* FEE Length */
    uint16 nrFEESize_u16;
    /* Actual Length */
    uint16 nrSize_u16;
    /* Flags: Each bit has a special significance*/
    /* Bit 0 :: 1 - Stored in FEE */
    uint32 flgProp_u32;

} __attribute__((packed)) rba_CryObj_xProp_tst;

/*PreDefined Objects static properties */
extern const rba_CryObj_xProp_tst rba_CryObj_xProp_s[TOTALSUPPORTEDCRYOBJS];

/*EcuSecuHSM configuration structure */
extern const rba_EcuSecuHSM_xConfig_tst rba_EcuSecuHSM_xConfig_cs;

/*EcuSecuSrv configuration structure */
extern const rba_EcuSecuSrv_xConfig_tst rba_EcuSecuSrv_xConfig_cs;

/*Usage Mapping*/
/*Always use nrUsageMapping_u8 for the correct size of the array*/
extern const rba_CryObj_xUsageMap_tst rba_CryObj_xUsageMap_cast[];
extern const rba_CryObj_xUsageMapArrayType_tst rba_CryObj_xUsageMapCryObj_cast[];



// Masks required to access the Flag information in rba_CryObj_xProp_tst
#define RBA_CRYOBJ_FLAG_INFEE ((uint32)1 <<  0)
#define RBA_CRYOBJ_FLAG_INT_CRYOBJ_FEE ((uint32)1 <<  1)

HSMHEADERDEFS

# -------------------- Typedefs generated in MX18 context in the rba_EcuSecu_CryObj_Cfg.h-----------------------------

my $MX18ContextDefines_s = << "MX18HEADERDEFS";

/*These are alias to the User Defined Objects but the values are fixed by HSM and not decided by the user*/
typedef enum
{
CRYOBJ_ALIASUSRDEF
} rba_CryObj_xAliasUsrDefObject_ten;

/*User defined enumerations*/
typedef enum
{
    CRYOBJ_USRDEFINES
} rba_CryObj_xUsrDefObject_ten;

CRYOBJ_USRDEFINE_LENS
MX18HEADERDEFS

my $EcuSecuSrvContextDefines_s = << "ECSCHEADERDEFS";
$EcuSecuSrv_Config
/*EcuSecuSrv configuration structure */
extern const rba_EcuSecuSrv_xConfig_tst rba_EcuSecuSrv_xConfig_cs;
ECSCHEADERDEFS

# ------------------- C Configuration generated in HSM Make-----------

my $HSMConfigC_s = <<"HSMCONFIGC";

/*PreDefined Objects static properties */
const rba_CryObj_xProp_tst rba_CryObj_xProp_s[TOTALSUPPORTEDCRYOBJS] =
{
    CRYOBJ_PROP
};

HSMCONFIGC

my $CommonEcScHSMDefines_s = << "COMDEF";
// BitMasks for Flags at rba_EcuSecuSrv_xConfig_cs.stFlags_u8
#define RBA_CRYOBJ_SERIALSTATE_BM 0x02
COMDEF

my $CommonMx18HSMDefines_s = << "COMDEF";
/*Content Identifier for ASW parameter array pointer */
#define RBA_ECUSECU_CONTIDENT_ASWPARAMPTR 0x50
/*Identifier for the Vehicle Identification Number*/
#define RBA_ECUSECU_VIN 0x00
/*Identifier for the Builder ID*/
#define RBA_ECUSECU_BUILDERID 0x01
/*Identifier for the Mileage*/
#define RBA_ECUSECU_MILEAGE 0x02
/*Identifier for the Date*/
#define RBA_ECUSECU_DATE 0x03
/*Identifier for the SW TT Number*/
#define RBA_ECUSECU_SWTTNUM 0x04
/*Identifier for the SW Version Number*/
#define RBA_ECUSECU_SWVERNUM 0x05
/*Identifier for the RSA Key version for Silent Alarm and Event logging*/
#define RBA_ECUSECU_KEYVERNUM 0x06
/*Total Array size location*/
#define RBA_ECUSECU_ARRSIZE 0x00

// Size of each parameter in bytes
#define RBA_ECUSECU_VIN_SIZE 17
#define RBA_ECUSECU_BUILDERID_SIZE 23
#define RBA_ECUSECU_MILEAGE_SIZE 3
#define RBA_ECUSECU_DATE_SIZE 2
#define RBA_ECUSECU_SWTTNUM_SIZE 11
#define RBA_ECUSECU_SWVERNUM_SIZE 4
#define RBA_ECUSECU_KEYVERNUM_SIZE 2
#define RBA_ECUSECU_ARRAYSIZE 1

// Add the size byte length and the identifier byte length to calculate the complete length of the array
#define RBA_ECUSECU_ADDSIZEIDENT(size) ((size) + 1 + 1)

// Total size of the rba_EcuSecu_Conf_ASWParam_au8 array.
// The total size entry at index 0 is also considered
#define RBA_ECUSECU_ASWPARAM_SIZE \\
    RBA_ECUSECU_ARRAYSIZE + \\
    RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_VIN_SIZE) + \\
    RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_BUILDERID_SIZE) + \\
    RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_MILEAGE_SIZE) + \\
    RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_DATE_SIZE) + \\
    RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_SWTTNUM_SIZE) + \\
    RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_SWVERNUM_SIZE) + \\
    RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_KEYVERNUM_SIZE)

COMDEF

# **********************************************************************************************************************
# Actions
# **********************************************************************************************************************

# ----------------------------------------------------------------------------------------------------------------------
# Forward: Generate dependent configuration values of other modules
#
# Parameters:
# $_[0]: Scripts directory [IN]
# $_[1]: build Context : Mx18, EcuSecuSrv or HSM [IN]
# return : None
# ----------------------------------------------------------------------------------------------------------------------

sub Forward
{

  # Store supplied information
  my $dirScripts_s = $_[0];
  my $context_s    = $_[1];

  # Create initial log entry
  my $nameAction_s = 'rba_EcuSecu_CryObj_Forward';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Forward data to Fee only in case of HSM make run
  if ( $context_s eq 'HSM' )
  {

    # Forward data
    ForwardToFee($nameAction_s);
  }

  # Create final log entry
  conf_process::Log("Action \"$nameAction_s\" finished.");
} ## end sub Forward

# ----------------------------------------------------------------------------------------------------------------------
# Generate: Generates all output files of this module
#
# Parameters:
# $_[0]: sources directory [IN]
# $_[1]: header directory [IN]
# $_[2]: reports directory [IN]
# $_[3]: Scripts directory [IN]
# $_[4]: build Context : Mx18, EcuSecuSrv or HSM [IN]
# $_[5]: Transformed configuration data [IN]
# return : None
# ----------------------------------------------------------------------------------------------------------------------

sub Generate
{

  # Store supplied information
  my $dirSources_s   = $_[0];
  my $dirHeaders_s   = $_[1];
  my $dirReports_s   = $_[2];
  my $dirScripts_s   = $_[3];
  my $context_s      = $_[4];
  my $ecucCryObjs_ph = $_[5];

  my $fileDumpGenName_s = $dirReports_s . 'rba_EcuSecu_Dump_ecucCryObjs.txt';

  # Include preprocessing routines for this action
  require( $dirScripts_s . 'rba_EcuSecu_CryObj_PreEcucProc_Ext.pm' );

  # Create initial log entry
  my $nameAction_s = 'rba_EcuSecu_CryObj_Generate';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Analyse configuration only in the host build context
  if ( $context_s eq 'ECUSECUASW' )
  {

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_EcuSecu');

    # Transform raw ECUC data into validated and easy to process data
    %{$ecucCryObjs_ph} =
      rba_EcuSecu_CryObj_PreProcess_Ext::GetObjectDescriptors( $nameAction_s, $ecuc_ph, \%CryObjTypes_h );

    # Invoke the actual generator methods
    # Calling order of the below methods is important as the data generated by one method might be used by the other
    GenerateHostCfgCTemp( $nameAction_s, $dirScripts_s, $dirSources_s, $ecucCryObjs_ph );

    GenerateHostCfgHTemp( $nameAction_s, $dirScripts_s, $dirHeaders_s, $ecucCryObjs_ph );

    GenerateHostCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, $ecucCryObjs_ph );

    GenerateHostFeeExport( $nameAction_s, $dirScripts_s, $dirReports_s, $ecucCryObjs_ph );

    conf_process::CreateDumpFileLocalHash( $fileDumpGenName_s, $ecucCryObjs_ph );
  } ## end if ( $context_s eq 'ECUSECUASW'...)

  # Generate HSM related C and H files.
  elsif ( $context_s eq 'HSM' )
  {

    # Invoke the actual generator methods
    GenerateHSMCfgC( $nameAction_s, $dirScripts_s, $dirSources_s, $ecucCryObjs_ph );

    GenerateHSMCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, $ecucCryObjs_ph );

    GenerateHSMFeeExport( $nameAction_s, $dirScripts_s, $dirReports_s, $ecucCryObjs_ph );
  }

  #EcuSecuSrv context
  elsif ( $context_s eq 'ECUSECUSRV' )
  {

    GenerateEcuSecuSrvCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, $ecucCryObjs_ph );
  }

  GenerateReport( $nameAction_s, $dirScripts_s, $dirReports_s, $ecucCryObjs_ph, $context_s );

  # Create final log entry
  conf_process::Log("Action \"$nameAction_s\" finished.");
} ## end sub Generate

# ----------------------------------------------------------------------------------------------------------------------
# GenerateCrc32: Generates Crc32 additionally to some output files of this module
#
# Parameters:
# $_[0]: sources directory [IN]
# $_[1]: scripts directory [IN]
# $_[2]: build Context : Mx18, EcuSecuSrv or HSM [IN]
# $_[3]: Transformed configuration data [IN]
# $_[4]: crc32 value to add
# return : None
# ----------------------------------------------------------------------------------------------------------------------

sub GenerateCrc32
{

  # Store supplied information
  my $dirSources_s   = $_[0];
  my $dirScripts_s   = $_[1];
  my $context_s      = $_[2];
  my $ecucCryObjs_ph = $_[3];
  my $crc_s          = $_[4];

  my $nameAction_s = 'rba_EcuSecu_CryObj_GenerateCrc32';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Analyse configuration only in the host build context
  if ( $context_s eq 'ECUSECUASW' )
  {

    # add crc32 information
    GenerateCrc32HostCfgCTemp( $nameAction_s, $dirScripts_s, $dirSources_s, $ecucCryObjs_ph, $crc_s );
  }

  # Create final log entry
  conf_process::Log("Action \"$nameAction_s\" finished.");
} ## end sub GenerateCrc32

# **********************************************************************************************************************
# Forwarder methods
# **********************************************************************************************************************

# ----------------------------------------------------------------------------------------------------------------------
# ForwardToFee: Pushes configuration data to the Fee module
#
# Parameters:
# $_[0]: Name Action [IN]
# return : None
# ----------------------------------------------------------------------------------------------------------------------
sub ForwardToFee
{

  # Store supplied information
  my $nameAction_s = $_[0];

  # Reset the FEE Max block size
  $GlobHash_h{FEEMAXBLOCKSIZE} = 0;

  # Check for the HSM Cryptographic Objects that require Fee
  foreach my $CryObj_s ( sort( keys(%ArrangeObjId_h) ) )
  {

    # If FEE relevant
    if ( exists $ArrangeObjId_h{$CryObj_s}{DataFeePersistentID} )
    {
      my $MaxecucBlockLength_s = $ArrangeObjId_h{$CryObj_s}{DataLength};
      my $DataPersistentId_s   = $ArrangeObjId_h{$CryObj_s}{DataFeePersistentID};
      my $FeeWriteCycles_s     = $ArrangeObjId_h{$CryObj_s}{FeeWriteCycles};
      my $FeeSecLevel_s        = $ArrangeObjId_h{$CryObj_s}{SecurityLevel};

      # Adjust value to store multiple of 16 data in FEE for encryption
      if ( ( $DFlashEncryptionActive_s ne 'FALSE' ) and ( $MaxecucBlockLength_s % 16 ) != 0 )
      {
        my $Adjust_s = $MaxecucBlockLength_s % 16;

        $MaxecucBlockLength_s = $MaxecucBlockLength_s + ( 16 - $Adjust_s );
      }

      # Add truncated CMAC length and the "integrity check done" Flag
      $MaxecucBlockLength_s = $MaxecucBlockLength_s + $TruncCMACPAVFlagLen_s;

      # Store the actual FEE Block Length
      $ArrangeObjId_h{$CryObj_s}{FEELength} = $MaxecucBlockLength_s;

      # Push FEE configuration for data that is stored in the FEE
      # Block is stored on flash
      conf_process::Push(
        'NvM',
        ['Fee'],
        {
          'Fee__KEY'              => { 'content' => 'Fee' },
          'FeeBlockConfiguration' => {
            'FeeBlockConfiguration__KEY' => { 'content' => $CryObj_s },

            # 'FeeBlockNumber'                => Automatically calculated by Fee itself
            'FeeBlockSize' => { 'content' => $MaxecucBlockLength_s },

            # 'FeeDeviceIndex'                => {'content' => $ecucDeviceId_s},
            'FeeImmediateData'       => { 'content' => 'TRUE' },
            'FeeNumberOfWriteCycles' => { 'content' => $FeeWriteCycles_s },
            'FeeRbBlockPersistentId' => { 'content' => $DataPersistentId_s },
            'FeeRbCallbackEnd'       => { 'content' => 'NULL_PTR' },
            'FeeRbCallbackError'     => { 'content' => 'NULL_PTR' },
            'FeeRbOrigin'            => { 'content' => 'NVM' },
            'FeeRbSecLevel'          => { 'content' => $FeeSecLevel_s },
            'FeeRbDataFilterType'    => { 'content' => 'SUPER_PERMANENT' },
            'FeeRbSurvival'          => { 'content' => 'FALSE' },
          },
        },
        '/AUTOSAR_Fee/EcucModuleDefs'
      );

      # Update the Maximum FEE block size data
      if ( $GlobHash_h{FEEMAXBLOCKSIZE} < $MaxecucBlockLength_s )
      {
        $GlobHash_h{FEEMAXBLOCKSIZE} = $MaxecucBlockLength_s;
      }

    }    # if($ArrangeObjId_h{$CryObj_s}{DataFeePersistentID})
  }    # foreach my $CryObj_s (sort(keys(%ArrangeObjId_h)))
} ## end sub ForwardToFee

# ----------------------------------------------------------------------------------------------------------------------
# GetCrypObjWithType: Return an array of objects matching requested type
#
# Parameters:
# $_[0]: Reference to array of hashes [IN]
# $_[1]: Cryptographic Object Type [IN]
# return : Array of hashes matching the requested type
# ----------------------------------------------------------------------------------------------------------------------
sub GetCrypObjWithType
{

  my $crypHashArray_pa = $_[0];
  my $type_s           = $_[1];
  my @retArrayHash_a;

  foreach my $entryHash_ph ( @{$crypHashArray_pa} )
  {

    if ( $entryHash_ph->{'type'} eq $CryObjTypes_h{$type_s}->{ObjectType} )
    {

      push @retArrayHash_a, $entryHash_ph;
    }
  }

  return (@retArrayHash_a);
} ## end sub GetCrypObjWithType

# ----------------------------------------------------------------------------------------------------------------------
# GenerateHostCfgCTemp: Generates the pre-compile time source file for the Host build. This generated file is only for
# reference. This file is not included for the compilation.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) HSM Cryptographic objects Common configuration [IN]
# return : None
# ----------------------------------------------------------------------------------------------------------------------

sub GenerateHostCfgCTemp
{

  # Store supplied information
  my $nameAction_s        = $_[0];
  my $dirSource_s         = $_[1];
  my $dirDestination_s    = $_[2];
  my $ecucCryObjsDescs_ph = $_[3];

  # Load the template file
  my $nameTemplateFile_s = 'rba_EcuSecu_CryObj_Cfg_Tmp.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_EcuSecu', $dirSource_s . $nameTemplateFile_s );

  # Total number of cryptographic objects
  $GlobHash_h{TOTALCONFGUREDCRYTOOBJS} = 0;

  # Total number of AES cryptographic objects
  $GlobHash_h{TOTALAESCRYTOOBJS} = 0;

  # Total number of MEDC17 Public Key cryptographic objects
  $GlobHash_h{TOTALPUBCRYTOOBJS} = 0;

  # Total number of certificate cryptographic objects
  $GlobHash_h{TOTALCERTCRYTOOBJS} = 0;

  # Total number of MEDC17 Symmetric cryptographic objects
  $GlobHash_h{TOTALSYMMCRYTOOBJS} = 0;

  # Total number of OID cryptographic objects
  $GlobHash_h{TOTALOIDCRYTOOBJS} = 0;

  # Total number of RSA Keys cryptographic objects
  $GlobHash_h{TOTALRSACRYTOOBJS} = 0;

  # Total number of Secret Data cryptographic objects
  $GlobHash_h{TOTALSECDATACRYTOOBJS} = 0;

  $GlobHash_h{USERDEFOBJSENUM}    = undef;
  $GlobHash_h{CRYOBJ_ALIASUSRDEF} = undef;
  $GlobHash_h{USERDEFOBJLENSENUM} = undef;

  # This heredoc will have all the declarations for the arrays of structures that are genenrated
  # --------------------------------------------------MEDC17 Public Key specific properties Array-------------------

  # This heredoc will have the MEDC17 Public Key specific properties
  $GlobHash_h{PUBKEYPROPARRAY} = << "PUBKEYPROPARRAY";

/*Properties of MEDC17 Public Keys Cryptographic Objects*/
const rba_CryObj_xPubKeyTabEntry_tst rba_CryObj_xPubKey_acs[NUMBER_PUBKEYCRYOBJS] =
{

PUBKEYPROPARRAY

  # --------------------------------------------------AES specific properties Array--------------------------------

  # This heredoc will have the AES specific properties array
  $GlobHash_h{AESKEYPROPARRAY} = << "AESKEYPROPARRAY";

/*Properties of AES Cryptographic Objects*/
const rba_CryObj_xAESTabEntry_tst rba_CryObj_xAES_acs[NUMBER_AESCRYOBJS] =
{

AESKEYPROPARRAY

  # --------------------------------------------------Certificates specific properties Array-------------------------

  $GlobHash_h{CERTPROPARRAY} = << "CERTPROPARRAY";

/*Properties of Certificate Cryptographic Objects*/
const rba_CryObj_xCertTabEntry_tst rba_CryObj_xCert_acs[NUMBER_CERTCRYOBJS] =
{

CERTPROPARRAY

  # --------------------------------------------------MEDC17 Symmetric specific properties Array----------------------

  $GlobHash_h{SYMMPROPARRAY} = << "SYMMPROPARRAY";

/*Properties of MEDC17 Symmetric Keys Cryptographic Objects*/
const rba_CryObj_xSymmTabEntry_tst rba_CryObj_xSymmKey_acs[NUMBER_SYMMCRYOBJS] =
{

SYMMPROPARRAY

 # --------------------------------------------------Object Identifier specific properties Array------------------------

  $GlobHash_h{OIDPROPARRAY} = << "SYMMPROPARRAY";

/*Properties of OID Cryptographic Objects*/
const rba_CryObj_xOIDTabEntry_tst rba_CryObj_xOID_acs[NUMBER_OIDCRYOBJS] =
{

SYMMPROPARRAY

  # --------------------------------------------------RSA specific properties Array-------------------------------------

  $GlobHash_h{RSAPROPARRAY} = << "RSAPROPARRAY";

/*Properties of RSA Cryptographic Objects*/
const rba_CryObj_xRSATabEntry_tst rba_CryObj_xRSA_acs[NUMBER_RSACRYOBJS] =
{

RSAPROPARRAY

 # --------------------------------------------------Secret Data specific properties Array------------------------------

  $GlobHash_h{SECDATAPROPARRAY} = << "SECDATAPROPARRAY";

/*Properties of Secret Data Cryptographic Objects*/
const rba_CryObj_xSecDataTabEntry_tst rba_CryObj_xSecData_acs[NUMBER_SECDATACRYOBJS] =
{

SECDATAPROPARRAY

  # All c style array for cryptographic objects will be put in this heredoc
  $GlobHash_h{HOSTDATAARRAYS} = << "HOSTDATAARRAYS";

HOSTDATAARRAYS

  # Flags
  my $HSMFlags_s     = 0x00;
  my $EcuSecuFlags_s = 0x00;

  # Flag if RTTD is supported.
  if ( $ecucCryObjsDescs_ph->{'ByName'}->{'rba_EcuSecu_Rttd'}->{'rba_EcuSecu_rttd_OnOff'} == 1 )
  {
    $HSMFlags_s |= 0x02;
  }

  # Flag if Reset by HSM is supported.
  if ( $ecucCryObjsDescs_ph->{'ByName'}->{'rba_EcuSecu_General'}->{'rba_EcuSecu_Reset_OnOff'} == 1 )
  {
    $HSMFlags_s |= 0x04;
  }

  # Flag if SHE is supported.
  if ( $ecucCryObjsDescs_ph->{'ByName'}->{'rba_EcuSecu_General'}->{'rba_EcuSecu_She_OnOff'} == 1 )
  {
    $HSMFlags_s |= 0x08;
  }

  # Flag for Switch-Over.
  if ( $ecucCryObjsDescs_ph->{'ByName'}->{'rba_EcuSecu_General'}->{'rba_EcuSecu_SwitchOver'} == 1 )
  {
    $HSMFlags_s |= 0x10;
  }

  # Flag if Serial State is supported.
  if ( $ecucCryObjsDescs_ph->{'ByName'}->{'rba_EcuSecu_General'}->{'rba_EcuSecu_TestSerial'} == 1 )
  {
    $EcuSecuFlags_s |= 0x02;
  }

  # Get HSM RAM OS wait time
  my $RAMOSWait_s = $ecucCryObjsDescs_ph->{'ByName'}->{'rba_EcuSecu_General'}->{'rba_EcuSecu_WaitTime'};

  # Get RTTD Block Size
  my $RTTDBlockSize_s = $ecucCryObjsDescs_ph->{'ByName'}->{'rba_EcuSecu_Rttd'}->{'rba_EcuSecu_rttd_Blocksize'};

  # The configured Block size should be multiple of 16
  if ( $RTTDBlockSize_s % 16 )
  {
    conf_process::Exit("ERROR ($nameAction_s): The RTTD Block size should be a multiple of 16 !");
  }

  # Get RTTD Debounce
  my $RTTDDebounce_s = $ecucCryObjsDescs_ph->{'ByName'}->{'rba_EcuSecu_Rttd'}->{'rba_EcuSecu_rttd_Debounce'};

  # Get RTTD Delay
  my $RTTDDelay_s = $ecucCryObjsDescs_ph->{'ByName'}->{'rba_EcuSecu_Rttd'}->{'rba_EcuSecu_rttd_Delay'};

  # Push to Hex file generator.
  $ecucCryObjsDescs_ph->{'HSMFLAGS'}        = $HSMFlags_s;
  $ecucCryObjsDescs_ph->{'ECUSECUSRVFLAGS'} = $EcuSecuFlags_s;
  $ecucCryObjsDescs_ph->{'RAMOSWAIT'}       = $RAMOSWait_s;

  # If the RTTD is active push user configuration
  if ( $ecucCryObjsDescs_ph->{'ByName'}->{'rba_EcuSecu_Rttd'}->{'rba_EcuSecu_rttd_OnOff'} == 1 )
  {
    $ecucCryObjsDescs_ph->{'RTTD'} = {
      'rba_EcuSecu_rttd_Blocksize' =>
        $ecucCryObjsDescs_ph->{'ByName'}->{'rba_EcuSecu_Rttd'}->{'rba_EcuSecu_rttd_Blocksize'},
      'rba_EcuSecu_rttd_Debounce' =>
        $ecucCryObjsDescs_ph->{'ByName'}->{'rba_EcuSecu_Rttd'}->{'rba_EcuSecu_rttd_Debounce'},
      'rba_EcuSecu_rttd_Delay' => $ecucCryObjsDescs_ph->{'ByName'}->{'rba_EcuSecu_Rttd'}->{'rba_EcuSecu_rttd_Delay'},
      },
      ;
  }
  else
  {
    $ecucCryObjsDescs_ph->{'RTTD'} = {
      'rba_EcuSecu_rttd_Blocksize' => 0,
      'rba_EcuSecu_rttd_Debounce'  => 0,
      'rba_EcuSecu_rttd_Delay'     => 0,
      },
      ;
  }

  # Format the strings
  $HSMFlags_s      = sprintf( "0x%02x", $HSMFlags_s );
  $RTTDBlockSize_s = sprintf( "0x%04x", $RTTDBlockSize_s );
  $RTTDDebounce_s  = sprintf( "0x%02x", $RTTDDebounce_s );
  $RTTDDelay_s     = sprintf( "0x%02x", $RTTDDelay_s );
  $RAMOSWait_s     = sprintf( "0x%04x", $RAMOSWait_s );

  # Init the count of usage mappings
  $GlobHash_h{NUMUSAGEMAP} = 0;

  $GlobHash_h{USAGEMAPNUMARRENTRIES} = 0;
  $GlobHash_h{USAGEMAPINTARRENTRIES} = [];

  @{ $ecucCryObjsDescs_ph->{'UsageByShortName'} } = ();

  if ( exists $ecucCryObjsDescs_ph->{'ByName'}->{'Usage'} )
  {

    # Usages : Sanity check of configuration
    # Find the User Defined Number
    while ( ( my $key, my $value ) = each $ecucCryObjsDescs_ph->{'ByName'}->{'Usage'} )
    {

      my @assocCryObj_a = ();

      # Check for the number of entries in the Array reference
      my $arraySize_s = scalar @{ $value->{'rba_EcuSecu_CryptoObj'} };

      # CB Programming Authentication
      if ( $key eq 'rba_EcuSecu_CBProgAuth' )
      {

        # Check if certificate or legacy cryptographic objects are used
        if ( $arraySize_s == 2 )
        {

          # one Certifcate and one Object ID configuration expected as two cryptographic objects are configured
          my @certArray_a = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'CERTIF' );
          my @objArray_a  = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'OBJTID' );

          # One Certificate and one Object ID expected
          if ( ( scalar @certArray_a != 1 ) or ( scalar @objArray_a != 1 ) )
          {

            #error
            conf_process::Exit(
"ERROR ($nameAction_s): The CB Programming Authentication has invalid/incorrect number of associated cryptographic objects !!"
            );
          }
          else
          {
            # Check if only root certificate is configured
            if (
              $ecucCryObjsDescs_ph->{'ByName'}->{ $certArray_a[0]->{'preDefID'} }->{'rba_EcuSecu_Certificate_Class'} ne
              'rba_CryObj_Certificate_Root_e' )
            {
              conf_process::Exit(
                "ERROR ($nameAction_s): The CB Programming Authentication expects only a root certificate !!" );
            }

            $GlobHash_h{USAGEMAPINT}{'RBA_CRYOBJ_CBPROGAUTH_E'} = {
              'numbr'  => 2,
              'arrIdx' => $GlobHash_h{USAGEMAPNUMARRENTRIES}
            };

            # Store the corresponding predefined objects
            push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $certArray_a[0];
            push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $objArray_a[0];

            # Increment the number of entries in the usage map array
            $GlobHash_h{USAGEMAPNUMARRENTRIES} += 2;
          } ## end else [ if ( ( scalar @certArray_a...))]
        } ## end if ( $arraySize_s == 2...)
        elsif ( $arraySize_s == 1 )
        {

          # Check if Legacy Public key or Legacy Symmetric Key expected
          my @legPubArray_a = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'M17PUB' );
          my @legSymArray_a = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'M17SYM' );

          # either Legacy public or legacy symmetric key has to be configured
          if ( ( scalar @legPubArray_a != 1 ) and ( scalar @legSymArray_a != 1 ) )
          {

            #error
            conf_process::Exit(
"ERROR ($nameAction_s): The CB Programming Authentication has invalid/incorrect number of associated cryptographic objects !!"
            );

          }
          else
          {

            $GlobHash_h{USAGEMAPINT}{'RBA_CRYOBJ_CBPROGAUTH_E'} = {
              'numbr'  => 1,
              'arrIdx' => $GlobHash_h{USAGEMAPNUMARRENTRIES}
            };

            # if Legacy Public key configured
            if ( scalar @legPubArray_a == 1 )
            {

              push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $legPubArray_a[0];
            }
            # if legacy Symmetric key is configured
            else
            {

              push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $legSymArray_a[0];
            }
          } ## end else [ if ( ( scalar @legPubArray_a...))]

          # Increment the number of entries in the usage map array
          $GlobHash_h{USAGEMAPNUMARRENTRIES} += 1;
        } ## end elsif ( $arraySize_s == 1...)
        else
        {
          #error
          conf_process::Exit(
"ERROR ($nameAction_s): The CB Programming Authentication has invalid number of associated cryptographic objects !!"
          );
        }
      } ## end if ( $key eq 'rba_EcuSecu_CBProgAuth'...)

      # RB Programming Authentication
      if ( $key eq 'rba_EcuSecu_RBProgAuth' )
      {

        # Check if certificate or legacy cryptographic objects are used
        if ( $arraySize_s == 2 )
        {

          # one Certifcate and one Object ID configuration expected as two cryptographic objects are configured
          my @certArray_a = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'CERTIF' );
          my @objArray_a  = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'OBJTID' );

          # One Certificate and one Object ID expected
          if ( ( scalar @certArray_a != 1 ) or ( scalar @objArray_a != 1 ) )
          {

            #error
            conf_process::Exit(
"ERROR ($nameAction_s): The RB Programming Authentication has invalid/incorrect number of associated cryptographic objects !!"
            );
          }
          else
          {
            # Check if only root certificate is configured
            if (
              $ecucCryObjsDescs_ph->{'ByName'}->{ $certArray_a[0]->{'preDefID'} }->{'rba_EcuSecu_Certificate_Class'} ne
              'rba_CryObj_Certificate_Root_e' )
            {
              conf_process::Exit(
                "ERROR ($nameAction_s): The RB Programming Authentication expects only a root certificate !!" );
            }

            $GlobHash_h{USAGEMAPINT}{'RBA_CRYOBJ_RBPROGAUTH_E'} = {
              'numbr'  => 2,
              'arrIdx' => $GlobHash_h{USAGEMAPNUMARRENTRIES}
            };

            # Store the corresponding predefined objects
            push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $certArray_a[0];
            push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $objArray_a[0];

            # Increment the number of entries in the usage map array
            $GlobHash_h{USAGEMAPNUMARRENTRIES} += 2;
          } ## end else [ if ( ( scalar @certArray_a...))]
        } ## end if ( $arraySize_s == 2...)
        elsif ( $arraySize_s == 1 )
        {

          # Check if Legacy Public key or Legacy Symmetric Key expected
          my @legPubArray_a = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'M17PUB' );
          my @legSymArray_a = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'M17SYM' );

          # either Legacy public or legacy symmetric key has to be configured
          if ( ( scalar @legPubArray_a != 1 ) and ( scalar @legSymArray_a != 1 ) )
          {

            #error
            conf_process::Exit(
"ERROR ($nameAction_s): The RB Programming Authentication has invalid/incorrect number of associated cryptographic objects !!"
            );

          }
          else
          {

            $GlobHash_h{USAGEMAPINT}{'RBA_CRYOBJ_RBPROGAUTH_E'} = {
              'numbr'  => 1,
              'arrIdx' => $GlobHash_h{USAGEMAPNUMARRENTRIES}
            };

            # if Legacy Public key configured
            if ( scalar @legPubArray_a == 1 )
            {

              push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $legPubArray_a[0];
            }
            # if legacy Symmetric key is configured
            else
            {
              push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $legSymArray_a[0];
            }

            # Increment the number of entries in the usage map array
            $GlobHash_h{USAGEMAPNUMARRENTRIES} += 1;
          } ## end else [ if ( ( scalar @legPubArray_a...))]
        } ## end elsif ( $arraySize_s == 1...)
        else
        {
          #error
          conf_process::Exit(
"ERROR ($nameAction_s): The RB Programming Authentication has invalid number of associated cryptographic objects !!"
          );
        }
      } ## end if ( $key eq 'rba_EcuSecu_RBProgAuth'...)

      # Legacy TSW Programming Authentication
      if ( $key eq 'rba_EcuSecu_TSWProgAuthLeg' )
      {

        if ( $arraySize_s == 1 )
        {

          # Check if Legacy Public key or Legacy Symmetric Key expected
          my @legPubArray_a = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'M17PUB' );

          # either Legacy public or legacy symmetric key has to be configured
          if ( scalar @legPubArray_a != 1 )
          {

            #error
            conf_process::Exit(
"ERROR ($nameAction_s): The Legacy TSW Programming Authentication has invalid/incorrect number of associated cryptographic objects !!"
            );

          }
          else
          {

            $GlobHash_h{USAGEMAPINT}{'RBA_CRYOBJ_TSWPROGAUTHLEG_E'} = {
              'numbr'  => 1,
              'arrIdx' => $GlobHash_h{USAGEMAPNUMARRENTRIES}
            };

            # Push to the main generation generation module.
            push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $legPubArray_a[0];

            # Increment the number of entries in the usage map array
            $GlobHash_h{USAGEMAPNUMARRENTRIES} += 1;
          }
        } ## end if ( $arraySize_s == 1...)
        else
        {
          #error
          conf_process::Exit(
"ERROR ($nameAction_s): The Legacy TSW Programming Authentication has invalid number of associated cryptographic objects !!"
          );
        }
      } ## end if ( $key eq 'rba_EcuSecu_TSWProgAuthLeg'...)

      # MDG1 TSW Programming Authentication
      if ( $key eq 'rba_EcuSecu_TSWProgAuthMDG1' )
      {

        # Check if certificate or legacy cryptographic objects are used
        if ( $arraySize_s == 2 )
        {

          # one Certifcate and one Object ID configuration expected as two cryptographic objects are configured
          my @certArray_a = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'CERTIF' );
          my @objArray_a  = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'OBJTID' );

          # One Certificate and one Object ID expected
          if ( ( scalar @certArray_a != 1 ) or ( scalar @objArray_a != 1 ) )
          {

            #error
            conf_process::Exit(
"ERROR ($nameAction_s): The MDG1 TSW Programming Authentication has invalid/incorrect number of associated cryptographic objects !!"
            );
          }
          else
          {
            # Check if only root certificate is configured
            if (
              $ecucCryObjsDescs_ph->{'ByName'}->{ $certArray_a[0]->{'preDefID'} }->{'rba_EcuSecu_Certificate_Class'} ne
              'rba_CryObj_Certificate_Root_e' )
            {
              conf_process::Exit(
                "ERROR ($nameAction_s): The TSW Programming Authentication expects only a root certificate !!" );
            }

            $GlobHash_h{USAGEMAPINT}{'RBA_CRYOBJ_TSWPROGAUTHMDG1_E'} = {
              'numbr'  => 2,
              'arrIdx' => $GlobHash_h{USAGEMAPNUMARRENTRIES}
            };

            # Store the corresponding predefined objects
            push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $certArray_a[0];
            push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $objArray_a[0];

            # Increment the number of entries in the usage map array
            $GlobHash_h{USAGEMAPNUMARRENTRIES} += 2;
          } ## end else [ if ( ( scalar @certArray_a...))]
        } ## end if ( $arraySize_s == 2...)
        else
        {
          #error
          conf_process::Exit(
"ERROR ($nameAction_s): The MDG1 TSW Programming Authentication has invalid number of associated cryptographic objects !!"
          );
        }
      } ## end if ( $key eq 'rba_EcuSecu_TSWProgAuthMDG1'...)

      # Signature Generation Certificate for TSW
      if ( $key eq 'rba_EcuSecu_TSWSignGen' )
      {

        # Check if both certificate and OID are configured
        if ( $arraySize_s == 2 )
        {

          # one Certifcate and one Object ID configuration expected as two cryptographic objects are configured
          my @certArray_a = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'CERTIF' );
          my @objArray_a  = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'OBJTID' );

          # One Certificate and one Object ID expected
          if ( ( scalar @certArray_a != 1 ) or ( scalar @objArray_a != 1 ) )
          {

            #error
            conf_process::Exit(
"ERROR ($nameAction_s): The TSW Signature generation has invalid/incorrect number of associated cryptographic objects !!"
            );
          }
          else
          {
            # Check if only root certificate is configured
            if (
              $ecucCryObjsDescs_ph->{'ByName'}->{ $certArray_a[0]->{'preDefID'} }->{'rba_EcuSecu_Certificate_Class'} ne
              'rba_CryObj_Certificate_Root_e' )
            {
              conf_process::Exit(
                "ERROR ($nameAction_s): The TSW Signature generation expects only a root certificate !!" );
            }

            $GlobHash_h{USAGEMAPINT}{'RBA_CRYOBJ_SIGGENTSW_E'} = {
              'numbr'  => 2,
              'arrIdx' => $GlobHash_h{USAGEMAPNUMARRENTRIES}
            };

            # Store the corresponding predefined objects
            push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $certArray_a[0];
            push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $objArray_a[0];

            # Increment the number of entries in the usage map array
            $GlobHash_h{USAGEMAPNUMARRENTRIES} += 2;
          } ## end else [ if ( ( scalar @certArray_a...))]
        } ## end if ( $arraySize_s == 2...)
        else
        {
          #error
          conf_process::Exit(
"ERROR ($nameAction_s): The TSW Signature generation has invalid number of associated cryptographic objects !!"
          );
        }
      } ## end if ( $key eq 'rba_EcuSecu_TSWSignGen'...)

      # Signature Generation Certificate for Memlay
      if ( $key eq 'rba_EcuSecu_MemlaySignGen' )
      {

        # Check if both certificate and OID are configured
        if ( $arraySize_s == 2 )
        {

          # one Certifcate and one Object ID configuration expected as two cryptographic objects are configured
          my @certArray_a = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'CERTIF' );
          my @objArray_a  = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'OBJTID' );

          # One Certificate and one Object ID expected
          if ( ( scalar @certArray_a != 1 ) or ( scalar @objArray_a != 1 ) )
          {

            #error
            conf_process::Exit(
"ERROR ($nameAction_s): The Memlay Signature generation has invalid/incorrect number of associated cryptographic objects !!"
            );
          }
          else
          {
            # Check if only root certificate is configured
            if (
              $ecucCryObjsDescs_ph->{'ByName'}->{ $certArray_a[0]->{'preDefID'} }->{'rba_EcuSecu_Certificate_Class'} ne
              'rba_CryObj_Certificate_Root_e' )
            {
              conf_process::Exit(
                "ERROR ($nameAction_s): The Memlay Signature generation expects only a root certificate !!" );
            }

            $GlobHash_h{USAGEMAPINT}{'RBA_CRYOBJ_SIGGENMEMLAY_E'} = {
              'numbr'  => 2,
              'arrIdx' => $GlobHash_h{USAGEMAPNUMARRENTRIES}
            };

            # Store the corresponding predefined objects
            push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $certArray_a[0];
            push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $objArray_a[0];

            # Increment the number of entries in the usage map array
            $GlobHash_h{USAGEMAPNUMARRENTRIES} += 2;
          } ## end else [ if ( ( scalar @certArray_a...))]
        } ## end if ( $arraySize_s == 2...)
        else
        {
          #error
          conf_process::Exit(
"ERROR ($nameAction_s): The Memlay Signature generation has invalid number of associated cryptographic objects !!"
          );
        }
      } ## end if ( $key eq 'rba_EcuSecu_MemlaySignGen'...)

      # HSM Dump User Certificate
      if ( $key eq 'rba_EcuSecu_Dump' )
      {

        # Check if only one user certificate is configured
        if ( $arraySize_s == 1 )
        {

          # Check if user certificate is configured
          my @certArray_a = GetCrypObjWithType( $value->{'rba_EcuSecu_CryptoObj'}, 'CERTIF' );

          if ( scalar @certArray_a != 1 )
          {

            #error
            conf_process::Exit(
"ERROR ($nameAction_s): The CB EcuSecu Dump has invalid/incorrect number of associated cryptographic objects !!"
            );

          }
          else
          {

            # Check if only user certificate is configured
            if (
              $ecucCryObjsDescs_ph->{'ByName'}->{ $certArray_a[0]->{'preDefID'} }->{'rba_EcuSecu_Certificate_Class'} ne
              'rba_CryObj_Certificate_User_e' )
            {
              conf_process::Exit("ERROR ($nameAction_s): The EcuSecu Dump expects only a User certificate !!");
            }

            $GlobHash_h{USAGEMAPINT}{'RBA_CRYOBJ_HSMDUMP_E'} = {
              'numbr'  => 1,
              'arrIdx' => $GlobHash_h{USAGEMAPNUMARRENTRIES}
            };

            push @{ $GlobHash_h{USAGEMAPINTARRENTRIES} }, $certArray_a[0];

            # Increment the number of entries in the usage map array
            $GlobHash_h{USAGEMAPNUMARRENTRIES} += 1;
          } ## end else [ if ( scalar @certArray_a...)]
        } ## end if ( $arraySize_s == 1...)
        else
        {
          #error
          conf_process::Exit(
            "ERROR ($nameAction_s): The EcuSecu Dump has invalid number of associated cryptographic objects !!" );

        }
      } ## end if ( $key eq 'rba_EcuSecu_Dump'...)
      $GlobHash_h{NUMUSAGEMAP}++;

      # Push to the main generation generation module.
      push @assocCryObj_a, @{ $value->{rba_EcuSecu_CryptoObj} };

      # Push to the main generation generation module.
      push ( @{ $ecucCryObjsDescs_ph->{'UsageByShortName'} },
             { $key => [ @assocCryObj_a ] }
           );

    } ## end while ( ( my $key, my $value...))

    my $loopidx_s = 0;

    # Heredoc for Usage Mapping
    $GlobHash_h{USAGEMAPSTRUCTARRAY} = << "USAGEMAPSTRUCTARRAY";
    /*Usage Mapping*/
const rba_CryObj_xUsageMap_tst rba_CryObj_xUsageMap_cast[] =
    {
USAGEMAPSTRUCTARRAY

    #generate the C structure for usage mapping
    while ( ( my $key, my $value ) = each $GlobHash_h{USAGEMAPINT} )
    {

      # required for hex generation
      $ecucCryObjsDescs_ph->{'USAGES'}{'usagemapst'}[$loopidx_s]{'usage'}  = $CryObjUsagess_h{$key};
      $ecucCryObjsDescs_ph->{'USAGES'}{'usagemapst'}[$loopidx_s]{'nument'} = $value->{'numbr'};
      $ecucCryObjsDescs_ph->{'USAGES'}{'usagemapst'}[$loopidx_s]{'arridx'} = $value->{'arrIdx'};

      $loopidx_s++;

      my $usage_s = $key . ",";
      $usage_s .= ( " " x ( 40 - length($usage_s) ) );

      my $numEntries_s = $value->{'numbr'} . ",";
      $numEntries_s .= ( " " x ( 4 - length($numEntries_s) ) );

      my $arrIdx_s = $value->{'arrIdx'};
      $arrIdx_s .= ( " " x ( 2 - length($arrIdx_s) ) );

      $GlobHash_h{USAGEMAPSTRUCTARRAY} .= << "USAGEMAPSTRUCTARRAY";
        {$usage_s $numEntries_s $arrIdx_s},
USAGEMAPSTRUCTARRAY
    } ## end while ( ( my $key, my $value...))

    # remove the last "," and \n
    chop( $GlobHash_h{USAGEMAPSTRUCTARRAY} );
    chop( $GlobHash_h{USAGEMAPSTRUCTARRAY} );

    # Heredoc for Usage Mapping
    $GlobHash_h{USAGEMAPSTRUCTARRAY} .= << "USAGEMAPSTRUCTARRAY";

    };
USAGEMAPSTRUCTARRAY

    $GlobHash_h{USAGEMAPARRENTRIES} = << "USAGEMAPARRENTRIES";
/*Usage Mapping Array of cryptographic Objects */
const rba_CryObj_xUsageMapArrayType_tst rba_CryObj_xUsageMapCryObj_cast[] =
    {
USAGEMAPARRENTRIES

    my %TypeNumMap_h;

    # Create a more usable hash for usage mapping
    while ( ( my $key, my $value ) = each %CryObjTypes_h )
    {

      $TypeNumMap_h{ $value->{ObjectType} } = $value->{Id};
    }

    $loopidx_s = 0;

    # generate the array of cryptographic objects corresponding to the usage mapping
    foreach my $arrElem_s ( @{ $GlobHash_h{USAGEMAPINTARRENTRIES} } )
    {

      # Get the user defined number for the cryptographic objects
      my @userIdNum_a =
        grep { /^rba_EcuSecu_.*_IdNum$/ }
        keys %{ $ecucCryObjsDescs_ph->{'ByName'}->{ $arrElem_s->{'preDefID'} } };

      my $userIdNum_s = $ecucCryObjsDescs_ph->{'ByName'}->{ $arrElem_s->{'preDefID'} }->{ $userIdNum_a[0] };

      $ecucCryObjsDescs_ph->{'USAGES'}{'usagemaparr'}[$loopidx_s]{'userId'} = $userIdNum_s;
      $ecucCryObjsDescs_ph->{'USAGES'}{'usagemaparr'}[$loopidx_s]{'CryTyp'} =
      $TypeNumMap_h{ $arrElem_s->{'type'} };

      $loopidx_s++;

      $userIdNum_s = $userIdNum_s . ",";
      $userIdNum_s .= ( " " x ( 10 - length($userIdNum_s) ) );

      my $cryObjType_s = $arrElem_s->{'type'};
      $cryObjType_s .= ( " " x ( 40 - length($cryObjType_s) ) );

      $GlobHash_h{USAGEMAPARRENTRIES} .= << "USAGEMAPARRENTRIES";
        {$userIdNum_s $cryObjType_s},
USAGEMAPARRENTRIES
    } ## end foreach my $arrElem_s ( @{ ...})

    # remove the last "," and \n
    chop( $GlobHash_h{USAGEMAPARRENTRIES} );
    chop( $GlobHash_h{USAGEMAPARRENTRIES} );

    # Heredoc for Usage Mapping
    $GlobHash_h{USAGEMAPARRENTRIES} .= << "USAGEMAPARRENTRIES";

    };
USAGEMAPARRENTRIES

    $ecucCryObjsDescs_ph->{'USAGES'}{'NUMUSAGEMAP'} = $GlobHash_h{NUMUSAGEMAP};
  } ## end if ( exists $ecucCryObjsDescs_ph...)

  my $usageMapStruc_h = '&rba_CryObj_xUsageMap_cast';
  my $usageMapArr_h   = '&rba_CryObj_xUsageMapCryObj_cast';

  # If no usage mapping is configured
  if ( $GlobHash_h{NUMUSAGEMAP} == 0 )
  {

    $GlobHash_h{USAGEMAPSTRUCTARRAY} = '';
    $GlobHash_h{USAGEMAPARRENTRIES}  = '';
    $usageMapStruc_h                 = 'NULL_PTR';
    $usageMapArr_h                   = 'NULL_PTR';
  }

  # --------------------------------------------------CRC32 Digest-------------------------------------------

  $GlobHash_h{CRC32DIGEST} = << "CRC32DIGEST";
const uint32 rba_CryObj_xCrc32Digest_u32 = 0xCC32CC32; /* CRC32 Digest */

CRC32DIGEST

  # --------------------------------------------------Master Array-------------------------------------------

  # This Heredoc will be the main EcuSecu configuration
  $GlobHash_h{HOSTMASTERARRAY} = << "HOSTMASTERARRAY";
/*EcuSecu configuration structure on HSM0 sector. This is not the same as the EcuSecuSrv configuration on EcuSecuSrv Sector*/
const rba_EcuSecuHSM_xConfig_tst rba_EcuSecuHSM_xConfig_cs =
{
    /* stFlags_b8 */
    /* bit0: HSM frequency exists    :   1 : YES       */
    /* bit1: RTTD Supported          :   1 : YES       */
    /* bit2: Reset Supported         :   1 : YES       */
    /* bit3: SHE Supported           :   1 : YES       */
    /* bit4: Switchover              :   1 : YES       */
    $HSMFlags_s,

    /* nrCryObjs_u8 */
    NUMBER_CRYOBJS,

    /* nrUsageMapping_u8 */
    $GlobHash_h{NUMUSAGEMAP},

    /* xUnused2_u8 */
    0,
    /*Maximum time for HSM Wait in RAM */
    $RAMOSWait_s,

    /*RTTD related Configuration*/
    {
        /*Block Size*/
        $RTTDBlockSize_s,
        /*RTTD Debounce */
        $RTTDDebounce_s,
        /*RTTD Delay*/
        $RTTDDelay_s
    },

    $usageMapStruc_h,
    $usageMapArr_h,
    &rba_CryObj_xCrc32Digest_u32,

    /* rba_EcuSecu_CryObjs */
    {
HOSTMASTERARRAY

  # Loop through the configured objects in the defined order of @ArrangeObjId_a
  foreach my $ArrangeObjId_s (@ArrangeObjId_a)
  {

    # Check if the object ID is configured
    if ( exists $ecucCryObjsDescs_ph->{'ByName'}->{$ArrangeObjId_s} )
    {

      # Get the type of the cryptographic object
      my $CryObjType_s = $ecucCryObjsDescs_ph->{'ByName'}->{$ArrangeObjId_s}->{'rba_EcuSecu_ObjectType'};

      # Get the hash for the particular cryptographic object
      my $CryObj_ph = $ecucCryObjsDescs_ph->{'ByName'}->{$ArrangeObjId_s};

      # get the global common id for the enum value
      my $GlobalId_s = $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID};

     # ---------------------------MEDC17 Public Keys--------------------------------------------------------------------

      # Handle the MEDC17 Public keys
      if ( $CryObjType_s eq 'RBA_CRYOBJ_MEDC17_PUBLICKEY_E' )
      {

        # User defined Name
        my $userdefname_s     = $CryObj_ph->{'rba_EcuSecu_PubKey_Name'};
        my $AliasUsrDefName_s = "ALIAS_" . $CryObj_ph->{'rba_EcuSecu_PubKey_Name'};

        $userdefname_s     = RemWhiteSpacesToUppercase( $userdefname_s,     'MX17PUBKEY' );
        $AliasUsrDefName_s = RemWhiteSpacesToUppercase( $AliasUsrDefName_s, 'MX17PUBKEY' );

        my ( $ModulusString_s, $Len_s ) = CreateCstyleArray(
          $CryObj_ph->{'rba_EcuSecu_Modulus'},
          $ArrangeObjId_h{ $CryObj_ph->{'rba_EcuSecu_PubKey_PreDefObj'} }{DataLength},
          $nameAction_s,
          $CryObj_ph->{'rba_EcuSecu_PublicKey__KEY'},
          "Public Key Modulus"
        );

        # Add the configuration to the common struture
        $GlobHash_h{HOSTMASTERARRAY} .= << "HOSTMASTERARRAY";
        /* $GlobHash_h{TOTALCONFGUREDCRYTOOBJS} */
        {
            /*$userdefname_s */
            $CryObj_ph->{'rba_EcuSecu_PubKey_PreDefObj'},
            $CryObjType_s,
            &(rba_CryObj_xPubKey_acs[$GlobHash_h{TOTALPUBCRYTOOBJS}])
        },
HOSTMASTERARRAY

        # Add MEDC17 Public Keys specific configuration
        $GlobHash_h{PUBKEYPROPARRAY} .= << "PUBKEYPROPARRAY";
    /* $userdefname_s */
    {
        $CryObj_ph->{'rba_EcuSecu_Exponent'},
        $CryObj_ph->{'rba_EcuSecu_PubKey_IdNum'},
        $Len_s,
        &(xPubKeyModulus${GlobHash_h{TOTALPUBCRYTOOBJS}}_au8[0])
    },
PUBKEYPROPARRAY

        # Add arrays for the Public Key modulus
        $GlobHash_h{HOSTDATAARRAYS} .= << "HOSTDATAARRAYS";
/* $userdefname_s Public Key Modulus */
const uint8 xPubKeyModulus${GlobHash_h{TOTALPUBCRYTOOBJS}}_au8[$Len_s] =
{
    $ModulusString_s
};
HOSTDATAARRAYS

        # Declarations for the entries in $DataContentArray_s
        $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "HOSTHEADERDECLARATIONS";
/* $userdefname_s Public Key Modulus */
extern const uint8 xPubKeyModulus${GlobHash_h{TOTALPUBCRYTOOBJS}}_au8[$Len_s];

HOSTHEADERDECLARATIONS

        # Push to the hex generation module.
        push(
          @{ $ecucCryObjsDescs_ph->{'ByOrder'} },
          {
            'CRYPTOBJS' => {
              'rba_EcuSecu_PreDefObjID'  => $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID},
              'rba_EcuSecu_ObjectTypeId' => $CryObj_ph->{'rba_EcuSecu_ObjectTypeId'},
            },

            'PROPERTIES' => {
              'type'                     => $ArrangeObjId_h{$ArrangeObjId_s}{Type},
              'rba_EcuSecu_IdNum'        => $CryObj_ph->{'rba_EcuSecu_PubKey_IdNum'},
              'rba_EcuSecu_Name'         => $CryObj_ph->{'rba_EcuSecu_PubKey_Name'},
              'rba_EcuSecu_PreDefObj'    => $CryObj_ph->{'rba_EcuSecu_PubKey_PreDefObj'},
              'rba_EcuSecu_KEY'          => $CryObj_ph->{'rba_EcuSecu_PublicKey__KEY'},
              'rba_EcuSecu_Type'         => "MX17 Legacy Public Key",
              'rba_EcuSecu_ObjectType'   => $CryObj_ph->{'rba_EcuSecu_ObjectType'},
              'rba_EcuSecu_ObjectPropNr' => $GlobHash_h{TOTALPUBCRYTOOBJS},

              'rba_EcuSecu_Exponent' => $CryObj_ph->{'rba_EcuSecu_Exponent'},
              'rba_EcuSecu_Modulus'  => $CryObj_ph->{'rba_EcuSecu_Modulus'}
            },
          },
        );

        # Generate enum and length information for the header file
        # make an entry for the user defined object in the enum
        $GlobHash_h{USERDEFOBJSENUM} .= << "USERDEFOBJSENUM";
    $userdefname_s = $CryObj_ph->{'rba_EcuSecu_PubKey_IdNum'},
USERDEFOBJSENUM

        # make an entry for the alias of user defined object in the enum
        $GlobHash_h{CRYOBJ_ALIASUSRDEF} .= << "CRYOBJ_ALIASUSRDEF";
    $AliasUsrDefName_s = $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID},
CRYOBJ_ALIASUSRDEF

        $GlobHash_h{USERDEFOBJLENSENUM} .= << "USERDEFOBJLENSENUM";
// Data length for $userdefname_s
#define RBA_CRYOBJ_${userdefname_s}_LEN  $ArrangeObjId_h{$CryObj_ph->{'rba_EcuSecu_PubKey_PreDefObj'}}{DataLength}
USERDEFOBJLENSENUM

        # Total MEDC17 Public Key objects
        $GlobHash_h{TOTALPUBCRYTOOBJS}++;

      }    # if($CryObjType_s eq 'RBA_CRYOBJ_MEDC17_PUBLICKEY_E')

     # ---------------------------MEDC17 Public Keys End----------------------------------------------------------------

     # ---------------------------AES Keys------------------------------------------------------------------------------

      # Handle the AES keys
      if ( $CryObjType_s eq 'RBA_CRYOBJ_AESKEY_E' )
      {

        # User defined Name
        my $userdefname_s     = $CryObj_ph->{'rba_EcuSecu_AES_Name'};
        my $AliasUsrDefName_s = "ALIAS_" . $CryObj_ph->{'rba_EcuSecu_AES_Name'};

        $userdefname_s     = RemWhiteSpacesToUppercase( $userdefname_s,     'AESKEY' );
        $AliasUsrDefName_s = RemWhiteSpacesToUppercase( $AliasUsrDefName_s, 'AESKEY' );

        my $AESTestValPtr_s;

        if ( exists $CryObj_ph->{'rba_EcuSecu_AES_TestString'} )
        {
          my ( $AESTestString_s, $Len_s ) = CreateCstyleArray(
            $CryObj_ph->{'rba_EcuSecu_AES_TestString'},
            $ArrangeObjId_h{ $CryObj_ph->{'rba_EcuSecu_AES_PreDefObj'} }{DataLength},
            $nameAction_s,
            $CryObj_ph->{'rba_EcuSecu_AES_Keys__KEY'},
            "AES Test String"
          );

          # create AES Test Key data arrays
          $GlobHash_h{HOSTDATAARRAYS} .= << "MISC_ARRAY";
/* $userdefname_s AES Test Key content */
const uint8 xAESTestKey${GlobHash_h{TOTALAESCRYTOOBJS}}_au8[$Len_s] =
{
    $AESTestString_s
};
MISC_ARRAY

          # declarations for AES Test Key data array
          $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "DECLARATIONS";
/* $userdefname_s AES Test Key content */
extern const uint8 xAESTestKey${GlobHash_h{TOTALAESCRYTOOBJS}}_au8[$Len_s];

DECLARATIONS

          $AESTestValPtr_s = "&(xAESTestKey${GlobHash_h{TOTALAESCRYTOOBJS}}_au8[0])";
        } ## end if ( exists $CryObj_ph...)
        else
        {
          $AESTestValPtr_s = "NULL_PTR";
        }

        # Add the configuration to the common structure
        $GlobHash_h{HOSTMASTERARRAY} .= << "HOSTMASTERARRAY";
        /* $GlobHash_h{TOTALCONFGUREDCRYTOOBJS} */
        {
            /*$userdefname_s */
            $CryObj_ph->{'rba_EcuSecu_AES_PreDefObj'},
            $CryObjType_s,
            &(rba_CryObj_xAES_acs[$GlobHash_h{TOTALAESCRYTOOBJS}])
        },
HOSTMASTERARRAY

        # Add AES specific configuration
        $GlobHash_h{AESKEYPROPARRAY} .= << "AESKEYPROPARRAY";
    /* $userdefname_s */
    {
        $CryObj_ph->{'rba_EcuSecu_AES_AlgoIdent'},
        $CryObj_ph->{'rba_EcuSecu_AES_CheckMode'},
        $CryObj_ph->{'rba_EcuSecu_AES_IdNum'},
        $CryObj_ph->{'rba_EcuSecu_AES_MasterKey'},
        $CryObj_ph->{'rba_EcuSecu_AES_EncrKey'},
        $AESTestValPtr_s
    },
AESKEYPROPARRAY

        # Push to the hex generation module.
        push(
          @{ $ecucCryObjsDescs_ph->{'ByOrder'} },
          {
            'CRYPTOBJS' => {
              'rba_EcuSecu_PreDefObjID'  => $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID},
              'rba_EcuSecu_ObjectTypeId' => $CryObj_ph->{'rba_EcuSecu_ObjectTypeId'},
            },

            'PROPERTIES' => {
              'type'                     => $ArrangeObjId_h{$ArrangeObjId_s}{Type},
              'rba_EcuSecu_IdNum'        => $CryObj_ph->{'rba_EcuSecu_AES_IdNum'},
              'rba_EcuSecu_Name'         => $CryObj_ph->{'rba_EcuSecu_AES_Name'},
              'rba_EcuSecu_PreDefObj'    => $CryObj_ph->{'rba_EcuSecu_AES_PreDefObj'},
              'rba_EcuSecu_KEY'          => $CryObj_ph->{'rba_EcuSecu_AES_Keys__KEY'},
              'rba_EcuSecu_Type'         => "AES Key",
              'rba_EcuSecu_ObjectType'   => $CryObj_ph->{'rba_EcuSecu_ObjectType'},
              'rba_EcuSecu_ObjectPropNr' => $GlobHash_h{TOTALAESCRYTOOBJS},

              'rba_EcuSecu_AES_AlgoIdent'   => $CryObj_ph->{'rba_EcuSecu_AES_AlgoIdent'},
              'rba_EcuSecu_AES_AlgoIdentId' => $CryObj_ph->{'rba_EcuSecu_AES_AlgoIdentId'},
              'rba_EcuSecu_AES_MasterKey'   => $CryObj_ph->{'rba_EcuSecu_AES_MasterKey'},
              'rba_EcuSecu_AES_MasterKeyId' =>
                $ArrangeObjId_h{ $CryObj_ph->{'rba_EcuSecu_AES_MasterKey'} }{GlobalCommonID},
              'rba_EcuSecu_AES_CheckMode'   => $CryObj_ph->{'rba_EcuSecu_AES_CheckMode'},
              'rba_EcuSecu_AES_CheckModeId' => $CryObj_ph->{'rba_EcuSecu_AES_CheckModeId'},
              'rba_EcuSecu_AES_EncrKey'     => $CryObj_ph->{'rba_EcuSecu_AES_EncrKey'},
              'rba_EcuSecu_AES_EncrKeyId' => $ArrangeObjId_h{ $CryObj_ph->{'rba_EcuSecu_AES_EncrKey'} }{GlobalCommonID},
              'rba_EcuSecu_AES_TestString' => $CryObj_ph->{'rba_EcuSecu_AES_TestString'},
              'rba_EcuSecu_PavChoice'      => $CryObj_ph->{'rba_EcuSecu_AES_PavChoice'},
              'rba_EcuSecu_PavString'      => $CryObj_ph->{'rba_EcuSecu_AES_PavString'}
            },
          },
        );

        # Generate enum and length information for the header file
        # make an entry for the user defined object in the enum
        $GlobHash_h{USERDEFOBJSENUM} .= << "USERDEFOBJSENUM";
    $userdefname_s = $CryObj_ph->{'rba_EcuSecu_AES_IdNum'},
USERDEFOBJSENUM

        # make an entry for the alias of user defined object in the enum
        $GlobHash_h{CRYOBJ_ALIASUSRDEF} .= << "CRYOBJ_ALIASUSRDEF";
    $AliasUsrDefName_s = $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID},
CRYOBJ_ALIASUSRDEF

        $GlobHash_h{USERDEFOBJLENSENUM} .= << "USERDEFOBJLENSENUM";
// Data length for $userdefname_s. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_${userdefname_s}_LEN  $ArrangeObjId_h{$CryObj_ph->{'rba_EcuSecu_AES_PreDefObj'}}{DataLength}
USERDEFOBJLENSENUM

        # Total AES objects
        $GlobHash_h{TOTALAESCRYTOOBJS}++;

      }    # if($CryObjType_s eq 'RBA_CRYOBJ_AESKEY_E')

     # ---------------------------AES Keys End -------------------------------------------------------------------------

     # ---------------------------Certificates--------------------------------------------------------------------------
     # Handle the certificates
      if ( $CryObjType_s eq 'RBA_CRYOBJ_CERTIFICATE_E' )
      {

        # User defined Name
        my $userdefname_s     = $CryObj_ph->{'rba_EcuSecu_Certificate_Name'};
        my $AliasUsrDefName_s = "ALIAS_" . $CryObj_ph->{'rba_EcuSecu_Certificate_Name'};

        $userdefname_s     = RemWhiteSpacesToUppercase( $userdefname_s,     'CERT' );
        $AliasUsrDefName_s = RemWhiteSpacesToUppercase( $AliasUsrDefName_s, 'CERT' );

        # Convert the certificate from ASCII to HEX
        my $CertificateSubject_s = Ascii_to_hex( $CryObj_ph->{'rba_EcuSecu_Certificate_Subject'} );

        my ( $CertSubject_s, $SubLen_s ) = CreateCstyleArray(
          $CertificateSubject_s, 0, 0,
          $CryObj_ph->{'rba_EcuSecu_Certificate__KEY'},
          "Certificate Subject"
        );

        my ( $CertCont_s, $ConLen_s ) = CreateCstyleArray(
          $CryObj_ph->{'rba_EcuSecu_Certificate_Cont'},
          0, 0,
          $CryObj_ph->{'rba_EcuSecu_Certificate__KEY'},
          "Certificate Content"
        );

        # Add the configuration to the common structure
        $GlobHash_h{HOSTMASTERARRAY} .= << "HOSTMASTERARRAY";
        /* $GlobHash_h{TOTALCONFGUREDCRYTOOBJS}*/
        {
            /*$userdefname_s */
            $CryObj_ph->{'rba_EcuSecu_Certificate_PreDefObj'},
            $CryObjType_s,
            &(rba_CryObj_xCert_acs[$GlobHash_h{TOTALCERTCRYTOOBJS}])
        },
HOSTMASTERARRAY

        # Add certificate specific configuration
        $GlobHash_h{CERTPROPARRAY} .= << "CERTPROPARRAY";
    /* $userdefname_s */
    {
        $SubLen_s,
        $CryObj_ph->{'rba_EcuSecu_Certificate_IdNum'},
        &(xCertSubject${GlobHash_h{TOTALCERTCRYTOOBJS}}_au8[0]),
        $ConLen_s,
        &(xCertContent${GlobHash_h{TOTALCERTCRYTOOBJS}}_au8[0]),
        $CryObj_ph->{'rba_EcuSecu_Certificate_Class'}
    },
CERTPROPARRAY

        # Add arrays for the certificate and the subject
        $GlobHash_h{HOSTDATAARRAYS} .= << "HOSTDATAARRAYS";
/* $userdefname_s certificate subject */
const uint8 xCertSubject${GlobHash_h{TOTALCERTCRYTOOBJS}}_au8[$SubLen_s] =
{
    $CertSubject_s
};

/* $userdefname_s certificate content */
const uint8 xCertContent${GlobHash_h{TOTALCERTCRYTOOBJS}}_au8[$ConLen_s] =
{
    $CertCont_s
};
HOSTDATAARRAYS

        # Declarations for the entries in $DataContentArray_s
        $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "HOSTHEADERDECLARATIONS";
/* $userdefname_s certificate subject */
extern const uint8 xCertSubject${GlobHash_h{TOTALCERTCRYTOOBJS}}_au8[$SubLen_s];

/* $userdefname_s certificate content */
extern const uint8 xCertContent${GlobHash_h{TOTALCERTCRYTOOBJS}}_au8[$ConLen_s];

HOSTHEADERDECLARATIONS

        # Push to the hex generation module.
        push(
          @{ $ecucCryObjsDescs_ph->{'ByOrder'} },
          {
            'CRYPTOBJS' => {
              'rba_EcuSecu_PreDefObjID'  => $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID},
              'rba_EcuSecu_ObjectTypeId' => $CryObj_ph->{'rba_EcuSecu_ObjectTypeId'},
            },

            'PROPERTIES' => {
              'type'                     => $ArrangeObjId_h{$ArrangeObjId_s}{Type},
              'rba_EcuSecu_IdNum'        => $CryObj_ph->{'rba_EcuSecu_Certificate_IdNum'},
              'rba_EcuSecu_Name'         => $CryObj_ph->{'rba_EcuSecu_Certificate_Name'},
              'rba_EcuSecu_PreDefObj'    => $CryObj_ph->{'rba_EcuSecu_Certificate_PreDefObj'},
              'rba_EcuSecu_KEY'          => $CryObj_ph->{'rba_EcuSecu_Certificate__KEY'},
              'rba_EcuSecu_Type'         => "Certificate",
              'rba_EcuSecu_ObjectPropNr' => $GlobHash_h{TOTALCERTCRYTOOBJS},

              'rba_EcuSecu_Certificate_Cont'    => $CryObj_ph->{'rba_EcuSecu_Certificate_Cont'},
              'rba_EcuSecu_Certificate_Subject' => $CryObj_ph->{'rba_EcuSecu_Certificate_Subject'},
              'rba_EcuSecu_Certificate_Class'   => $CryObj_ph->{'rba_EcuSecu_Certificate_Class'},
              'rba_EcuSecu_Certificate_ClassId' => $CryObj_ph->{'rba_EcuSecu_Certificate_ClassId'}
            },
          },
        );

        # Generate enum and length information for the header file
        # make an entry for the user defined object in the enum
        $GlobHash_h{USERDEFOBJSENUM} .= << "USERDEFOBJSENUM";
    $userdefname_s = $CryObj_ph->{'rba_EcuSecu_Certificate_IdNum'},
USERDEFOBJSENUM

        # make an entry for the alias of user defined object in the enum
        $GlobHash_h{CRYOBJ_ALIASUSRDEF} .= << "CRYOBJ_ALIASUSRDEF";
    $AliasUsrDefName_s = $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID},
CRYOBJ_ALIASUSRDEF

        $GlobHash_h{USERDEFOBJLENSENUM} .= << "USERDEFOBJLENSENUM";
//     $userdefname_s subject length
#define RBA_CRYOBJ_${userdefname_s}_SUBJECT_LEN  $SubLen_s
//     $userdefname_s certificate length
#define RBA_CRYOBJ_${userdefname_s}_CERT_LEN  $ConLen_s
USERDEFOBJLENSENUM

        # Total Certificate objects
        $GlobHash_h{TOTALCERTCRYTOOBJS}++;

      }    # if($CryObjType_s eq 'RBA_CRYOBJ_CERTIFICATE_E')

     # ---------------------------Certificates End----------------------------------------------------------------------

     # ---------------------------MEDC17 Symmetric Keys-----------------------------------------------------------------

      # Handle the MEDC17 Symmetric keys
      if ( $CryObjType_s eq 'RBA_CRYOBJ_MEDC17_SYMMETKEY_E' )
      {

        # User defined Name
        my $userdefname_s     = $CryObj_ph->{'rba_EcuSecu_SymmKey_Name'};
        my $AliasUsrDefName_s = "ALIAS_" . $CryObj_ph->{'rba_EcuSecu_SymmKey_Name'};

        $userdefname_s     = RemWhiteSpacesToUppercase( $userdefname_s,     'SYMMKEY' );
        $AliasUsrDefName_s = RemWhiteSpacesToUppercase( $AliasUsrDefName_s, 'SYMMKEY' );

        my ( $ModulusString_s, $Len_s ) = CreateCstyleArray(
          $CryObj_ph->{'rba_EcuSecu_Modulus'},
          $ArrangeObjId_h{ $CryObj_ph->{'rba_EcuSecu_SymmKey_PreDefObj'} }{DataLength},
          $nameAction_s,
          $CryObj_ph->{'rba_EcuSecu_SymmetricKey__KEY'},
          "Symmetic Key Modulus"
        );

        # Add the configuration to the common structure
        $GlobHash_h{HOSTMASTERARRAY} .= << "HOSTMASTERARRAY";
        /* $GlobHash_h{TOTALCONFGUREDCRYTOOBJS} */
        {
            /*$userdefname_s */
            $CryObj_ph->{'rba_EcuSecu_SymmKey_PreDefObj'},
            $CryObjType_s,
            &(rba_CryObj_xSymmKey_acs[$GlobHash_h{TOTALSYMMCRYTOOBJS}])
        },
HOSTMASTERARRAY

        # Add symmetric key specific configuration
        $GlobHash_h{SYMMPROPARRAY} .= << "SYMMPROPARRAY";
    /* $userdefname_s */
    {
        $CryObj_ph->{'rba_EcuSecu_Exponent'},
        $CryObj_ph->{'rba_EcuSecu_SymmKey_IdNum'},
        $Len_s,
        &(xSymmKeyModulus${GlobHash_h{TOTALSYMMCRYTOOBJS}}_au8[0])
    },
SYMMPROPARRAY

        # Add arrays for the Symmetric Key Modulus
        $GlobHash_h{HOSTDATAARRAYS} .= << "HOSTDATAARRAYS";
/* $userdefname_s Symmetric Key Modulus */
const uint8 xSymmKeyModulus${GlobHash_h{TOTALSYMMCRYTOOBJS}}_au8[$Len_s] =
{
    $ModulusString_s
};
HOSTDATAARRAYS

        # Declarations for the entries in $DataContentArray_s
        $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "HOSTHEADERDECLARATIONS";
/* $userdefname_s Symmetric Key Modulus */
extern const uint8 xSymmKeyModulus${GlobHash_h{TOTALSYMMCRYTOOBJS}}_au8[$Len_s];

HOSTHEADERDECLARATIONS

        # Push to the hex generation module.
        push(
          @{ $ecucCryObjsDescs_ph->{'ByOrder'} },
          {
            'CRYPTOBJS' => {
              'rba_EcuSecu_PreDefObjID'  => $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID},
              'rba_EcuSecu_ObjectTypeId' => $CryObj_ph->{'rba_EcuSecu_ObjectTypeId'},
            },

            'PROPERTIES' => {
              'type'                     => $ArrangeObjId_h{$ArrangeObjId_s}{Type},
              'rba_EcuSecu_IdNum'        => $CryObj_ph->{'rba_EcuSecu_SymmKey_IdNum'},
              'rba_EcuSecu_Name'         => $CryObj_ph->{'rba_EcuSecu_SymmKey_Name'},
              'rba_EcuSecu_PreDefObj'    => $CryObj_ph->{'rba_EcuSecu_SymmKey_PreDefObj'},
              'rba_EcuSecu_KEY'          => $CryObj_ph->{'rba_EcuSecu_SymmetricKey__KEY'},
              'rba_EcuSecu_Type'         => "Symmetric Key",
              'rba_EcuSecu_ObjectPropNr' => $GlobHash_h{TOTALSYMMCRYTOOBJS},

              'rba_EcuSecu_ModulusEnc' => $CryObj_ph->{'rba_EcuSecu_ModulusEnc'},
              'rba_EcuSecu_Exponent'   => $CryObj_ph->{'rba_EcuSecu_Exponent'},
              'rba_EcuSecu_Modulus'    => $CryObj_ph->{'rba_EcuSecu_Modulus'}
            },
          },
        );

        # Generate enum and length information for the header file
        # make an entry for the user defined object in the enum
        $GlobHash_h{USERDEFOBJSENUM} .= << "USERDEFOBJSENUM";
    $userdefname_s = $CryObj_ph->{'rba_EcuSecu_SymmKey_IdNum'},
USERDEFOBJSENUM

        # make an entry for the alias of user defined object in the enum
        $GlobHash_h{CRYOBJ_ALIASUSRDEF} .= << "CRYOBJ_ALIASUSRDEF";
    $AliasUsrDefName_s = $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID},
CRYOBJ_ALIASUSRDEF

        $GlobHash_h{USERDEFOBJLENSENUM} .= << "USERDEFOBJLENSENUM";
// Data length for $userdefname_s
#define RBA_CRYOBJ_${userdefname_s}_LEN  $ArrangeObjId_h{$CryObj_ph->{'rba_EcuSecu_SymmKey_PreDefObj'}}{DataLength}
USERDEFOBJLENSENUM

        # TotalMEDC17 Symmetric Key objects
        $GlobHash_h{TOTALSYMMCRYTOOBJS}++;

      }    # if($CryObjType_s eq 'RBA_CRYOBJ_MEDC17_SYMMETKEY_E')

     # ---------------------------MEDC17 Symmetric Keys End-------------------------------------------------------------

    # ---------------------------Object Identifiers---------------------------------------------------------------------

      # Handle the Object Identifiers
      if ( $CryObjType_s eq 'RBA_CRYOBJ_OBJECT_IDENTIFIER_E' )
      {

        # User defined Name
        my $userdefname_s     = $CryObj_ph->{'rba_EcuSecu_OID_Name'};
        my $AliasUsrDefName_s = "ALIAS_" . $CryObj_ph->{'rba_EcuSecu_OID_Name'};

        $userdefname_s     = RemWhiteSpacesToUppercase( $userdefname_s,     'OID' );
        $AliasUsrDefName_s = RemWhiteSpacesToUppercase( $AliasUsrDefName_s, 'OID' );

        my ( $OIDCont_s, $Len_s ) = CreateCstyleArray(
          $CryObj_ph->{'rba_EcuSecu_OID_Packed'},
          0, 0,
          $CryObj_ph->{'rba_EcuSecu_OID__KEY'},
          "Packed form of OID"
        );

        # Add the configuration to the common structure
        $GlobHash_h{HOSTMASTERARRAY} .= << "HOSTMASTERARRAY";
        /* $GlobHash_h{TOTALCONFGUREDCRYTOOBJS} */
        {
            /*$userdefname_s */
            $CryObj_ph->{'rba_EcuSecu_OID_PreDefObj'},
            $CryObjType_s,
            &(rba_CryObj_xOID_acs[$GlobHash_h{TOTALOIDCRYTOOBJS}])
        },
HOSTMASTERARRAY

        # OID specific properties array
        $GlobHash_h{OIDPROPARRAY} .= << "OIDPROPARRAY";
    /* $userdefname_s */
    {
        $Len_s,
        $CryObj_ph->{'rba_EcuSecu_OID_IdNum'},
        &(xOIDCoded${GlobHash_h{TOTALOIDCRYTOOBJS}}_au8[0])
    },
OIDPROPARRAY

        # Add data arrays for the OID coded string
        $GlobHash_h{HOSTDATAARRAYS} .= << "HOSTDATAARRAYS";
/* $userdefname_s OID coded*/
const uint8 xOIDCoded${GlobHash_h{TOTALOIDCRYTOOBJS}}_au8[$Len_s] =
{
    $OIDCont_s
};
HOSTDATAARRAYS

        # declarations for the arrays added at $DataContentArray_s
        $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "HOSTHEADERDECLARATIONS";
/* $userdefname_s OID coded*/
extern const uint8 xOIDCoded${GlobHash_h{TOTALOIDCRYTOOBJS}}_au8[$Len_s];

HOSTHEADERDECLARATIONS

        # Push to the hex generation module.
        push(
          @{ $ecucCryObjsDescs_ph->{'ByOrder'} },
          {
            'CRYPTOBJS' => {
              'rba_EcuSecu_PreDefObjID'  => $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID},
              'rba_EcuSecu_ObjectTypeId' => $CryObj_ph->{'rba_EcuSecu_ObjectTypeId'},
            },

            'PROPERTIES' => {
              'type'                     => $ArrangeObjId_h{$ArrangeObjId_s}{Type},
              'rba_EcuSecu_IdNum'        => $CryObj_ph->{'rba_EcuSecu_OID_IdNum'},
              'rba_EcuSecu_Name'         => $CryObj_ph->{'rba_EcuSecu_OID_Name'},
              'rba_EcuSecu_PreDefObj'    => $CryObj_ph->{'rba_EcuSecu_OID_PreDefObj'},
              'rba_EcuSecu_KEY'          => $CryObj_ph->{'rba_EcuSecu_OID__KEY'},
              'rba_EcuSecu_Type'         => "Object Identifier",
              'rba_EcuSecu_ObjectPropNr' => $GlobHash_h{TOTALOIDCRYTOOBJS},

              'rba_EcuSecu_OID_Packed' => $CryObj_ph->{'rba_EcuSecu_OID_Packed'},
              'rba_EcuSecu_OID_Dotted' => $CryObj_ph->{'rba_EcuSecu_OID_Dotted'}
            },
          },
        );

        # Generate enum and length information for the header file
        # make an entry for the user defined object in the enum
        $GlobHash_h{USERDEFOBJSENUM} .= << "USERDEFOBJSENUM";
    $userdefname_s = $CryObj_ph->{'rba_EcuSecu_OID_IdNum'},
USERDEFOBJSENUM

        # make an entry for the alias of user defined object in the enum
        $GlobHash_h{CRYOBJ_ALIASUSRDEF} .= << "CRYOBJ_ALIASUSRDEF";
    $AliasUsrDefName_s = $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID},
CRYOBJ_ALIASUSRDEF

        $GlobHash_h{USERDEFOBJLENSENUM} .= << "USERDEFOBJLENSENUM";
// Data length for $userdefname_s
#define RBA_CRYOBJ_${userdefname_s}_LEN  $Len_s
USERDEFOBJLENSENUM

        # Total OID objects
        $GlobHash_h{TOTALOIDCRYTOOBJS}++;
      }    # if($CryObjType_s eq 'RBA_CRYOBJ_OBJECT_IDENTIFIER_E')

    # ---------------------------Object Identifiers End-----------------------------------------------------------------

     # ---------------------------RSA Keys------------------------------------------------------------------------------

      # Handle the RSA Keys
      if ( $CryObjType_s eq 'RBA_CRYOBJ_RSAKEY_E' )
      {

        # User defined Name
        my $userdefname_s     = $CryObj_ph->{'rba_EcuSecu_RSA_Name'};
        my $AliasUsrDefName_s = "ALIAS_" . $CryObj_ph->{'rba_EcuSecu_RSA_Name'};

        $userdefname_s     = RemWhiteSpacesToUppercase( $userdefname_s,     'RSAPUBKEY' );
        $AliasUsrDefName_s = RemWhiteSpacesToUppercase( $AliasUsrDefName_s, 'RSAPUBKEY' );

        my ( $RSACont_s, $ConLen_s ) = CreateCstyleArray(
          $CryObj_ph->{'rba_EcuSecu_RSA_KeyString'},
          $ArrangeObjId_h{ $CryObj_ph->{'rba_EcuSecu_RSA_PreDefObj'} }{DataLength},
          $nameAction_s, $CryObj_ph->{'rba_EcuSecu_RSA_Keys__KEY'},
          "RSA Key"
        );

        my ( $RSAExp_s, $KeyExlen_s ) = CreateCstyleArray(
          $CryObj_ph->{'rba_EcuSecu_RSA_KeyExponent'},
          0, 0,
          $CryObj_ph->{'rba_EcuSecu_RSA_Keys__KEY'},
          "RSA Key Exponent"
        );

        $GlobHash_h{HOSTMASTERARRAY} .= << "HOSTMASTERARRAY";
        /* $GlobHash_h{TOTALCONFGUREDCRYTOOBJS} */
        {
            /*$userdefname_s */
            $CryObj_ph->{'rba_EcuSecu_RSA_PreDefObj'},
            $CryObjType_s,
            &(rba_CryObj_xRSA_acs[$GlobHash_h{TOTALRSACRYTOOBJS}])
        },
HOSTMASTERARRAY

        # RSA key specific configuration
        $GlobHash_h{RSAPROPARRAY} .= << "RSAPROPARRAY";
    /* $userdefname_s */
    {
        $ConLen_s,
        $KeyExlen_s,
        $CryObj_ph->{'rba_EcuSecu_RSA_IdNum'},
        &(xRSAKey${GlobHash_h{TOTALRSACRYTOOBJS}}_au8[0]),
        &(xRSAKeyExp${GlobHash_h{TOTALRSACRYTOOBJS}}_au8[0])
    },
RSAPROPARRAY

        # create RSA Key data arrays
        $GlobHash_h{HOSTDATAARRAYS} .= << "HOSTDATAARRAYS";
/* $userdefname_s RSA Key content */
const uint8 xRSAKey${GlobHash_h{TOTALRSACRYTOOBJS}}_au8[$ConLen_s] =
{
    $RSACont_s
};

/* $userdefname_s RSA Key Exponent */
const uint8 xRSAKeyExp${GlobHash_h{TOTALRSACRYTOOBJS}}_au8[$KeyExlen_s] =
{
    $RSAExp_s
};
HOSTDATAARRAYS

        # declarations for RSA Key data array
        $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "DECLARATIONS";
/* $userdefname_s RSA Key content */
extern const uint8 xRSAKey${GlobHash_h{TOTALRSACRYTOOBJS}}_au8[$ConLen_s];

/* $userdefname_s RSA Key Exponent */
extern const uint8 xRSAKeyExp${GlobHash_h{TOTALRSACRYTOOBJS}}_au8[$KeyExlen_s];

DECLARATIONS

        # Push to the hex generation module.
        push(
          @{ $ecucCryObjsDescs_ph->{'ByOrder'} },
          {
            'CRYPTOBJS' => {
              'rba_EcuSecu_PreDefObjID'  => $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID},
              'rba_EcuSecu_ObjectTypeId' => $CryObj_ph->{'rba_EcuSecu_ObjectTypeId'},
            },

            'PROPERTIES' => {
              'type'                     => $ArrangeObjId_h{$ArrangeObjId_s}{Type},
              'rba_EcuSecu_IdNum'        => $CryObj_ph->{'rba_EcuSecu_RSA_IdNum'},
              'rba_EcuSecu_Name'         => $CryObj_ph->{'rba_EcuSecu_RSA_Name'},
              'rba_EcuSecu_PreDefObj'    => $CryObj_ph->{'rba_EcuSecu_RSA_PreDefObj'},
              'rba_EcuSecu_KEY'          => $CryObj_ph->{'rba_EcuSecu_RSA_Keys__KEY'},
              'rba_EcuSecu_Type'         => "RSA Public Key",
              'rba_EcuSecu_ObjectPropNr' => $GlobHash_h{TOTALRSACRYTOOBJS},

              'rba_EcuSecu_Modulus'  => $CryObj_ph->{'rba_EcuSecu_RSA_KeyString'},
              'rba_EcuSecu_Exponent' => $CryObj_ph->{'rba_EcuSecu_RSA_KeyExponent'},
            },
          },
        );

        # Generate enum and length information for the header file
        # make an entry for the user defined object in the enum
        $GlobHash_h{USERDEFOBJSENUM} .= << "USERDEFOBJSENUM";
    $userdefname_s = $CryObj_ph->{'rba_EcuSecu_RSA_IdNum'},
USERDEFOBJSENUM

        # make an entry for the alias of user defined object in the enum
        $GlobHash_h{CRYOBJ_ALIASUSRDEF} .= << "CRYOBJ_ALIASUSRDEF";
    $AliasUsrDefName_s = $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID},
CRYOBJ_ALIASUSRDEF

        $GlobHash_h{USERDEFOBJLENSENUM} .= << "USERDEFOBJLENSENUM";
// Data length for $userdefname_s
#define RBA_CRYOBJ_${userdefname_s}_LEN  $ArrangeObjId_h{$CryObj_ph->{'rba_EcuSecu_RSA_PreDefObj'}}{DataLength}
USERDEFOBJLENSENUM

        # Total RSA objects
        $GlobHash_h{TOTALRSACRYTOOBJS}++;

      }    # if($CryObjType_s eq 'RBA_CRYOBJ_RSAKEY_E')

      # ---------------------------RSA Keys End-----------------------------------------------------------------

      # ---------------------------Secret Data------------------------------------------------------------------

      # Handle the Secret Data
      if ( $CryObjType_s eq 'RBA_CRYOBJ_SECRETDATA_E' )
      {

        # User defined Name
        my $userdefname_s     = $CryObj_ph->{'rba_EcuSecu_SecData_Name'};
        my $AliasUsrDefName_s = "ALIAS_" . $CryObj_ph->{'rba_EcuSecu_SecData_Name'};

        $userdefname_s     = RemWhiteSpacesToUppercase( $userdefname_s,     'SECDATA' );
        $AliasUsrDefName_s = RemWhiteSpacesToUppercase( $AliasUsrDefName_s, 'SECDATA' );

        my $SecDataTestValPtr_s;
        my $SecDataInitValPtr_s;

        # Length check for the test secret data
        my $MaxLength_s = $ArrangeObjId_h{ $CryObj_ph->{'rba_EcuSecu_SecData_PreDefObj'} }{DataLength};

        if ( exists $CryObj_ph->{'rba_EcuSecu_SecData_TestString'} )
        {
          my ( $SecDataTestCont_s, $len_s ) = CreateCstyleArray(
            $CryObj_ph->{'rba_EcuSecu_SecData_TestString'},
            $MaxLength_s, $nameAction_s,
            $CryObj_ph->{'rba_EcuSecu_SecretData__KEY'},
            "Secret Data Test String"
          );

          # required for hex generation
          $CryObj_ph->{'rba_EcuSecu_SecData_TestString'} = InterpretShortForm_ReturnLongForm(
            $CryObj_ph->{'rba_EcuSecu_SecData_TestString'},
            $MaxLength_s, $nameAction_s,
            $CryObj_ph->{'rba_EcuSecu_SecretData__KEY'},
            "Secret Data Test String"
          );

          # create secret data test arrays
          $GlobHash_h{HOSTDATAARRAYS} .= << "HOSTDATAARRAYS";
/* $userdefname_s Secret Data Test values */
const uint8 xSecDataTestData${GlobHash_h{TOTALSECDATACRYTOOBJS}}_au8[$len_s] =
{
    $SecDataTestCont_s
};

HOSTDATAARRAYS

          # declarations for secret data test and init array
          $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "HOSTHEADERDECLARATIONS";

/* $userdefname_s Secret Data Test values */
extern const uint8 xSecDataTestData${GlobHash_h{TOTALSECDATACRYTOOBJS}}_au8[$len_s];

HOSTHEADERDECLARATIONS
          $SecDataTestValPtr_s = "&(xSecDataTestData${GlobHash_h{TOTALSECDATACRYTOOBJS}}_au8[0])";
        } ## end if ( exists $CryObj_ph...)
        else
        {
          $SecDataTestValPtr_s = "NULL_PTR";
        }

        if ( exists $CryObj_ph->{'rba_EcuSecu_SecData_ValuesInit'} )
        {
          my ( $SecDataInitCont_s, $len_s ) = CreateCstyleArray(
            $CryObj_ph->{'rba_EcuSecu_SecData_ValuesInit'},
            $MaxLength_s, $nameAction_s,
            $CryObj_ph->{'rba_EcuSecu_SecretData__KEY'},
            "Secret Data Init Values"
          );

          # required for hex generation
          $CryObj_ph->{'rba_EcuSecu_SecData_ValuesInit'} = InterpretShortForm_ReturnLongForm(
            $CryObj_ph->{'rba_EcuSecu_SecData_ValuesInit'},
            $MaxLength_s, $nameAction_s,
            $CryObj_ph->{'rba_EcuSecu_SecretData__KEY'},
            "Secret Data Init values"
          );

          # create secret data init arrays
          $GlobHash_h{HOSTDATAARRAYS} .= << "HOSTDATAARRAYS";
/* $userdefname_s Secret Data Init values */
const uint8 xSecDataInitData${GlobHash_h{TOTALSECDATACRYTOOBJS}}_au8[$len_s] =
{
    $SecDataInitCont_s
};

HOSTDATAARRAYS

          # declarations for secret data init array
          $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "HOSTHEADERDECLARATIONS";

/* $userdefname_s Secret Data Init values */
extern const uint8 xSecDataInitData${GlobHash_h{TOTALSECDATACRYTOOBJS}}_au8[$len_s];

HOSTHEADERDECLARATIONS
          $SecDataInitValPtr_s = "&(xSecDataInitData${GlobHash_h{TOTALSECDATACRYTOOBJS}}_au8[0])";

        } ## end if ( exists $CryObj_ph...)
        else
        {
          $SecDataInitValPtr_s = "NULL_PTR";
        }

        # Add Secret data configuration to the common structure
        $GlobHash_h{HOSTMASTERARRAY} .= << "HOSTMASTERARRAY";
        /* $GlobHash_h{TOTALCONFGUREDCRYTOOBJS} */
        {
            /*$userdefname_s */
            $CryObj_ph->{'rba_EcuSecu_SecData_PreDefObj'},
            $CryObjType_s,
            &(rba_CryObj_xSecData_acs[$GlobHash_h{TOTALSECDATACRYTOOBJS}])
        },
HOSTMASTERARRAY

        # Secret data specific properties array
        $GlobHash_h{SECDATAPROPARRAY} .= << "SECDATAPROPARRAY";
    /* $userdefname_s */
    {
        $MaxLength_s,
        $CryObj_ph->{'rba_EcuSecu_SecData_IdNum'},
        $SecDataTestValPtr_s,
        $SecDataInitValPtr_s
    },
SECDATAPROPARRAY

        # Push to the hex generation module.
        push(
          @{ $ecucCryObjsDescs_ph->{'ByOrder'} },
          {
            'CRYPTOBJS' => {
              'rba_EcuSecu_PreDefObjID'  => $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID},
              'rba_EcuSecu_ObjectTypeId' => $CryObj_ph->{'rba_EcuSecu_ObjectTypeId'},
            },

            'PROPERTIES' => {
              'type'                     => $ArrangeObjId_h{$ArrangeObjId_s}{Type},
              'rba_EcuSecu_IdNum'        => $CryObj_ph->{'rba_EcuSecu_SecData_IdNum'},
              'rba_EcuSecu_Name'         => $CryObj_ph->{'rba_EcuSecu_SecData_Name'},
              'rba_EcuSecu_PreDefObj'    => $CryObj_ph->{'rba_EcuSecu_SecData_PreDefObj'},
              'rba_EcuSecu_KEY'          => $CryObj_ph->{'rba_EcuSecu_SecretData__KEY'},
              'rba_EcuSecu_Type'         => $CryObj_ph->{'rba_EcuSecu_ObjectType'},
              'rba_EcuSecu_ObjectPropNr' => $GlobHash_h{TOTALSECDATACRYTOOBJS},

              'rba_EcuSecu_SecData_TestString' => $CryObj_ph->{'rba_EcuSecu_SecData_TestString'},
              'rba_EcuSecu_SecData_ValuesInit' => $CryObj_ph->{'rba_EcuSecu_SecData_ValuesInit'},
              'rba_EcuSecu_SecData_PavChoice'  => $CryObj_ph->{'rba_EcuSecu_SecData_PavChoice'},
              'rba_EcuSecu_SecData_PavString'  => $CryObj_ph->{'rba_EcuSecu_SecData_PavString'},
              'rba_EcuSecu_SecData_len'        => $MaxLength_s
            },
          },
        );

        # Generate enum and length information for the header file
        # make an entry for the user defined object in the enum
        $GlobHash_h{USERDEFOBJSENUM} .= << "USERDEFOBJSENUM";
    $userdefname_s = $CryObj_ph->{'rba_EcuSecu_SecData_IdNum'},
USERDEFOBJSENUM

        # make an entry for the alias of user defined object in the enum
        $GlobHash_h{CRYOBJ_ALIASUSRDEF} .= << "CRYOBJ_ALIASUSRDEF";
    $AliasUsrDefName_s = $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID},
CRYOBJ_ALIASUSRDEF

        $GlobHash_h{USERDEFOBJLENSENUM} .= << "USERDEFOBJLENSENUM";
// Data length for $userdefname_s
#define RBA_CRYOBJ_${userdefname_s}_LEN  $ArrangeObjId_h{$CryObj_ph->{'rba_EcuSecu_SecData_PreDefObj'}}{DataLength}
USERDEFOBJLENSENUM

        # Total RSA objects
        $GlobHash_h{TOTALSECDATACRYTOOBJS}++;
      }    # if($CryObjType_s eq 'RBA_CRYOBJ_RSAKEY_E')

      # ---------------------------Secret Data End-----------------------------------------------------------------

      # Total Cryptographic Objects
      $GlobHash_h{TOTALCONFGUREDCRYTOOBJS}++;

    }    # if($ecucCryObjsDescs_ph->{'ByName'}->{$ArrangeObjId_s})
  }    # foreach my $ArrangeObjId_s (@ArrangeObjId_a)

  my $Gendata_s;

  # If any configuration objects configured add trailing braces
  if ( $GlobHash_h{TOTALCONFGUREDCRYTOOBJS} != 0 )
  {

    # --------------------------------------------------MEDC17 Public Key Array -------------------------------------
    # If any MEDC17 Public Key configuration objects configured
    if ( $GlobHash_h{TOTALPUBCRYTOOBJS} != 0 )
    {
      $GlobHash_h{PUBKEYPROPARRAY} .= << "PUBKEYPROPARRAY";
};
PUBKEYPROPARRAY
      $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "HOSTHEADERDECLARATIONS";

/*Properties of MEDC17 Public Keys Cryptographic Objects*/
extern const rba_CryObj_xPubKeyTabEntry_tst rba_CryObj_xPubKey_acs[NUMBER_PUBKEYCRYOBJS];

HOSTHEADERDECLARATIONS
      $GlobHash_h{PUBKEYPROPARRAY} =~ s/NUMBER_PUBKEYCRYOBJS/$GlobHash_h{TOTALPUBCRYTOOBJS}/;

      $GlobHash_h{HOSTHEADERDECLARATIONS} =~ s/NUMBER_PUBKEYCRYOBJS/$GlobHash_h{TOTALPUBCRYTOOBJS}/;
    }
    else
    {
      $GlobHash_h{PUBKEYPROPARRAY} = undef;
    }

    # --------------------------------------------------MEDC17 Public Key Array End-----------------------------------

    # --------------------------------------------------AES Array---------------------------------------------------
    # If any AES configuration objects configured
    if ( $GlobHash_h{TOTALAESCRYTOOBJS} != 0 )
    {
      $GlobHash_h{AESKEYPROPARRAY} .= << "AESKEYPROPARRAY";
};
AESKEYPROPARRAY
      $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "HOSTHEADERDECLARATIONS";

/*Properties of AES Cryptographic Objects*/
extern const rba_CryObj_xAESTabEntry_tst rba_CryObj_xAES_acs[NUMBER_AESCRYOBJS];

HOSTHEADERDECLARATIONS

      $GlobHash_h{AESKEYPROPARRAY} =~ s/NUMBER_AESCRYOBJS/$GlobHash_h{TOTALAESCRYTOOBJS}/;

      $GlobHash_h{HOSTHEADERDECLARATIONS} =~ s/NUMBER_AESCRYOBJS/$GlobHash_h{TOTALAESCRYTOOBJS}/;
    } ## end if ( $GlobHash_h{TOTALAESCRYTOOBJS...})
    else
    {
      $GlobHash_h{AESKEYPROPARRAY} = undef;
    }

    # --------------------------------------------------AES Array End------------------------------------------------

    # --------------------------------------------------Certificates Array--------------------------------------------
    # If any Certificates configuration objects configured
    if ( $GlobHash_h{TOTALCERTCRYTOOBJS} != 0 )
    {
      $GlobHash_h{CERTPROPARRAY} .= << "CERTPROPARRAY";
};
CERTPROPARRAY
      $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "HOSTHEADERDECLARATIONS";

/*Properties of certificate Cryptographic Objects*/
extern const rba_CryObj_xCertTabEntry_tst rba_CryObj_xCert_acs[NUMBER_CERTCRYOBJS];

HOSTHEADERDECLARATIONS
      $GlobHash_h{CERTPROPARRAY} =~ s/NUMBER_CERTCRYOBJS/$GlobHash_h{TOTALCERTCRYTOOBJS}/;

      $GlobHash_h{HOSTHEADERDECLARATIONS} =~ s/NUMBER_CERTCRYOBJS/$GlobHash_h{TOTALCERTCRYTOOBJS}/;
    }
    else
    {
      $GlobHash_h{CERTPROPARRAY} = undef;
    }

    # --------------------------------------------------Certificates Array End------------------------------------------

    # --------------------------------------------------MEDC17 Symmetric Array -----------------------------------------
    # If any MEDC17 Symmetric Array configuration objects configured
    if ( $GlobHash_h{TOTALSYMMCRYTOOBJS} != 0 )
    {
      $GlobHash_h{SYMMPROPARRAY} .= << "SYMMPROPARRAY";
};
SYMMPROPARRAY
      $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "HOSTHEADERDECLARATIONS";

/*Properties of MEDC17 Symmetric Keys Cryptographic Objects*/
extern const rba_CryObj_xSymmTabEntry_tst rba_CryObj_xSymmKey_acs[NUMBER_SYMMCRYOBJS];

HOSTHEADERDECLARATIONS
      $GlobHash_h{SYMMPROPARRAY} =~ s/NUMBER_SYMMCRYOBJS/$GlobHash_h{TOTALSYMMCRYTOOBJS}/;

      $GlobHash_h{HOSTHEADERDECLARATIONS} =~ s/NUMBER_SYMMCRYOBJS/$GlobHash_h{TOTALSYMMCRYTOOBJS}/;
    }
    else
    {
      $GlobHash_h{SYMMPROPARRAY} = undef;
    }

   # --------------------------------------------------MEDC17 Symmetric Array End---------------------------------------

   # --------------------------------------------------Object Identifer Array-------------------------------------------
   # If any Object Identifer configuration objects configured
    if ( $GlobHash_h{TOTALOIDCRYTOOBJS} != 0 )
    {
      $GlobHash_h{OIDPROPARRAY} .= << "OIDPROPARRAY";
};
OIDPROPARRAY
      $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "HOSTHEADERDECLARATIONS";

/*Properties of OID Cryptographic Objects*/
extern const rba_CryObj_xOIDTabEntry_tst rba_CryObj_xOID_acs[NUMBER_OIDCRYOBJS];

HOSTHEADERDECLARATIONS
      $GlobHash_h{OIDPROPARRAY} =~ s/NUMBER_OIDCRYOBJS/$GlobHash_h{TOTALOIDCRYTOOBJS}/;

      $GlobHash_h{HOSTHEADERDECLARATIONS} =~ s/NUMBER_OIDCRYOBJS/$GlobHash_h{TOTALOIDCRYTOOBJS}/;
    }
    else
    {
      $GlobHash_h{OIDPROPARRAY} = undef;
    }

  # --------------------------------------------------Object Identifer Array End----------------------------------------

  # --------------------------------------------------RSA Array---------------------------------------------------------
  # If any RSA configuration objects configured
    if ( $GlobHash_h{TOTALRSACRYTOOBJS} != 0 )
    {
      $GlobHash_h{RSAPROPARRAY} .= << "RSAPROPARRAY";
};
RSAPROPARRAY
      $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "HOSTHEADERDECLARATIONS";

/*Properties of RSA Cryptographic Objects*/
extern const rba_CryObj_xRSATabEntry_tst rba_CryObj_xRSA_acs[NUMBER_RSACRYOBJS];

HOSTHEADERDECLARATIONS
      $GlobHash_h{RSAPROPARRAY} =~ s/NUMBER_RSACRYOBJS/$GlobHash_h{TOTALRSACRYTOOBJS}/;

      $GlobHash_h{HOSTHEADERDECLARATIONS} =~ s/NUMBER_RSACRYOBJS/$GlobHash_h{TOTALRSACRYTOOBJS}/;
    }
    else
    {
      $GlobHash_h{RSAPROPARRAY} = undef;
    }

# --------------------------------------------------RSA Array End-------------------------------------------------------

# --------------------------------------------------Secret Data Array---------------------------------------------------
# If any Secret Data configuration objects configured
    if ( $GlobHash_h{TOTALSECDATACRYTOOBJS} != 0 )
    {
      $GlobHash_h{SECDATAPROPARRAY} .= << "SECDATAPROPARRAY";
};
SECDATAPROPARRAY
      $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "HOSTHEADERDECLARATIONS";

/*Properties of Secret Data Cryptographic Objects*/
extern const rba_CryObj_xSecDataTabEntry_tst rba_CryObj_xSecData_acs[NUMBER_SECDATACRYOBJS];

HOSTHEADERDECLARATIONS
      $GlobHash_h{SECDATAPROPARRAY} =~ s/NUMBER_SECDATACRYOBJS/$GlobHash_h{TOTALSECDATACRYTOOBJS}/;

      $GlobHash_h{HOSTHEADERDECLARATIONS} =~ s/NUMBER_SECDATACRYOBJS/$GlobHash_h{TOTALSECDATACRYTOOBJS}/;
    }
    else
    {
      $GlobHash_h{SECDATAPROPARRAY} = undef;
    }

# --------------------------------------------------CRC32 Digest---------------------------------------------------------

    $GlobHash_h{HOSTHEADERDECLARATIONS} .= << "HOSTHEADERDECLARATIONS";

/*Properties of CRC32 Digest Object*/
extern const uint32 rba_CryObj_xCrc32Digest_u32;

HOSTHEADERDECLARATIONS

    $GlobHash_h{HOSTMASTERARRAY} =~ s/NUMBER_CRYOBJS/$GlobHash_h{TOTALCONFGUREDCRYTOOBJS}/;

    $GlobHash_h{HOSTMASTERARRAY} .= << "HOSTMASTERARRAY";
    }
};
HOSTMASTERARRAY

    $Gendata_s = << "GENDATA";
#if 0
$GlobHash_h{HOSTMASTERARRAY}
$GlobHash_h{USAGEMAPSTRUCTARRAY}
$GlobHash_h{USAGEMAPARRENTRIES}
$GlobHash_h{PUBKEYPROPARRAY}
$GlobHash_h{AESKEYPROPARRAY}
$GlobHash_h{CERTPROPARRAY}
$GlobHash_h{SYMMPROPARRAY}
$GlobHash_h{OIDPROPARRAY}
$GlobHash_h{RSAPROPARRAY}
$GlobHash_h{SECDATAPROPARRAY}
$GlobHash_h{HOSTDATAARRAYS}
$GlobHash_h{CRC32DIGEST}
#endif
GENDATA

  }    # if($GlobHash_h{TOTALCONFGUREDCRYTOOBJS} != 0)
  else
  {
    $GlobHash_h{HOSTMASTERARRAY} .= << "HOSTMASTERARRAY";
        NULL_PTR
    }
};
HOSTMASTERARRAY

    $Gendata_s = << "GENDATA";
#if 0
$GlobHash_h{HOSTMASTERARRAY}
#endif
GENDATA
  }

  $contentsGenFile_s =~ s/<\/CRYOBJ_GEN\/>/$Gendata_s /;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_EcuSecu_CryObj_CTemp.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateHostCfgCTemp

# ----------------------------------------------------------------------------------------------------------------------
# GenerateCrc32HostCfgCTemp: Adapts the pre-compile time source file for the Host build with the crc32 information
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) HSM Cryptographic objects Common configuration [IN]
# $_[4]: crc32 value to add
# return : None
# ----------------------------------------------------------------------------------------------------------------------
sub GenerateCrc32HostCfgCTemp
{

  # Store supplied information
  my $nameAction_s        = $_[0];
  my $dirSource_s         = $_[1];
  my $dirDestination_s    = $_[2];
  my $ecucCryObjsDescs_ph = $_[3];
  my $crc_s               = $_[4];

  my $crcStr_s;

  my $nameGenFile_s = 'rba_EcuSecu_CryObj_CTemp.c';

  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_EcuSecu', $dirDestination_s . $nameGenFile_s );

  $crcStr_s = sprintf( "%08X", $crc_s );
  $contentsGenFile_s =~ s/CC32CC32/$crcStr_s/s;
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateCrc32HostCfgCTemp

# ----------------------------------------------------------------------------------------------------------------------
# GenerateHSMCfgC: Generates the pre-compile time source file for the HSM build.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) HSM Cryptographic objects Common configuration [IN]
# return : None
# ----------------------------------------------------------------------------------------------------------------------

sub GenerateHSMCfgC
{

  # Store supplied information
  my $nameAction_s        = $_[0];
  my $dirSource_s         = $_[1];
  my $dirDestination_s    = $_[2];
  my $ecucCryObjsDescs_ph = $_[3];

  # Load the template file
  my $nameTemplateFile_s = 'rba_EcuSecu_CryObj_Cfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_EcuSecu', $dirSource_s . $nameTemplateFile_s );

  $GlobHash_h{HSMSPECIFICPROP} = << "HSMSPECIFICPROP";
//  Pers ID     PreDefined Object                                  FEE Block Identifer                                     FEE Block Length         Actual len  Flags

HSMSPECIFICPROP

  $GlobHash_h{PUBSUPPCRYTOOBJS} = << "PUBSUPPCRYTOOBJS";

/*All the PreDefined Object numbers for Public keys*/
const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDPubKeys_aen[NUMBER_PUBSUPPCRYTOOBJS] =
PUBSUPPCRYTOOBJS

  $GlobHash_h{AESCONSUPPCRYTOOBJS} = << "AESCONSUPPCRYTOOBJS";

/*All the PreDefined Object numbers for configurable AES keys*/
const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDAESCONKeys_aen[NUMBER_AESCONSUPPCRYTOOBJS] =
AESCONSUPPCRYTOOBJS

  $GlobHash_h{AESGENSUPPCRYTOOBJS} = << "AESGENSUPPCRYTOOBJS";

/*All the PreDefined Object numbers for generated AES keys*/
const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDAESGENKeys_aen[NUMBER_AESGENSUPPCRYTOOBJS] =
AESGENSUPPCRYTOOBJS

  $GlobHash_h{CERTSUPPCRYTOOBJS} = << "CERTSUPPCRYTOOBJS";

/*All the PreDefined Object numbers for Certificates*/
const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDCert_aen[NUMBER_CERTSUPPCRYTOOBJS] =
CERTSUPPCRYTOOBJS

  $GlobHash_h{SYMMSUPPCRYTOOBJS} = << "SYMMSUPPCRYTOOBJS";

/*All the PreDefined Object numbers for Symmetric keys*/
const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDSymm_aen[NUMBER_SYMMSUPPCRYTOOBJS] =
SYMMSUPPCRYTOOBJS

  $GlobHash_h{OIDSUPPCRYTOOBJS} = << "OIDSUPPCRYTOOBJS";

/*All the PreDefined Object numbers for OIDs*/
const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDOID_aen[NUMBER_OIDSUPPCRYTOOBJS] =
OIDSUPPCRYTOOBJS

  $GlobHash_h{RSASUPPCRYTOOBJS} = << "RSASUPPCRYTOOBJS";

/*All the PreDefined Object numbers for RSA Keys*/
const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDRSA_aen[NUMBER_RSASUPPCRYTOOBJS] =
RSASUPPCRYTOOBJS

  $GlobHash_h{SECSUPPCRYTOOBJS} = << "SECSUPPCRYTOOBJS";

/*All the PreDefined Object numbers for Secret Data*/
const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDSecretData_aen[NUMBER_SECDATASUPPCRYTOOBJS] =
SECSUPPCRYTOOBJS

  $GlobHash_h{HSMHEADERDECLARATIONS} = << "HSMHEADERDECLARATIONS";
extern const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDPubKeys_aen[NUMBER_PUBSUPPCRYTOOBJS];
extern const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDAESCONKeys_aen[NUMBER_AESCONSUPPCRYTOOBJS];
extern const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDAESGENKeys_aen[NUMBER_AESGENSUPPCRYTOOBJS];
extern const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDCert_aen[NUMBER_CERTSUPPCRYTOOBJS];
extern const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDSymm_aen[NUMBER_SYMMSUPPCRYTOOBJS];
extern const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDOID_aen[NUMBER_OIDSUPPCRYTOOBJS];
extern const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDRSA_aen[NUMBER_RSASUPPCRYTOOBJS];
extern const rba_CryObj_xPreDefObject_ten rba_CryObj_xPDSecretData_aen[NUMBER_SECDATASUPPCRYTOOBJS];
HSMHEADERDECLARATIONS

  # generate the HSM static configuration for the predefined objects
  $GlobHash_h{TOTALSUPPCRYTOOBJS}     = 0;
  $GlobHash_h{NUMPUBSUPPCRYTOOBJS}    = 0;
  $GlobHash_h{NUMAESCONSUPPCRYTOOBJS} = 0;
  $GlobHash_h{NUMAESGENSUPPCRYTOOBJS} = 0;
  $GlobHash_h{NUMCERTSUPPCRYTOOBJS}   = 0;
  $GlobHash_h{NUMSYMMSUPPCRYTOOBJS}   = 0;
  $GlobHash_h{NUMOIDSUPPCRYTOOBJS}    = 0;
  $GlobHash_h{NUMRSASUPPCRYTOOBJS}    = 0;
  $GlobHash_h{NUMSECSUPPCRYTOOBJS}    = 0;

  # Add the opening "{"
  $GlobHash_h{PUBSUPPCRYTOOBJS}    .= "{\n";
  $GlobHash_h{AESCONSUPPCRYTOOBJS} .= "{\n";
  $GlobHash_h{AESGENSUPPCRYTOOBJS} .= "{\n";
  $GlobHash_h{CERTSUPPCRYTOOBJS}   .= "{\n";
  $GlobHash_h{SYMMSUPPCRYTOOBJS}   .= "{\n";
  $GlobHash_h{OIDSUPPCRYTOOBJS}    .= "{\n";
  $GlobHash_h{RSASUPPCRYTOOBJS}    .= "{\n";
  $GlobHash_h{SECSUPPCRYTOOBJS}    .= "{\n";

  # Loop through the configured objects in the defined order of @ArrangeObjId_a
  foreach my $ArrangeObjId_s (@ArrangeObjId_a)
  {
    $GlobHash_h{TOTALSUPPCRYTOOBJS}++;

    my $PreDefinedObj_s  = $ArrangeObjId_s;
    my $FEEPeristantID_s = 0;
    my $FEEBlockID_s     = 0;
    my $FEELength_s      = 0;
    my $ActualLength_s   = 0;
    my $Flags_s          = 0;

    # If FEE relevant
    if ( exists $ArrangeObjId_h{$ArrangeObjId_s}{DataFeePersistentID} )
    {
      $FEEBlockID_s = 'FeeConf_FeeBlockConfiguration_' . "$ArrangeObjId_s";

      # FEE relevant flag
      $Flags_s |= 1;

      if ( $ArrangeObjId_h{$ArrangeObjId_s}{Flags} & $InternalFEE_s )
      {

        # Non configurable FEE relevant CryptoGraphic Object
        $Flags_s |= 2;
      }

      $FEELength_s = $ArrangeObjId_h{$ArrangeObjId_s}{FEELength};
      $FEELength_s = sprintf( "0x%04x", $FEELength_s );

      $ActualLength_s = $ArrangeObjId_h{$ArrangeObjId_s}{DataLength};
      $ActualLength_s = sprintf( "0x%04x", $ActualLength_s );

      $FEEPeristantID_s = $ArrangeObjId_h{$ArrangeObjId_s}{DataFeePersistentID};
      $FEEPeristantID_s = sprintf( "0x%04x", $FEEPeristantID_s );
    } ## end if ( exists $ArrangeObjId_h...)
    else
    {
      if ( exists $ArrangeObjId_h{$ArrangeObjId_s}{DataLength} )
      {
        $ActualLength_s = $ArrangeObjId_h{$ArrangeObjId_s}{DataLength};
        $ActualLength_s = sprintf( "0x%04x", $ActualLength_s );
      }
    }

    my $hexFlags = sprintf( "0x%08x", $Flags_s );

    $FEEPeristantID_s .= ",";
    $PreDefinedObj_s  .= ",";
    $FEEBlockID_s     .= ",";
    $FEELength_s      .= ",";
    $ActualLength_s   .= ",";

    $FEEPeristantID_s .= ( " " x ( 10 - length($FEEPeristantID_s) ) );
    $PreDefinedObj_s  .= ( " " x ( 50 - length($PreDefinedObj_s) ) );
    $FEEBlockID_s     .= ( " " x ( 70 - length($FEEBlockID_s) ) );
    $FEELength_s      .= ( " " x ( 10 - length($FEELength_s) ) );
    $ActualLength_s   .= ( " " x ( 10 - length($ActualLength_s) ) );
    $hexFlags         .= ( " " x ( 10 - length($hexFlags) ) );

    $GlobHash_h{HSMSPECIFICPROP} .= << "HSMSPECIFICPROP";
    {$FEEPeristantID_s $PreDefinedObj_s $FEEBlockID_s $FEELength_s $ActualLength_s $hexFlags},

HSMSPECIFICPROP

    # Create Arrays of predefined objects for each type of cryptographic Objects.
    my $CommonID_s = $ArrangeObjId_h{$ArrangeObjId_s}{GlobalCommonID};
    my $Type_s     = $ArrangeObjId_h{$ArrangeObjId_s}{Type};
    my %DupliCheck_h;

    # Check if the predefined object is reused. There is already a check for this in the MX18 side. This check is
    # for the HSM side.
    if ( exists $DupliCheck_h{$CommonID_s} )
    {
      conf_process::Exit(
"ERROR ($nameAction_s): duplicate GlobalCommonID : $CommonID_s at $DupliCheck_h{$CommonID_s} and $ArrangeObjId_s!"
      );
    }
    else
    {
      $DupliCheck_h{$CommonID_s} = $ArrangeObjId_s;
    }

    if ( $Type_s eq 'M17PUB' )
    {
      $GlobHash_h{PUBSUPPCRYTOOBJS} .= "    " . $ArrangeObjId_s . ",\n";
      $GlobHash_h{NUMPUBSUPPCRYTOOBJS}++;
    }

    elsif ( $Type_s eq 'AESKEY' )
    {
      $GlobHash_h{AESCONSUPPCRYTOOBJS} .= "    " . $ArrangeObjId_s . ",\n";
      $GlobHash_h{NUMAESCONSUPPCRYTOOBJS}++;
    }

    elsif ( $Type_s eq 'AESKEYGEN' )
    {
      $GlobHash_h{AESGENSUPPCRYTOOBJS} .= "    " . $ArrangeObjId_s . ",\n";
      $GlobHash_h{NUMAESGENSUPPCRYTOOBJS}++;
    }

    elsif ( $Type_s eq 'CERTIF' )
    {
      $GlobHash_h{CERTSUPPCRYTOOBJS} .= "    " . $ArrangeObjId_s . ",\n";
      $GlobHash_h{NUMCERTSUPPCRYTOOBJS}++;
    }

    elsif ( $Type_s eq 'M17SYM' )
    {
      $GlobHash_h{SYMMSUPPCRYTOOBJS} .= "    " . $ArrangeObjId_s . ",\n";
      $GlobHash_h{NUMSYMMSUPPCRYTOOBJS}++;
    }

    elsif ( $Type_s eq 'OBJTID' )
    {
      $GlobHash_h{OIDSUPPCRYTOOBJS} .= "    " . $ArrangeObjId_s . ",\n";
      $GlobHash_h{NUMOIDSUPPCRYTOOBJS}++;
    }

    elsif ( $Type_s eq 'RSAKEY' )
    {
      $GlobHash_h{RSASUPPCRYTOOBJS} .= "    " . $ArrangeObjId_s . ",\n";
      $GlobHash_h{NUMRSASUPPCRYTOOBJS}++;
    }

    elsif ( $Type_s eq 'SECDAT' )
    {
      $GlobHash_h{SECSUPPCRYTOOBJS} .= "    " . $ArrangeObjId_s . ",\n";
      $GlobHash_h{NUMSECSUPPCRYTOOBJS}++;
    }
  } ## end foreach my $ArrangeObjId_s ...

  # remove the last "," and \n
  chop( $GlobHash_h{PUBSUPPCRYTOOBJS} );
  chop( $GlobHash_h{AESCONSUPPCRYTOOBJS} );
  chop( $GlobHash_h{AESGENSUPPCRYTOOBJS} );
  chop( $GlobHash_h{CERTSUPPCRYTOOBJS} );
  chop( $GlobHash_h{SYMMSUPPCRYTOOBJS} );
  chop( $GlobHash_h{OIDSUPPCRYTOOBJS} );
  chop( $GlobHash_h{RSASUPPCRYTOOBJS} );
  chop( $GlobHash_h{SECSUPPCRYTOOBJS} );

  chop( $GlobHash_h{PUBSUPPCRYTOOBJS} );
  chop( $GlobHash_h{AESCONSUPPCRYTOOBJS} );
  chop( $GlobHash_h{AESGENSUPPCRYTOOBJS} );
  chop( $GlobHash_h{CERTSUPPCRYTOOBJS} );
  chop( $GlobHash_h{SYMMSUPPCRYTOOBJS} );
  chop( $GlobHash_h{OIDSUPPCRYTOOBJS} );
  chop( $GlobHash_h{RSASUPPCRYTOOBJS} );
  chop( $GlobHash_h{SECSUPPCRYTOOBJS} );

  # Add the closing "};"
  $GlobHash_h{PUBSUPPCRYTOOBJS}    .= "\n};";
  $GlobHash_h{AESCONSUPPCRYTOOBJS} .= "\n};";
  $GlobHash_h{AESGENSUPPCRYTOOBJS} .= "\n};";
  $GlobHash_h{CERTSUPPCRYTOOBJS}   .= "\n};";
  $GlobHash_h{SYMMSUPPCRYTOOBJS}   .= "\n};";
  $GlobHash_h{OIDSUPPCRYTOOBJS}    .= "\n};";
  $GlobHash_h{RSASUPPCRYTOOBJS}    .= "\n};";
  $GlobHash_h{SECSUPPCRYTOOBJS}    .= "\n};";

  #update the count information
  $HSMConfigC_s =~ s/TOTALSUPPORTEDCRYOBJS/$GlobHash_h{TOTALSUPPCRYTOOBJS}/;

  $GlobHash_h{HSMHEADERDECLARATIONS} =~ s/NUMBER_PUBSUPPCRYTOOBJS/$GlobHash_h{NUMPUBSUPPCRYTOOBJS}/;
  $GlobHash_h{HSMHEADERDECLARATIONS} =~ s/NUMBER_AESCONSUPPCRYTOOBJS/$GlobHash_h{NUMAESCONSUPPCRYTOOBJS}/;
  $GlobHash_h{HSMHEADERDECLARATIONS} =~ s/NUMBER_AESGENSUPPCRYTOOBJS/$GlobHash_h{NUMAESGENSUPPCRYTOOBJS}/;
  $GlobHash_h{HSMHEADERDECLARATIONS} =~ s/NUMBER_CERTSUPPCRYTOOBJS/$GlobHash_h{NUMCERTSUPPCRYTOOBJS}/;
  $GlobHash_h{HSMHEADERDECLARATIONS} =~ s/NUMBER_SYMMSUPPCRYTOOBJS/$GlobHash_h{NUMSYMMSUPPCRYTOOBJS}/;
  $GlobHash_h{HSMHEADERDECLARATIONS} =~ s/NUMBER_OIDSUPPCRYTOOBJS/$GlobHash_h{NUMOIDSUPPCRYTOOBJS}/;
  $GlobHash_h{HSMHEADERDECLARATIONS} =~ s/NUMBER_RSASUPPCRYTOOBJS/$GlobHash_h{NUMRSASUPPCRYTOOBJS}/;
  $GlobHash_h{HSMHEADERDECLARATIONS} =~ s/NUMBER_SECDATASUPPCRYTOOBJS/$GlobHash_h{NUMSECSUPPCRYTOOBJS}/;

  $GlobHash_h{PUBSUPPCRYTOOBJS} =~ s/NUMBER_PUBSUPPCRYTOOBJS/$GlobHash_h{NUMPUBSUPPCRYTOOBJS}/;
  $GlobHash_h{AESCONSUPPCRYTOOBJS} =~ s/NUMBER_AESCONSUPPCRYTOOBJS/$GlobHash_h{NUMAESCONSUPPCRYTOOBJS}/;
  $GlobHash_h{AESGENSUPPCRYTOOBJS} =~ s/NUMBER_AESGENSUPPCRYTOOBJS/$GlobHash_h{NUMAESGENSUPPCRYTOOBJS}/;
  $GlobHash_h{CERTSUPPCRYTOOBJS} =~ s/NUMBER_CERTSUPPCRYTOOBJS/$GlobHash_h{NUMCERTSUPPCRYTOOBJS}/;
  $GlobHash_h{SYMMSUPPCRYTOOBJS} =~ s/NUMBER_SYMMSUPPCRYTOOBJS/$GlobHash_h{NUMSYMMSUPPCRYTOOBJS}/;
  $GlobHash_h{OIDSUPPCRYTOOBJS} =~ s/NUMBER_OIDSUPPCRYTOOBJS/$GlobHash_h{NUMOIDSUPPCRYTOOBJS}/;
  $GlobHash_h{RSASUPPCRYTOOBJS} =~ s/NUMBER_RSASUPPCRYTOOBJS/$GlobHash_h{NUMRSASUPPCRYTOOBJS}/;
  $GlobHash_h{SECSUPPCRYTOOBJS} =~ s/NUMBER_SECDATASUPPCRYTOOBJS/$GlobHash_h{NUMSECSUPPCRYTOOBJS}/;

  $HSMConfigC_s =~ s/TOTALSUPPORTEDCRYOBJS/$GlobHash_h{TOTALSUPPCRYTOOBJS}/;
  $HSMConfigC_s =~ s/CRYOBJ_PROP/$GlobHash_h{HSMSPECIFICPROP}/;

  #Add the PreDefined Object arrays.
  $HSMConfigC_s .= << "HSMSPECIFICPROP";
$GlobHash_h{PUBSUPPCRYTOOBJS}
$GlobHash_h{AESCONSUPPCRYTOOBJS}
$GlobHash_h{AESGENSUPPCRYTOOBJS}
$GlobHash_h{CERTSUPPCRYTOOBJS}
$GlobHash_h{SYMMSUPPCRYTOOBJS}
$GlobHash_h{OIDSUPPCRYTOOBJS}
$GlobHash_h{RSASUPPCRYTOOBJS}
$GlobHash_h{SECSUPPCRYTOOBJS}
HSMSPECIFICPROP

  $contentsGenFile_s =~ s/<\/CRYOBJ_HSMSPECIFICPROP\/>/$HSMConfigC_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_EcuSecu_CryObj_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateHSMCfgC

# ----------------------------------------------------------------------------------------------------------------------
# GenerateHostCfgHTemp: Generates the pre-compile time header file. This generated file is only for reference.
# This file is not included in the compilation
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) HSM Cryptographic objects Common configuration [IN]
# return : None
# ----------------------------------------------------------------------------------------------------------------------
sub GenerateHostCfgHTemp
{

  # Store supplied information
  my $nameAction_s        = $_[0];
  my $dirSource_s         = $_[1];
  my $dirDestination_s    = $_[2];
  my $ecucCryObjsDescs_ph = $_[3];

  # Load the template file
  my $nameTemplateFile_s = 'rba_EcuSecu_CryObj_Cfg_Tmp.ht';

  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_EcuSecu', $dirSource_s . $nameTemplateFile_s );

  $GlobHash_h{PREDEFOBJSLEN}      = undef;
  $GlobHash_h{TOTALSUPPCRYTOOBJS} = undef;

  # Generate enums for PreDefined Objects
  foreach my $ArrangeObjId_s (@ArrangeObjId_a)
  {
    my $CryObjKey_s   = 0;
    my $CryObjValue_s = 0;

    $GlobHash_h{TOTALSUPPCRYTOOBJS}++;

    while ( ( $CryObjKey_s, $CryObjValue_s ) = each %ArrangeObjId_h )
    {
      if ( $CryObjKey_s eq $ArrangeObjId_s )
      {
        $GlobHash_h{PREDEFOBJS} .= << "PREDEFOBJS";
    $CryObjKey_s = $CryObjValue_s->{GlobalCommonID},
PREDEFOBJS
        if ( exists $ArrangeObjId_h{$ArrangeObjId_s}{DataLength} )
        {
          my $ToUpperCase_s = $CryObjKey_s;

          $ToUpperCase_s =~ tr/a-z/A-Z/;

          $GlobHash_h{PREDEFOBJSLEN} .= << "PREDEFOBJLEN";
// Length of $CryObjKey_s
#define ${ToUpperCase_s}_LEN $ArrangeObjId_h{$ArrangeObjId_s}{DataLength}
PREDEFOBJLEN
        }
      }    # if($CryObjKey_s eq $ArrangeObjId_s)
    }    # while (($CryObjKey_s,$CryObjValue_s) = each %ArrangeObjId_h)
  }    # foreach my $ArrangeObjId_s (@ArrangeObjId_a)

  #Remove the last extra "," and the EOL
  chop( $GlobHash_h{PREDEFOBJS} );
  chop( $GlobHash_h{PREDEFOBJS} );

  $HSMContextDefines_s =~ s/CRYOBJ_PREDEFINES/$GlobHash_h{PREDEFOBJS}/;
  $HSMContextDefines_s =~ s/CRYOBJ_PREDEFINE_LENS/$GlobHash_h{PREDEFOBJSLEN}/;
  $HSMContextDefines_s =~ s/TOTALSUPPORTEDCRYOBJS/$GlobHash_h{TOTALSUPPCRYTOOBJS}/;
  $HSMContextDefines_s =~ s/CRYOBJ_TOTALOBJS/$GlobHash_h{TOTALSUPPCRYTOOBJS}/;
  $HSMContextDefines_s .= "\n" . "$GlobHash_h{HOSTHEADERDECLARATIONS}";

  $contentsGenFile_s =~ s/<\/CRYOBJ_TMPDECLARATION\/>/$HSMContextDefines_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_EcuSecu_CryObj_HTemp.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateHostCfgHTemp

# ----------------------------------------------------------------------------------------------------------------------
# GenerateHostCfgH: Generates the pre-compile time header file for host
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) HSM Cryptographic objects Common configuration [IN]
# return : None
# ----------------------------------------------------------------------------------------------------------------------

sub GenerateHostCfgH
{

  # Store supplied information
  my $nameAction_s        = $_[0];
  my $dirSource_s         = $_[1];
  my $dirDestination_s    = $_[2];
  my $ecucCryObjsDescs_ph = $_[3];

  # Load the template file
  my $nameTemplateFile_s = 'rba_EcuSecu_CryObj_Cfg.ht';

  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_EcuSecu', $dirSource_s . $nameTemplateFile_s );

  # Rearrange user defined enums in ascending order
  my @Cont_a = split( "\n", $GlobHash_h{USERDEFOBJSENUM} );
  my %ArrangeUsrDef_h;
  my %DupliCheck_h;

  foreach my $line_s (@Cont_a)
  {
    chomp($line_s);    #remove EndOfLine if exists
    if ( $line_s =~ /RBA_CRYOBJ_.*_E\s*=\s*(.*),/ )
    {
      $ArrangeUsrDef_h{$line_s} = $1;
    }
  }

  #Reset the previous generated enums and generate the enums in ascending order
  $GlobHash_h{USERDEFOBJSENUM} = "//User Defined Enums \n";

  foreach my $key_s ( sort { $ArrangeUsrDef_h{$a} <=> $ArrangeUsrDef_h{$b} } keys %ArrangeUsrDef_h )
  {
    $GlobHash_h{USERDEFOBJSENUM} .= $key_s . "\n";
  }

  # Rearrange alias user defined enums in ascending order
  @Cont_a = split( "\n", $GlobHash_h{CRYOBJ_ALIASUSRDEF} );
  my %ArrangeAlUsrDef_h;

  foreach my $line_s (@Cont_a)
  {
    chomp($line_s);    #remove EndOfLine if exists
    if ( $line_s =~ /RBA_CRYOBJ_.*_E\s*=\s*(.*),/ )
    {
      $ArrangeAlUsrDef_h{$line_s} = $1;
    }
  }

  #Reset the previous generated enums and generate the enums in ascending order
  $GlobHash_h{CRYOBJ_ALIASUSRDEF} = "//Alias for User Defined Enums \n";

  foreach my $key_s ( sort { $ArrangeAlUsrDef_h{$a} <=> $ArrangeAlUsrDef_h{$b} } keys %ArrangeAlUsrDef_h )
  {
    $GlobHash_h{CRYOBJ_ALIASUSRDEF} .= $key_s . "\n";
  }

  #Remove the last extra "," and the EOL
  chop( $GlobHash_h{USERDEFOBJSENUM} );
  chop( $GlobHash_h{USERDEFOBJSENUM} );
  chop( $GlobHash_h{CRYOBJ_ALIASUSRDEF} );
  chop( $GlobHash_h{CRYOBJ_ALIASUSRDEF} );

  $MX18ContextDefines_s =~ s/CRYOBJ_USRDEFINES/$GlobHash_h{USERDEFOBJSENUM}/;
  $MX18ContextDefines_s =~ s/CRYOBJ_ALIASUSRDEF/$GlobHash_h{CRYOBJ_ALIASUSRDEF}/;
  $MX18ContextDefines_s =~ s/CRYOBJ_USRDEFINE_LENS/$GlobHash_h{USERDEFOBJLENSENUM}/;

  $MX18ContextDefines_s .= << "MX18CONTEXTDEFINES";
$CommonMx18HSMDefines_s
extern void rba_EcuSecu_100ms_Proc(void);
extern void rba_EcuSecu_Init_Proc(void);
MX18CONTEXTDEFINES

  $contentsGenFile_s =~ s/<\/CRYOBJ_DECLARATION\/>/$MX18ContextDefines_s/;
  $contentsGenFile_s =~ s/<\/CRYOBJ_HEADERS\/>//;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_EcuSecu_CryObj_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateHostCfgH

# ----------------------------------------------------------------------------------------------------------------------
# GenerateHSMCfgH: Generates the pre-compile time header file for HSM
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) HSM Cryptographic objects Common configuration [IN]
# return : None
# ----------------------------------------------------------------------------------------------------------------------

sub GenerateHSMCfgH
{

  # Store supplied information
  my $nameAction_s        = $_[0];
  my $dirSource_s         = $_[1];
  my $dirDestination_s    = $_[2];
  my $ecucCryObjsDescs_ph = $_[3];

  # Load the template file
  my $nameTemplateFile_s = 'rba_EcuSecu_CryObj_Cfg.ht';

  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_EcuSecu', $dirSource_s . $nameTemplateFile_s );

  $GlobHash_h{PREDEFOBJSLEN} = undef;

  # Generate enums for PreDefined Objects
  foreach my $ArrangeObjId_s (@ArrangeObjId_a)
  {
    my $CryObjKey_s   = 0;
    my $CryObjValue_s = 0;

    while ( ( $CryObjKey_s, $CryObjValue_s ) = each %ArrangeObjId_h )
    {
      if ( $CryObjKey_s eq $ArrangeObjId_s )
      {
        $GlobHash_h{PREDEFOBJS} .= << "PREDEFOBJS";
    $CryObjKey_s = $CryObjValue_s->{GlobalCommonID},
PREDEFOBJS
        if ( exists $ArrangeObjId_h{$ArrangeObjId_s}{DataLength} )
        {
          my $ToUpperCase_s = $CryObjKey_s;

          $ToUpperCase_s =~ tr/a-z/A-Z/;

          $GlobHash_h{PREDEFOBJSLEN} .= << "PREDEFOBJLEN";
// Length of $CryObjKey_s
#define ${ToUpperCase_s}_LEN $ArrangeObjId_h{$ArrangeObjId_s}{DataLength}
PREDEFOBJLEN
        }
      }    # if($CryObjKey_s eq $ArrangeObjId_s)
    }    # while (($CryObjKey_s,$CryObjValue_s) = each %ArrangeObjId_h)
  }    # foreach my $ArrangeObjId_s (@ArrangeObjId_a)

  #Remove the last extra "," and the EOL
  chop( $GlobHash_h{PREDEFOBJS} );
  chop( $GlobHash_h{PREDEFOBJS} );

  $HSMContextDefines_s =~ s/CRYOBJ_PREDEFINES/$GlobHash_h{PREDEFOBJS}/;
  $HSMContextDefines_s =~ s/CRYOBJ_PREDEFINE_LENS/$GlobHash_h{PREDEFOBJSLEN}/;
  $HSMContextDefines_s =~ s/TOTALSUPPORTEDCRYOBJS/$GlobHash_h{TOTALSUPPCRYTOOBJS}/;

  $HSMContextDefines_s .= << "HSMCONTEXTDEFINES";
$CommonMx18HSMDefines_s
/*Maximum FEE data size for Crypto Objects*/
#define RBA_CRYOBJ_MAXFEEDATASIZE $GlobHash_h{FEEMAXBLOCKSIZE}

/*Total MAC Storage entries*/
#define RBA_CRYOBJ_MACSTORAGENUM $NumofMemlaySections_s
/*MAC Size*/
#define RBA_CRYOBJ_MACSIZE $MacTagSize_s
// Truncated CMAC length.
#define RBA_CRYOBJ_TRUNCMACSIZE $TruncCMACLen_s
// Truncated CMAC length + the "integrity check done"" flag.
#define RBA_CRYOBJ_TRUNCMACPAVFLAGSIZE $TruncCMACPAVFlagLen_s

// BitMasks for Flags at rba_EcuSecuHSM_xConfig_cs.stFlags_u8
#define RBA_CRYOBJ_RTTDACTIVE_BM 0x02
#define RBA_CRYOBJ_RESETACTIVE_BM 0x04
#define RBA_CRYOBJ_SHEACTIVE_BM 0x08
#define RBA_CRYOBJ_SWITCHOVERENABLED_BM 0x10

$CommonEcScHSMDefines_s

/*Total Cryptographic Objects that are supported*/
#define RBA_CRYOBJ_TOTALPREDEFOBJS $GlobHash_h{TOTALSUPPCRYTOOBJS}

/*Total MX17 Public Keys Supported*/
#define RBA_CRYOBJ_TOTMX17KEYS $GlobHash_h{NUMPUBSUPPCRYTOOBJS}

/*Total configurable AES Keys Supported*/
#define RBA_CRYOBJ_TOTAESCONFIGKEYS $GlobHash_h{NUMAESCONSUPPCRYTOOBJS}

/*Total generated AES Keys Supported*/
#define RBA_CRYOBJ_TOTAESGENKEYS $GlobHash_h{NUMAESGENSUPPCRYTOOBJS}

/*Total AES keys (Configurable + generated)*/
#define RBA_CRYOBJ_TOTAESKEYS (RBA_CRYOBJ_TOTAESCONFIGKEYS + RBA_CRYOBJ_TOTAESGENKEYS)

/*Total Certificates Supported*/
#define RBA_CRYOBJ_TOTCERTIFS $GlobHash_h{NUMCERTSUPPCRYTOOBJS}

/*Total MX17 Symmetric Supported*/
#define RBA_CRYOBJ_TOTMX17SYMM $GlobHash_h{NUMSYMMSUPPCRYTOOBJS}

/*Total OID Supported*/
#define RBA_CRYOBJ_TOTOIDS $GlobHash_h{NUMOIDSUPPCRYTOOBJS}

/*Total RSA Keys Supported*/
#define RBA_CRYOBJ_TOTRSAS $GlobHash_h{NUMRSASUPPCRYTOOBJS}

/*Total Secret Data Supported*/
#define RBA_CRYOBJ_TOTSECDATA $GlobHash_h{NUMSECSUPPCRYTOOBJS}

/* If DFlash encryption is supported or not*/
#define RBA_CRYOBJ_DFLASHENC $DFlashEncryptionActive_s
HSMCONTEXTDEFINES

  $HSMContextDefines_s =~ s/CRYOBJ_TOTALOBJS/$GlobHash_h{TOTALSUPPCRYTOOBJS}/;
  $HSMContextDefines_s .= "\n" . "$GlobHash_h{HSMHEADERDECLARATIONS} ";

  $contentsGenFile_s =~ s/<\/CRYOBJ_HEADERS\/>/#include "fee_cfg.h"/;
  $contentsGenFile_s =~ s/<\/CRYOBJ_DECLARATION\/>/$HSMContextDefines_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_EcuSecu_CryObj_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateHSMCfgH

# ----------------------------------------------------------------------------------------------------------------------
# GenerateHostFeeExport: Generates the pre-compile time FEE Export file for host.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) HSM Cryptographic objects Common configuration [IN]
# return : None
# ----------------------------------------------------------------------------------------------------------------------
sub GenerateHostFeeExport
{

  # Store supplied information
  my $nameAction_s        = $_[0];
  my $dirSource_s         = $_[1];
  my $dirReport_s         = $_[2];
  my $ecucCryObjsDescs_ph = $_[3];

  # Input FEE Report file from HSM Build.
  my $FeeXMLInput_s = $dirSource_s . "EcuSecu_Fee_confdata.xmlt";

  #check if Fee_Report.txt exists
  if ( !( -e $FeeXMLInput_s ) )
  {

    # The SDOM checkouts the file with an extra _confdata appended.
    $FeeXMLInput_s = $dirSource_s . "EcuSecu_Fee_confdata_confdata.xmlt";

    if ( !( -e $FeeXMLInput_s ) )
    {
      conf_process::Exit("ERROR ($nameAction_s): The $FeeXMLInput_s does not exist in EcuSecu Package!");
    }
  }

  my $FeeXMLOutput_s = "EcuSecu_Fee_Export.xml";

  #Open a file handle
  if ( not open( FILE, "< $FeeXMLInput_s" ) )
  {

    conf_process::Exit("ERROR ($nameAction_s): cannot open $FeeXMLInput_s in EcuSecu Package !");
  }
  else
  {
    local $/ = undef;

    my $content = <FILE>;

    my @FeeExportDump_s = split /\r\n|\n|\r/, $content;

    my $TempBufferFileContents_s;

    my $cont_s = 0;

    # Extract the xml part from the Fee report.
    foreach my $TempLine_s (@FeeExportDump_s)
    {
      $TempBufferFileContents_s .= $TempLine_s . "\n";

      if ( $TempLine_s =~ /<FEE_BLOCK_SHORT_NAME>(.*)<\/FEE_BLOCK_SHORT_NAME>/ )
      {

        my $BlockName_s = $1;

        # For all FEE relevant crpytographic Objects the CMAC and CMAC Flag is stored.
        if ( exists $ArrangeObjId_h{$BlockName_s}{DataFeePersistentID} )
        {
          $TempBufferFileContents_s .= "            <FEE_CMAC_STORED>TRUE<\/FEE_CMAC_STORED>\n";
        }
        else
        {
          $TempBufferFileContents_s .= "            <FEE_CMAC_STORED>FALSE<\/FEE_CMAC_STORED>\n";
        }

        #print $BlockName_s."\n";

        # if the predefined object is configured
        if ( exists $ecucCryObjsDescs_ph->{'ByName'}->{$BlockName_s} )
        {

          # get the object type
          my $CryObjType_s = $ecucCryObjsDescs_ph->{'ByName'}->{$BlockName_s}->{'rba_EcuSecu_ObjectType'};

          # get the hash for the configuration
          my $CryObj_ph = $ecucCryObjsDescs_ph->{'ByName'}->{$BlockName_s};

          # Handle the AES keys
          if ( $CryObjType_s eq 'RBA_CRYOBJ_AESKEY_E' )
          {

            # get PAV Hint
            my $PAVHint_s = $CryObj_ph->{'rba_EcuSecu_AES_PavString'};
            $TempBufferFileContents_s .= "            <!-- PAV Hint : $PAVHint_s -->\n";
            if ( $CryObj_ph->{'rba_EcuSecu_AES_PavChoice'} eq 'rba_CryObj_PAV_Relevant_e' )
            {
              $TempBufferFileContents_s .= "            <FEE_PAV>TRUE<\/FEE_PAV>\n";
            }
            else
            {
              $TempBufferFileContents_s .= "            <FEE_PAV>FALSE<\/FEE_PAV>\n";
            }
          }

          # Handle the Secret Data
          if ( $CryObjType_s eq 'RBA_CRYOBJ_SECRETDATA_E' )
          {
            my $PAVHint_s = $CryObj_ph->{'rba_EcuSecu_SecData_PavString'};
            $TempBufferFileContents_s .= "            <!-- PAV Hint : $PAVHint_s -->\n";

            if ( $CryObj_ph->{'rba_EcuSecu_SecData_PavChoice'} eq 'rba_CryObj_PAV_Relevant_e' )
            {
              $TempBufferFileContents_s .= "            <FEE_PAV>TRUE<\/FEE_PAV>\n";
            }
            else
            {
              $TempBufferFileContents_s .= "            <FEE_PAV>FALSE<\/FEE_PAV>\n";
            }
          }

        }    # if($ecucCryObjsDescs_ph->{'ByName'}->{$ArrangeObjId_s})
        else
        {
          # PAV Flag is non configurable but has to be set by PAV
          if ( $BlockName_s =~ 'rba_CryObj_PAVFlag_e' )
          {
            $TempBufferFileContents_s .=
              "            <!-- PAV Hint : Set all Zeros (Very Important for DFlash init by HSM)-->\n";
            $TempBufferFileContents_s .= "            <FEE_PAV>TRUE<\/FEE_PAV>\n";
          }
          else
          {
            $TempBufferFileContents_s .= "            <!-- PAV Hint : Non PAV relevant  -->\n";
            $TempBufferFileContents_s .= "            <FEE_PAV>FALSE<\/FEE_PAV>\n";
          }
        }
      }    # if($TempBufferFileContents_s =~ /<FEE_BLOCK_SHORT_NAME>(.*)<\/FEE_BLOCK_SHORT_NAME>/)
    }    # while (<FILE>)

    close(FILE);

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$FeeXMLOutput_s\".");
    conf_process::GenerateFile( $dirReport_s . $FeeXMLOutput_s, $TempBufferFileContents_s );
  }    # else if(not open(FILE,"< $FeeXMLInput_s"))
} ## end sub GenerateHostFeeExport

# ----------------------------------------------------------------------------------------------------------------------
# GenerateHSMFeeExport: Generates the pre-compile time FEE Export file for HSM build
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) HSM Cryptographic objects information [IN]
# return : None
# ----------------------------------------------------------------------------------------------------------------------
sub GenerateHSMFeeExport
{

  # Store supplied information
  my $nameAction_s        = $_[0];
  my $dirSource_s         = $_[1];
  my $dirReport_s         = $_[2];
  my $ecucCryObjsDescs_ph = $_[3];

  # The following code generates the FEE Export file in the _bin directory.
  # This FEE Export file should also be copied to Mx18 along with the HSM Hex template
  my $FeeReportSrc_s     = $dirReport_s . "Fee_Export.xml";
  my $FeeReportDest_s    = $FeeReportSrc_s;
  my $FeeReportDestDir_s = $dirReport_s;

  $FeeReportDest_s =~ s/_out/_bin/;
  $FeeReportDestDir_s =~ s/_out/_bin/;

  my $FeeXMLExport_s = $FeeReportDestDir_s . "EcuSecu_Fee_confdata.xmlt";

  #check if Fee_Report.txt exists
  if ( !( -e $FeeReportSrc_s ) )
  {
    conf_process::Exit("ERROR ($nameAction_s): The Fee_Export.xml has not been generated !");
  }

  if ( !-d $FeeReportDestDir_s )
  {
    my $dirs = eval { mkdir($FeeReportDestDir_s) };

    conf_process::Exit("ERROR ($nameAction_s): The _bin directory could not be created !") unless $dirs;
  }

  copy( $FeeReportSrc_s, $FeeReportDest_s )
    or conf_process::Exit("Failed to copy $FeeReportSrc_s to $FeeReportDest_s!");

  #Open a file handle
  if ( not open( FILE, "< $FeeReportDest_s" ) )
  {

    conf_process::Exit("ERROR ($nameAction_s): cannot open Fee_Export.xml in _bin folder !");
  }
  else
  {
    my @FeeExportDump_s = <FILE>;

    my $TempBufferFileContents_s;

    # Extract the xml part from the Fee report.
    foreach (@FeeExportDump_s)
    {
      $TempBufferFileContents_s .= $_;
    }
    close(FILE);

    $TempBufferFileContents_s =~ s/<FEE_BLOCKDESCRIPTOR>/<ECUSECU_EMU_BLOCK_CONFIG>/;
    $TempBufferFileContents_s =~ s/<\/FEE_BLOCKDESCRIPTOR>/<\/ECUSECU_EMU_BLOCK_CONFIG>/;

    # Use the open() function to create the file.
    unless ( open FILE, '>' . $FeeXMLExport_s )
    {
      conf_process::Exit("ERROR ($nameAction_s): Unable to create $FeeXMLExport_s !");
    }

    print FILE $TempBufferFileContents_s;

    # close the file.
    close FILE;

    # Delete the initially copied file
    unlink($FeeReportDest_s);
  } ## end else [ if ( not open( FILE, "< $FeeReportDest_s"...))]
} ## end sub GenerateHSMFeeExport

# ----------------------------------------------------------------------------------------------------------------------
# GenerateEcuSecuSrvCfgH: Generates the pre-compile time header file for EcuSecuSrv
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) HSM Cryptographic objects Common configuration [IN]
# return : None
# ----------------------------------------------------------------------------------------------------------------------
sub GenerateEcuSecuSrvCfgH
{

  # Store supplied information
  my $nameAction_s        = $_[0];
  my $dirSource_s         = $_[1];
  my $dirDestination_s    = $_[2];
  my $ecucCryObjsDescs_ph = $_[3];

  # Load the template file
  my $nameTemplateFile_s = 'rba_EcuSecu_CryObj_Cfg.ht';

  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_EcuSecu', $dirSource_s . $nameTemplateFile_s );

  $EcuSecuSrvContextDefines_s .= << "ECSCHEADERDEFS";
$CommonEcScHSMDefines_s
ECSCHEADERDEFS

  $contentsGenFile_s =~ s/<\/CRYOBJ_DECLARATION\/>/$EcuSecuSrvContextDefines_s/;
  $contentsGenFile_s =~ s/<\/CRYOBJ_HEADERS\/>//;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_EcuSecu_CryObj_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateEcuSecuSrvCfgH

# ----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates the report file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) NvMCommon configuration [IN]
# $_[4]: Reference to (already prepared) NvMBlockDescriptor information [IN]
# return : None
# ----------------------------------------------------------------------------------------------------------------------
sub GenerateReport
{

  # Store supplied information
  my $nameAction_s        = $_[0];
  my $dirSource_s         = $_[1];
  my $dirDestination_s    = $_[2];
  my $ecucCommon_ph       = $_[3];
  my $ecucCryObjsDescs_ph = $_[4];
}

# ----------------------------------------------------------------------------------------------------------------------
# Ascii_to_hex: Convert ascii string to hex string
# Parameters:
# $_[0]: ASCII string [IN]
# return : Hex String
# ----------------------------------------------------------------------------------------------------------------------
sub Ascii_to_hex ($)
{

  # # Convert each ASCII character to a two-digit hex number.
  ( my $str = shift ) =~ s/(.|\n)/sprintf("%02lx", ord $1)/eg;
  return $str;
}

# ----------------------------------------------------------------------------------------------------------------------
# RemWhiteSpacesToUppercase: Remove white spaces and translate lowecase to upper case.
#
# Parameters:
# $_[0]: String [IN]
# return : uppercase string without spaces.
# ----------------------------------------------------------------------------------------------------------------------
sub RemWhiteSpacesToUppercase
{

  # Remove white spaces
  $_[0] =~ s/\s+|[.]/_/g;

  # Translate lower case to upper case
  $_[0] =~ tr/a-z/A-Z/;

  return ( 'RBA_CRYOBJ_' . $_[0] . '_' . $_[1] . '_E' );
}

# ----------------------------------------------------------------------------------------------------------------------
# InterpretShortForm_ReturnLongForm: Convert the short form strings configured by the user
# to the machine understandable form. The user might configure 00+. but this has to be interpreted as
# 00000000...till $MaxLength_s
# Parameters:
# $_[0]: String [IN]
# $_[1]: Maximum length of the string [IN]
# $_[2]: Name Action [IN]
# $_[3]: Configuration Tag [IN]
# return : Long form of the user configured string
# ----------------------------------------------------------------------------------------------------------------------
sub InterpretShortForm_ReturnLongForm
{
  my $IpString_s   = $_[0];
  my $MaxLength_s  = $_[1];
  my $NameAction_s = $_[2];
  my $ConfigTag_s  = $_[3];
  my $SpecMess_s   = $_[4];

  # Check if short form with repeat pattern is used. The repeat pattern has '+' after the repeat string
  my $numberofPlus_s = () = $IpString_s =~ /\+/gi;

  # Short form used
  if ( $numberofPlus_s == 1 )
  {

    # get the pattern to be repeated
    my $RepPattern_s = substr( $IpString_s, 0, index( $IpString_s, '+' ) );

    # Length of the repeat pattern
    my $lenPattern_s = length($RepPattern_s);

    # Check if the repeat pattern has even number of length
    if ( $lenPattern_s % 2 )
    {
      conf_process::Exit("ERROR ($NameAction_s):$SpecMess_s: $ConfigTag_s has odd number of hex data characters!");
    }

    # hex data has 2 characters
    $lenPattern_s = $lenPattern_s / 2;

    # Number of repeat patterns
    my $NumOfRepPat_s = int( $MaxLength_s / $lenPattern_s );

    # part of the repeat pattern if the repeat pattern does not exactly divide the $lenPattern_s
    my $NumOfRepPatSpill_s = ( $MaxLength_s % $lenPattern_s ) * 2;

    my $LoopIdx_s = 0;

    $IpString_s = "";

    # Append the repeat pattern
    while ( $LoopIdx_s < $NumOfRepPat_s )
    {
      $IpString_s .= $RepPattern_s;
      $LoopIdx_s++;
    }

    $IpString_s .= substr( $RepPattern_s, 0, $NumOfRepPatSpill_s );

  } ## end if ( $numberofPlus_s ==...)
  elsif ( $numberofPlus_s > 1 )
  {
    conf_process::Exit(
      "ERROR ($NameAction_s): $SpecMess_s :
        $ConfigTag_s has invalid pattern. i.e. multiple \"+\" characters detected. !"
    );
  }

  return ($IpString_s);
} ## end sub InterpretShortForm_ReturnLongForm

# ----------------------------------------------------------------------------------------------------------------------
# CreateCstyleArray: transform the user configured string to C style array.
# Parameters:
# $_[0]: String [IN]
# $_[1]: Maximum length of the string [IN]
# $_[2]: Name Action [IN]
# $_[3]: Configuration Tag [IN]
# $_[4]: Specific Message in case of an error [IN]
# return : C style array
# ----------------------------------------------------------------------------------------------------------------------
sub CreateCstyleArray
{
  my $IpString_s   = $_[0];
  my $MaxLength_s  = $_[1];
  my $NameAction_s = $_[2];
  my $ConfigTag_s  = $_[3];
  my $SpecMess_s   = $_[4];
  my $totalCount_s = 0;
  my $count_s      = 0;

  $IpString_s =
    InterpretShortForm_ReturnLongForm( $IpString_s, $MaxLength_s, $NameAction_s, $ConfigTag_s, $SpecMess_s );

  $IpString_s =~ s/[\n\r\s]+//g;
  my @array = ( $IpString_s =~ m/../g );
  my $OpString_s;

  # Add each array element to the c style array
  foreach (@array)
  {
    $OpString_s .= "0x" . "$_" . ',';

    $totalCount_s++;
    $count_s++;

    if ( $count_s == 8 )
    {
      $OpString_s .= "\n    ";
      $count_s = 0;
    }
  }

  # Remove the extra ','
  chop($OpString_s);

  # if the lenght is multiple of 8 then an extra chop is required
  if ( $totalCount_s && ( $count_s == 0 ) )
  {
    chop($OpString_s);
    chop($OpString_s);
  }

  #If the length check has to be done.
  if ( $MaxLength_s != 0 )
  {

    # Check if the length matches the Cryptographic Object
    if ( $totalCount_s != $MaxLength_s )
    {
      conf_process::Exit("ERROR ($NameAction_s): $SpecMess_s : The length of $ConfigTag_s should be $MaxLength_s!");
    }
  }

  return ( $OpString_s, $totalCount_s );
} ## end sub CreateCstyleArray

# ----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
# ----------------------------------------------------------------------------------------------------------------------

{
  1;
}
