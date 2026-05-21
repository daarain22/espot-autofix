#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:BASD$
# $Namespace_:\Comp\rba_EcuSecu$
# $Class_____:PM$
# $Name______:rba_EcuSecu_CryObj_PreEcucProc_Ext$
# $Variant___:AR40.3.0.2$
# $Revision__:0$
#**********************************************************************************************************************
#</BASDKey>

package rba_EcuSecu_CryObj_PreProcess_Ext;
use warnings;
use strict;
use conf_process;
use File::Basename;

#**********************************************************************************************************************
# Preprocessing methods
#**********************************************************************************************************************
#----------------------------------------------------------------------------------------------------------------------
# GetBlockDescriptors: Checks the validity of the block descriptors and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to the (preprocessed) common configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetObjectDescriptors {

    # Store supplied information
    my $nameAction_s   = $_[0];
    my $ecuc_ph        = $_[1];
    my $CryObjTypes_ph = $_[2];
    my %result_h;

    #Check for duplicate user names
    my %DupliNameCheck_h;
    my $UserDefNames_s;
    my $UserDefNamesDupl_s;

    # Get the ECUC values
    #Check existence of HSM Cryptographic Objects configuration
    if ( !defined($ecuc_ph) ) {
        conf_process::Exit(
            "ERROR ($nameAction_s): No rba_EcuSecu Cryptographic Objects ECU configuration values found!");
    }

    # AES Keys
    if ( exists $ecuc_ph->{'rba_EcuSecu_AES_Keys'} ) {
        my $CryObj_pa = $ecuc_ph->{'rba_EcuSecu_AES_Keys'};

        #Alowed PreDefined Objects for AES Keys
        my @AllowedPreDefObj_a = (
            'rba_CryObj_AESKey_16_2_1_e',  'rba_CryObj_AESKey_16_2_2_e',
            'rba_CryObj_AESKey_16_2_3_e',  'rba_CryObj_AESKey_16_2_4_e',
            'rba_CryObj_AESKey_16_2_5_e',  'rba_CryObj_AESKey_16_2_6_e',
            'rba_CryObj_AESKey_16_2_7_e',  'rba_CryObj_AESKey_16_2_8_e',
            'rba_CryObj_AESKey_16_2_9_e',  'rba_CryObj_AESKey_16_2_10_e',
            'rba_CryObj_AESKey_16_2_11_e', 'rba_CryObj_AESKey_16_2_12_e',
            'rba_CryObj_AESKey_16_2_13_e', 'rba_CryObj_AESKey_16_2_14_e',
            'rba_CryObj_AESKey_16_2_15_e', 'rba_CryObj_AESKey_16_2_16_e',
            'rba_CryObj_AESKey_16_2_17_e', 'rba_CryObj_AESKey_16_2_18_e',
            'rba_CryObj_AESKey_16_2_19_e', 'rba_CryObj_AESKey_16_2_20_e',
            'rba_CryObj_AESKey_SafeKey_e', 'rba_CryObj_AESKey_UnsafeKey_e',
            'rba_CryObj_AESKey_Master_e',  'rba_CryObj_AESKey_None_e'
        );

        #Alowed Algorithm
        my @AllowedAlgoIdent_a = (
            'RBA_CRYOBJ_AES_ECB_128_E',  'RBA_CRYOBJ_AES_CBC_128_E',
            'RBA_CRYOBJ_AES_OFB_128_E',  'RBA_CRYOBJ_AES_CFB_128_E',
            'RBA_CRYOBJ_AES_CTR_128_E',  'RBA_CRYOBJ_AES_XTS_128_E',
            'RBA_CRYOBJ_AES_CMAC_128_E', 'RBA_CRYOBJ_AES_GCM_128_E'
        );

        #Alowed Check
        my @AllowedCheck_a = ( 'rba_CryObj_AESKey_Allowed_e', 'rba_CryObj_AESKey_Forbidden_e' );

        my %DupliCheck_h;
        my %MasterKeyCheck_h;
        my %EncrKeyCheck_h;
        my %MasterKeyStore_h;
        my %UserDefinedIds_h;

        foreach my $CryObj_ph ( @{$CryObj_pa} ) {

            # Extend the action name with block information for better error reporting
            my $nameCryObj_s = ${$CryObj_ph}{'rba_EcuSecu_AES_PreDefObj'}{'content'};

            # Get the configuration hash name
            my $ErrCryObj_s = ${$CryObj_ph}{'rba_EcuSecu_AES_Keys__KEY'}{'content'};

            # Check if the predefined is reused
            if ( exists $DupliCheck_h{$nameCryObj_s} ) {
                conf_process::Exit(
"ERROR ($nameAction_s): $ErrCryObj_s :\"Predefined Object for AES Key\" should be unique to a particular AES Key.
Predefined Object $nameCryObj_s already used by $DupliCheck_h{$nameCryObj_s} !"
                );
            }

            $DupliCheck_h{$nameCryObj_s} = $ErrCryObj_s;

            my $nameActionWithCryObj_s = $nameAction_s . " (EcuSecu Cryptographic Object: $ErrCryObj_s)";

            #Extract PreDefined Object ID
            GetEcucValueEnumeration( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_AES_PreDefObj',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, \@AllowedPreDefObj_a );

            #Extract Check mode
            GetEcucValueEnumeration( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_AES_CheckMode',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, \@AllowedCheck_a, undef, 'rba_EcuSecu_AES_CheckModeId' );

            #Extract PreDefined Object ID of Encryption AES Key
            GetEcucValueEnumeration( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_AES_EncrKey',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, \@AllowedPreDefObj_a );

            # Store the Encryption key for further checks
            $EncrKeyCheck_h{$ErrCryObj_s} = ${$CryObj_ph}{'rba_EcuSecu_AES_EncrKey'}{'content'};

            #Extract PreDefined Object ID of Master AES Key
            GetEcucValueEnumeration( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_AES_MasterKey',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, \@AllowedPreDefObj_a );

            # Store the master key for further checks
            $MasterKeyCheck_h{$ErrCryObj_s} = ${$CryObj_ph}{'rba_EcuSecu_AES_MasterKey'}{'content'};

            #The Master Key should not be self-referenced
            if ( ${$CryObj_ph}{'rba_EcuSecu_AES_MasterKey'}{'content'} eq
                ${$CryObj_ph}{'rba_EcuSecu_AES_PreDefObj'}{'content'} )
            {
                conf_process::Exit(
"ERROR ($nameAction_s): $ErrCryObj_s : The \"AES Key Update Policy\" for a slave key should be pointing to Master Key.
For a Master Key it should be set to \"Master Key\". Here the Master Key is self-referenced.
i.e. the Predefined Object is same as the Master Key!"
                );
            }

            #Extract Algorithm
            GetEcucValueEnumeration( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_AES_AlgoIdent',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, \@AllowedAlgoIdent_a, undef, 'rba_EcuSecu_AES_AlgoIdentId' );

            #Extract User Defined ID
            GetEcucValueInteger( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_AES_IdNum',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, 0, 255 );

            if ( exists ${$CryObj_ph}{'rba_EcuSecu_AES_IdNum'}{'content'} ) {
                if ( !exists $UserDefinedIds_h{ ${$CryObj_ph}{'rba_EcuSecu_AES_IdNum'}{'content'} } ) {
                    $UserDefinedIds_h{ ${$CryObj_ph}{'rba_EcuSecu_AES_IdNum'}{'content'} } = $ErrCryObj_s;
                }
                else {
                    conf_process::Exit(
"ERROR ($nameAction_s): $ErrCryObj_s : The \"User Defined Number for the AES Key\" should be unique
                        to a AES Key. It cannot be reused !"
                    );
                }
            }    #if(${$CryObj_ph}{'rba_EcuSecu_AES_IdNum'}{'content'})

            #Extract User Defined Name
            GetEcucValueString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_AES_Name',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

            $UserDefNames_s = ${$CryObj_ph}{'rba_EcuSecu_AES_Name'}{'content'};

            if ( exists $UserDefinedIds_h{$UserDefNames_s} ) {

                $UserDefNamesDupl_s = $UserDefinedIds_h{$UserDefNames_s};

                conf_process::Exit(
                    "ERROR ($nameAction_s): Same User Defined Names detected for $ErrCryObj_s and
$UserDefNamesDupl_s.The User Defined Names should be unique"
                );

            }
            else {
                $UserDefinedIds_h{$UserDefNames_s} = $ErrCryObj_s;
            }

            #Extract conf hash key
            GetEcucValueString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_AES_Keys__KEY',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

            #Alowed PAV Choice
            my @AllowedPAVChoice_a = ( 'rba_CryObj_PAV_Relevant_e', 'rba_CryObj_PAV_Ignore_e' );

            #Extract PAV Choice
            GetEcucValueEnumeration( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_AES_PavChoice',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, \@AllowedPAVChoice_a );

            #Extract PAV hint
            GetEcucValueString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_AES_PavString',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

            # Test String
            GetEcucValueHexString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_AES_TestString',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 0 );

            #type
            PutCryObjType(
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                $CryObjTypes_ph->{'AESKEY'}{ObjectType},
                $CryObjTypes_ph->{'AESKEY'}{Id}
            );
        }

        # iterate through all the Master Keys used. This checks if the Master Key is configured as a AES key.
        while ( ( my $Err_s, my $MasterKey_s ) = each %MasterKeyCheck_h ) {
            if (
                !( exists $DupliCheck_h{$MasterKey_s} )
                and (   ( $MasterKey_s ne 'rba_CryObj_AESKey_SafeKey_e' )
                    and ( $MasterKey_s ne 'rba_CryObj_AESKey_UnsafeKey_e' )
                    and ( $MasterKey_s ne 'rba_CryObj_AESKey_Master_e' ) )
              )
            {
                conf_process::Exit(
                    "ERROR ($nameAction_s):Error in $Err_s.
                    \"AES Key Update Policy\" : The Master Keys referenced by this Key should also be
                    configured as a AES Key. Here the master key $MasterKey_s is not configured as a AES Key!"
                );
            }

            # Check if only one master key is configured
            if (    ( $MasterKey_s ne 'rba_CryObj_AESKey_SafeKey_e' )
                and ( $MasterKey_s ne 'rba_CryObj_AESKey_UnsafeKey_e' )
                and ( $MasterKey_s ne 'rba_CryObj_AESKey_Master_e' ) )
            {
                $MasterKeyStore_h{$MasterKey_s} = $Err_s;
            }
        }

        if ( keys %MasterKeyStore_h > 1 ) {
            my $MultMasterErr_s = undef;
            while ( ( my $MasterKey_s, my $Err_s ) = each %MasterKeyStore_h ) {
                $MultMasterErr_s .= "Master Key " . $MasterKey_s . " in " . $Err_s . "\n";
            }

            conf_process::Exit(
                "ERROR ($nameAction_s):$MultMasterErr_s :
            \"AES Key Update Policy\" : There can only be one AES Master Key configured.
            But we have detected multiple AES Master Keys !"
            );
        }

        # iterate through all the Master Keys used
        while ( ( my $Err_s, my $EncrKey_s ) = each %EncrKeyCheck_h ) {
            if ( !( exists $DupliCheck_h{$EncrKey_s} ) and ( ( $EncrKey_s ne 'rba_CryObj_AESKey_None_e' ) ) ) {
                conf_process::Exit(
                    "ERROR ($nameAction_s):Error in $Err_s.
\"AES Key Readback Policy\" : The Encryption key $EncrKey_s is not configured as a AES Key!"
                );
            }
        }

    }    #if($ecuc_ph->{'rba_EcuSecu_AES_Keys'})

    if ( exists $ecuc_ph->{'rba_EcuSecu_RSA_Keys'} ) {
        my $CryObj_pa = $ecuc_ph->{'rba_EcuSecu_RSA_Keys'};

        #Alowed PreDefined Objects
        my @AllowedPreDefObj_a = (
            'rba_CryObj_RSAKey_128_1_e', 'rba_CryObj_RSAKey_128_2_e',
            'rba_CryObj_RSAKey_128_3_e', 'rba_CryObj_RSAKey_128_4_e',
            'rba_CryObj_RSAKey_128_5_e', 'rba_CryObj_RSAKey_128_6_e',
            'rba_CryObj_RSAKey_256_1_e', 'rba_CryObj_RSAKey_256_2_e',
            'rba_CryObj_RSAKey_256_3_e', 'rba_CryObj_RSAKey_256_4_e',
            'rba_CryObj_RSAKey_256_5_e', 'rba_CryObj_RSAKey_256_6_e'
        );

        my %DupliCheck_h;
        my %UserDefinedIds_h;

        foreach my $CryObj_ph ( @{$CryObj_pa} ) {

            # Extend the action name with block information for better error reporting
            my $nameCryObj_s = ${$CryObj_ph}{'rba_EcuSecu_RSA_PreDefObj'}{'content'};

            # Get the configuration hash name
            my $ErrCryObj_s = ${$CryObj_ph}{'rba_EcuSecu_RSA_Keys__KEY'}{'content'};

            # Check if the predefined is reused
            if ( exists $DupliCheck_h{$nameCryObj_s} ) {
                conf_process::Exit(
"ERROR ($nameAction_s): $ErrCryObj_s : \"PreDefined Object for RSA Key\" should be unique to a particular RSA Key.
Predefined Object $nameCryObj_s already used by $DupliCheck_h{$nameCryObj_s} !"
                );
            }

            my $nameActionWithCryObj_s = $nameAction_s . " (EcuSecu Cryptographic Object: $ErrCryObj_s)";

            #Extract PreDefined Object ID
            GetEcucValueEnumeration( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_RSA_PreDefObj',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, \@AllowedPreDefObj_a );

            #Extract User Defined Name
            GetEcucValueString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_RSA_Name',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

            $UserDefNames_s = ${$CryObj_ph}{'rba_EcuSecu_RSA_Name'}{'content'};

            if ( exists $UserDefinedIds_h{$UserDefNames_s} ) {

                $UserDefNamesDupl_s = $UserDefinedIds_h{$UserDefNames_s};

                conf_process::Exit(
                    "ERROR ($nameAction_s): Same User Defined Names detected for $ErrCryObj_s and
$UserDefNamesDupl_s.The User Defined Names should be unique"
                );

            }
            else {
                $UserDefinedIds_h{$UserDefNames_s} = $ErrCryObj_s;
            }

            # Key Exponent
            GetEcucValueHexString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_RSA_KeyExponent',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

            # Key String
            GetEcucValueHexString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_RSA_KeyString',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

            #Extract conf hash key
            GetEcucValueString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_RSA_Keys__KEY',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

            #Extract User Defined ID
            GetEcucValueInteger( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_RSA_IdNum',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, 0, 255 );

            if ( exists ${$CryObj_ph}{'rba_EcuSecu_RSA_IdNum'}{'content'} ) {
                if ( !exists $UserDefinedIds_h{ ${$CryObj_ph}{'rba_EcuSecu_RSA_IdNum'}{'content'} } ) {
                    $UserDefinedIds_h{ ${$CryObj_ph}{'rba_EcuSecu_RSA_IdNum'}{'content'} } = $ErrCryObj_s;
                }
                else {
                    conf_process::Exit(
"ERROR ($nameAction_s): $ErrCryObj_s : The \"User Defined Number for the RSA Key\" should be unique
                        to a RSA Key. \"User Defined Number for the RSA Key\" cannot be reused !"
                    );
                }
            }    #if(${$CryObj_ph}{'rba_EcuSecu_AES_IdNum'}{'content'})

            #type
            PutCryObjType(
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                $CryObjTypes_ph->{'RSAKEY'}{ObjectType},
                $CryObjTypes_ph->{'RSAKEY'}{Id}
            );

            $DupliCheck_h{$nameCryObj_s} = $ErrCryObj_s;
        }
    }    #if($ecuc_ph->{'rba_EcuSecu_RSA_Keys'})

    if ( exists $ecuc_ph->{'rba_EcuSecu_SecretData'} ) {
        my $CryObj_pa = $ecuc_ph->{'rba_EcuSecu_SecretData'};

        #Alowed PreDefined Objects
        my @AllowedPreDefObj_a = (
            'rba_CryObj_SecData_256_1_1_e', 'rba_CryObj_SecData_256_1_2_e',
            'rba_CryObj_SecData_256_1_3_e', 'rba_CryObj_SecData_128_1_1_e',
            'rba_CryObj_SecData_128_1_2_e', 'rba_CryObj_SecData_128_1_3_e',
            'rba_CryObj_SecData_64_1_1_e',  'rba_CryObj_SecData_64_1_2_e',
            'rba_CryObj_SecData_64_1_3_e',  'rba_CryObj_SecData_32_1_1_e',
            'rba_CryObj_SecData_32_1_2_e',  'rba_CryObj_SecData_32_1_3_e',
            'rba_CryObj_SecData_256_2_1_e', 'rba_CryObj_SecData_256_2_2_e',
            'rba_CryObj_SecData_128_2_1_e', 'rba_CryObj_SecData_128_2_2_e',
            'rba_CryObj_SecData_64_2_1_e',  'rba_CryObj_SecData_64_2_2_e',
            'rba_CryObj_SecData_32_2_1_e',  'rba_CryObj_SecData_32_2_2_e'
        );

        my %DupliCheck_h;
        my %UserDefinedIds_h;

        foreach my $CryObj_ph ( @{$CryObj_pa} ) {

            # Extend the action name with block information for better error reporting
            my $nameCryObj_s = ${$CryObj_ph}{'rba_EcuSecu_SecData_PreDefObj'}{'content'};

            # Get the configuration hash name
            my $ErrCryObj_s = ${$CryObj_ph}{'rba_EcuSecu_SecretData__KEY'}{'content'};

            # Check if the predefined is reused
            if ( exists $DupliCheck_h{$nameCryObj_s} ) {
                conf_process::Exit(
"ERROR ($nameAction_s): $ErrCryObj_s : \"PreDefined Object for Secret Data\" should be unique to a particular Secret Data.
Predefined Object $nameCryObj_s already used by $DupliCheck_h{$nameCryObj_s} !"
                );
            }

            my $nameActionWithCryObj_s = $nameAction_s . " (EcuSecu Cryptographic Object: $ErrCryObj_s)";

            #Extract PreDefined Object ID
            GetEcucValueEnumeration(
                $CryObj_ph, $nameActionWithCryObj_s,
                'rba_EcuSecu_SecData_PreDefObj',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, \@AllowedPreDefObj_a
            );

            #Extract User Defined Name
            GetEcucValueString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_SecData_Name',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

            $UserDefNames_s = ${$CryObj_ph}{'rba_EcuSecu_SecData_Name'}{'content'};

            if ( exists $UserDefinedIds_h{$UserDefNames_s} ) {

                $UserDefNamesDupl_s = $UserDefinedIds_h{$UserDefNames_s};

                conf_process::Exit(
                    "ERROR ($nameAction_s): Same User Defined Names detected for $ErrCryObj_s and
$UserDefNamesDupl_s.The User Defined Names should be unique"
                );

            }
            else {
                $UserDefinedIds_h{$UserDefNames_s} = $ErrCryObj_s;
            }

            #Extract User Defined ID
            GetEcucValueInteger( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_SecData_IdNum',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, 0, 255 );

            if ( exists ${$CryObj_ph}{'rba_EcuSecu_SecData_IdNum'}{'content'} ) {
                if ( !exists $UserDefinedIds_h{ ${$CryObj_ph}{'rba_EcuSecu_SecData_IdNum'}{'content'} } ) {
                    $UserDefinedIds_h{ ${$CryObj_ph}{'rba_EcuSecu_SecData_IdNum'}{'content'} } = $ErrCryObj_s;
                }
                else {
                    conf_process::Exit(
                        "ERROR ($nameAction_s): $ErrCryObj_s : The \"User Defined Number for the Secret Data\" should
                        be unique to a Secret Data.\"User Defined Number for the Secret Data\" cannot be reused !"
                    );
                }
            }    #if(${$CryObj_ph}{'rba_EcuSecu_SecData_IdNum'}{'content'})

            # Test String
            GetEcucValueHexString(
                $CryObj_ph, $nameActionWithCryObj_s,
                'rba_EcuSecu_SecData_TestString',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 0
            );

            # init String
            GetEcucValueHexString(
                $CryObj_ph, $nameActionWithCryObj_s,
                'rba_EcuSecu_SecData_ValuesInit',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 0
            );

            #Extract conf hash key
            GetEcucValueString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_SecretData__KEY',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

            #Alowed PAV Choice
            my @AllowedPAVChoice_a = ( 'rba_CryObj_PAV_Relevant_e', 'rba_CryObj_PAV_Ignore_e' );

            #Extract PAV Choice
            GetEcucValueEnumeration(
                $CryObj_ph, $nameActionWithCryObj_s,
                'rba_EcuSecu_SecData_PavChoice',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, \@AllowedPAVChoice_a
            );

            #Extract PAV hint
            GetEcucValueString(
                $CryObj_ph, $nameActionWithCryObj_s,
                'rba_EcuSecu_SecData_PavString',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1
            );

            #type
            PutCryObjType(
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                $CryObjTypes_ph->{'SECDAT'}{ObjectType},
                $CryObjTypes_ph->{'SECDAT'}{Id}
            );

            $DupliCheck_h{$nameCryObj_s} = $ErrCryObj_s;
        }
    }    #if($ecuc_ph->{'rba_EcuSecu_SecretData'})

    if ( exists $ecuc_ph->{'rba_EcuSecu_Certificate'} ) {
        my $CryObj_pa = $ecuc_ph->{'rba_EcuSecu_Certificate'};

        #Alowed PreDefined Objects
        my @AllowedPreDefObj_a = (
            'rba_CryObj_Certificate_1_e', 'rba_CryObj_Certificate_2_e',
            'rba_CryObj_Certificate_3_e', 'rba_CryObj_Certificate_4_e'
        );

        #Alowed Certificate Classes
        my @AllowedCertClass_a = ( 'rba_CryObj_Certificate_Root_e', 'rba_CryObj_Certificate_User_e' );

        my %DupliCheck_h;
        my %UserDefinedIds_h;

        foreach my $CryObj_ph ( @{$CryObj_pa} ) {

            # Extend the action name with block information for better error reporting
            my $nameCryObj_s = ${$CryObj_ph}{'rba_EcuSecu_Certificate_PreDefObj'}{'content'};

            # Get the configuration hash name
            my $ErrCryObj_s = ${$CryObj_ph}{'rba_EcuSecu_Certificate__KEY'}{'content'};

            # Check if the predefined is reused
            if ( exists $DupliCheck_h{$nameCryObj_s} ) {
                conf_process::Exit(
"ERROR ($nameAction_s): $ErrCryObj_s : \"PreDefined Object for Certificate\" should be unique to a particular Certificate.
Predefined Object $nameCryObj_s already used by $DupliCheck_h{$nameCryObj_s} !"
                );
            }

            my $nameActionWithCryObj_s = $nameAction_s . " (EcuSecu Cryptographic Object: $ErrCryObj_s)";

            #Extract Certificate Class
            GetEcucValueEnumeration(
                $CryObj_ph, $nameActionWithCryObj_s,
                'rba_EcuSecu_Certificate_Class',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, \@AllowedCertClass_a, undef, 'rba_EcuSecu_Certificate_ClassId'
            );

            #Extract PreDefined Object ID
            GetEcucValueEnumeration(
                $CryObj_ph, $nameActionWithCryObj_s,
                'rba_EcuSecu_Certificate_PreDefObj',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, \@AllowedPreDefObj_a
            );

            #Extract User Defined Name
            GetEcucValueString(
                $CryObj_ph, $nameActionWithCryObj_s,
                'rba_EcuSecu_Certificate_Name',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1
            );

            $UserDefNames_s = ${$CryObj_ph}{'rba_EcuSecu_Certificate_Name'}{'content'};

            if ( exists $UserDefinedIds_h{$UserDefNames_s} ) {

                $UserDefNamesDupl_s = $UserDefinedIds_h{$UserDefNames_s};

                conf_process::Exit(
                    "ERROR ($nameAction_s): Same User Defined Names detected for $ErrCryObj_s and
$UserDefNamesDupl_s.The User Defined Names should be unique"
                );

            }
            else {
                $UserDefinedIds_h{$UserDefNames_s} = $ErrCryObj_s;
            }

            #Extract Subject
            GetEcucValueString(
                $CryObj_ph, $nameActionWithCryObj_s,
                'rba_EcuSecu_Certificate_Subject',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1
            );

            #Certificate String
            GetEcucValueHexString(
                $CryObj_ph, $nameActionWithCryObj_s,
                'rba_EcuSecu_Certificate_Cont',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1
            );

            #Extract conf hash key
            GetEcucValueString(
                $CryObj_ph, $nameActionWithCryObj_s,
                'rba_EcuSecu_Certificate__KEY',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1
            );

            #Extract User Defined ID
            GetEcucValueInteger(
                $CryObj_ph, $nameActionWithCryObj_s,
                'rba_EcuSecu_Certificate_IdNum',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, 0, 255
            );

            if ( exists ${$CryObj_ph}{'rba_EcuSecu_Certificate_IdNum'}{'content'} ) {
                if ( !exists $UserDefinedIds_h{ ${$CryObj_ph}{'rba_EcuSecu_Certificate_IdNum'}{'content'} } ) {
                    $UserDefinedIds_h{ ${$CryObj_ph}{'rba_EcuSecu_Certificate_IdNum'}{'content'} } = $ErrCryObj_s;
                }
                else {
                    conf_process::Exit(
"ERROR ($nameAction_s): $ErrCryObj_s : The \"User Defined Number for the Certificate\" should be unique
                        to a Certificate. \"User Defined Number for the Key\" cannot be reused !"
                    );
                }
            }    #if(${$CryObj_ph}{'rba_EcuSecu_Certificate_IdNum'}{'content'})

            #type
            PutCryObjType(
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                $CryObjTypes_ph->{'CERTIF'}{ObjectType},
                $CryObjTypes_ph->{'CERTIF'}{Id}
            );

            $DupliCheck_h{$nameCryObj_s} = $ErrCryObj_s;
        }
    }    #if($ecuc_ph->{'rba_EcuSecu_Certificate'})

    if ( exists $ecuc_ph->{'rba_EcuSecu_OID'} ) {
        my $CryObj_pa = $ecuc_ph->{'rba_EcuSecu_OID'};

        #Alowed PreDefined Objects
        my @AllowedPreDefObj_a =
          ( 'rba_CryObj_OID_1_e', 'rba_CryObj_OID_2_e', 'rba_CryObj_OID_3_e', 'rba_CryObj_OID_4_e' );

        my %DupliCheck_h;
        my %UserDefinedIds_h;

        foreach my $CryObj_ph ( @{$CryObj_pa} ) {

            # Extend the action name with block information for better error reporting
            my $nameCryObj_s = ${$CryObj_ph}{'rba_EcuSecu_OID_PreDefObj'}{'content'};

            # Get the configuration hash name
            my $ErrCryObj_s = ${$CryObj_ph}{'rba_EcuSecu_OID__KEY'}{'content'};

            # Check if the predefined is reused
            if ( exists $DupliCheck_h{$nameCryObj_s} ) {
                conf_process::Exit(
"ERROR ($nameAction_s): $ErrCryObj_s : \"PreDefined Object for Object Identifier\" should be unique to a particular OID.
Predefined Object $nameCryObj_s already used by $DupliCheck_h{$nameCryObj_s} !"
                );
            }

            my $nameActionWithCryObj_s = $nameAction_s . " (EcuSecu Cryptographic Object: $ErrCryObj_s)";

            #Extract PreDefined Object ID
            GetEcucValueEnumeration( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_OID_PreDefObj',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, \@AllowedPreDefObj_a );

            #Extract User Defined Name
            GetEcucValueString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_OID_Name',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

            $UserDefNames_s = ${$CryObj_ph}{'rba_EcuSecu_OID_Name'}{'content'};

            if ( exists $UserDefinedIds_h{$UserDefNames_s} ) {

                $UserDefNamesDupl_s = $UserDefinedIds_h{$UserDefNames_s};

                conf_process::Exit(
                    "ERROR ($nameAction_s): Same User Defined Names detected for $ErrCryObj_s and
$UserDefNamesDupl_s.The User Defined Names should be unique"
                );

            }
            else {
                $UserDefinedIds_h{$UserDefNames_s} = $ErrCryObj_s;
            }

            #Extract OID
            GetEcucValueDotted( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_OID_Dotted',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

            #Convert OID dotted to coded
            AddEcucValueDotted2Packed( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_OID_Dotted',
                'rba_EcuSecu_OID_Packed', \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

            #Extract conf hash key
            GetEcucValueString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_OID__KEY',
                \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

            #Extract User Defined ID
            GetEcucValueInteger( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_OID_IdNum',
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, 0, 255 );

            if ( exists ${$CryObj_ph}{'rba_EcuSecu_OID_IdNum'}{'content'} ) {
                if ( !exists $UserDefinedIds_h{ ${$CryObj_ph}{'rba_EcuSecu_OID_IdNum'}{'content'} } ) {
                    $UserDefinedIds_h{ ${$CryObj_ph}{'rba_EcuSecu_OID_IdNum'}{'content'} } = $ErrCryObj_s;
                }
                else {
                    conf_process::Exit(
                        "ERROR ($nameAction_s): $ErrCryObj_s : The \"User Defined Number for the Object Identifier\"
                        should be unique to a OID. It cannot be reused !"
                    );
                }
            }    #if(${$CryObj_ph}{'rba_EcuSecu_AES_IdNum'}{'content'})

            #type
            PutCryObjType(
                \%{ $result_h{'ByName'}{$nameCryObj_s} },
                $CryObjTypes_ph->{'OBJTID'}{ObjectType},
                $CryObjTypes_ph->{'OBJTID'}{Id}
            );

            $DupliCheck_h{$nameCryObj_s} = $ErrCryObj_s;
        }
    }    #if($ecuc_ph->{'rba_EcuSecu_OID'})

    if ( exists $ecuc_ph->{'rba_EcuSecu_LegacyKeys'} ) {
        if ( exists $ecuc_ph->{'rba_EcuSecu_LegacyKeys'}->{'rba_EcuSecu_PublicKey'} ) {
            my $CryObj_pa = $ecuc_ph->{'rba_EcuSecu_LegacyKeys'}->{'rba_EcuSecu_PublicKey'};

            #Alowed PreDefined Objects
            my @AllowedPreDefObj_a = (
                'rba_CryObj_MEDC17_PublicKey_1_e', 'rba_CryObj_MEDC17_PublicKey_2_e',
                'rba_CryObj_MEDC17_PublicKey_3_e', 'rba_CryObj_MEDC17_PublicKey_4_e'
            );

            my %DupliCheck_h;
            my %UserDefinedIds_h;

            foreach my $CryObj_ph ( @{$CryObj_pa} ) {

                # Extend the action name with block information for better error reporting
                my $nameCryObj_s = ${$CryObj_ph}{'rba_EcuSecu_PubKey_PreDefObj'}{'content'};

                # Get the configuration hash name
                my $ErrCryObj_s = ${$CryObj_ph}{'rba_EcuSecu_PublicKey__KEY'}{'content'};

                # Check if the predefined is reused
                if ( exists $DupliCheck_h{$nameCryObj_s} ) {
                    conf_process::Exit(
"ERROR ($nameAction_s): $ErrCryObj_s : \"PreDefined Object for Public Key\" should be unique to a particular Public Key.
Predefined Object $nameCryObj_s already used by $DupliCheck_h{$nameCryObj_s} !"
                    );
                }

                my $nameActionWithCryObj_s = $nameAction_s . " (EcuSecu Cryptographic Object: $ErrCryObj_s)";

                # Modulus
                GetEcucValueHexString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_Modulus',
                    \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

                #Extract User Defined Name
                GetEcucValueString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_PubKey_Name',
                    \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

                $UserDefNames_s = ${$CryObj_ph}{'rba_EcuSecu_PubKey_Name'}{'content'};

                if ( exists $UserDefinedIds_h{$UserDefNames_s} ) {

                    $UserDefNamesDupl_s = $UserDefinedIds_h{$UserDefNames_s};

                    conf_process::Exit(
                        "ERROR ($nameAction_s): Same User Defined Names detected for $ErrCryObj_s and
    $UserDefNamesDupl_s.The User Defined Names should be unique"
                    );

                }
                else {
                    $UserDefinedIds_h{$UserDefNames_s} = $ErrCryObj_s;
                }

                #Extract PreDefined Object ID
                GetEcucValueEnumeration(
                    $CryObj_ph, $nameActionWithCryObj_s,
                    'rba_EcuSecu_PubKey_PreDefObj',
                    \%{ $result_h{'ByName'}{$nameCryObj_s} },
                    1, \@AllowedPreDefObj_a
                );

                #Extract Exponent
                GetEcucValueInteger( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_Exponent',
                    \%{ $result_h{'ByName'}{$nameCryObj_s} },
                    1, 0, 65535 );

                #Extract conf hash key
                GetEcucValueString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_PublicKey__KEY',
                    \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

                #Extract User Defined ID
                GetEcucValueInteger( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_PubKey_IdNum',
                    \%{ $result_h{'ByName'}{$nameCryObj_s} },
                    1, 0, 255 );

                if ( exists ${$CryObj_ph}{'rba_EcuSecu_PubKey_IdNum'}{'content'} ) {
                    if ( !exists $UserDefinedIds_h{ ${$CryObj_ph}{'rba_EcuSecu_PubKey_IdNum'}{'content'} } ) {
                        $UserDefinedIds_h{ ${$CryObj_ph}{'rba_EcuSecu_PubKey_IdNum'}{'content'} } = $ErrCryObj_s;
                    }
                    else {
                        conf_process::Exit(
"ERROR ($nameAction_s): $ErrCryObj_s : The \"User Defined Number for the Public Key\" should be unique
                        to a Public Key. It cannot be reused !"
                        );
                    }
                }    #if(${$CryObj_ph}{'rba_EcuSecu_AES_IdNum'}{'content'})

                #type
                PutCryObjType(
                    \%{ $result_h{'ByName'}{$nameCryObj_s} },
                    $CryObjTypes_ph->{'M17PUB'}{ObjectType},
                    $CryObjTypes_ph->{'M17PUB'}{Id}
                );

                $DupliCheck_h{$nameCryObj_s} = $ErrCryObj_s;
            }
        }    #if( $ecuc_ph->{'rba_EcuSecu_LegacyKeys'}->{'rba_EcuSecu_PublicKey'})

        if ( exists $ecuc_ph->{'rba_EcuSecu_LegacyKeys'}->{'rba_EcuSecu_SymmetricKey'} ) {
            my $CryObj_pa = $ecuc_ph->{'rba_EcuSecu_LegacyKeys'}->{'rba_EcuSecu_SymmetricKey'};

            #Alowed PreDefined Objects
            my @AllowedPreDefObj_a = (
                'rba_CryObj_MEDC17_SymmKey_1_e', 'rba_CryObj_MEDC17_SymmKey_2_e',
                'rba_CryObj_MEDC17_SymmKey_3_e', 'rba_CryObj_MEDC17_SymmKey_4_e'
            );

            my %DupliCheck_h;
            my %UserDefinedIds_h;

            foreach my $CryObj_ph ( @{$CryObj_pa} ) {

                # Extend the action name with block information for better error reporting
                my $nameCryObj_s = ${$CryObj_ph}{'rba_EcuSecu_SymmKey_PreDefObj'}{'content'};

                # Get the configuration hash name
                my $ErrCryObj_s = ${$CryObj_ph}{'rba_EcuSecu_SymmetricKey__KEY'}{'content'};

                # Check if the predefined is reused
                if ( exists $DupliCheck_h{$nameCryObj_s} ) {
                    conf_process::Exit(
"ERROR ($nameAction_s): $ErrCryObj_s : \"PreDefined Object for Symmetric Key\" should be unique to a particular Symmetric Key.
Predefined Object $nameCryObj_s already used by $DupliCheck_h{$nameCryObj_s} !"
                    );
                }

                my $nameActionWithCryObj_s = $nameAction_s . " (EcuSecu Cryptographic Object: $ErrCryObj_s)";

                #Extract User Defined Name
                GetEcucValueString( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_SymmKey_Name',
                    \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

                $UserDefNames_s = ${$CryObj_ph}{'rba_EcuSecu_SymmKey_Name'}{'content'};

                if ( exists $UserDefinedIds_h{$UserDefNames_s} ) {

                    $UserDefNamesDupl_s = $UserDefinedIds_h{$UserDefNames_s};

                    conf_process::Exit(
                        "ERROR ($nameAction_s): Same User Defined Names detected for $ErrCryObj_s and
    $UserDefNamesDupl_s.The User Defined Names should be unique"
                    );

                }
                else {
                    $UserDefinedIds_h{$UserDefNames_s} = $ErrCryObj_s;
                }

                # Modulus and encrypted modulus (from configuration)
                GetEcucValueHexStringMx17SymModulus( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_Modulus',
                    'rba_EcuSecu_ModulusEnc', \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1 );

                #Extract Exponent
                GetEcucValueInteger( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_Exponent',
                    \%{ $result_h{'ByName'}{$nameCryObj_s} },
                    1, 0, 65535 );

                #Extract conf hash key
                GetEcucValueString(
                    $CryObj_ph, $nameActionWithCryObj_s,
                    'rba_EcuSecu_SymmetricKey__KEY',
                    \%{ $result_h{'ByName'}{$nameCryObj_s} }, 1
                );

                #Extract PreDefined Object ID
                GetEcucValueEnumeration(
                    $CryObj_ph, $nameActionWithCryObj_s,
                    'rba_EcuSecu_SymmKey_PreDefObj',
                    \%{ $result_h{'ByName'}{$nameCryObj_s} },
                    1, \@AllowedPreDefObj_a
                );

                #Extract User Defined ID
                GetEcucValueInteger( $CryObj_ph, $nameActionWithCryObj_s, 'rba_EcuSecu_SymmKey_IdNum',
                    \%{ $result_h{'ByName'}{$nameCryObj_s} },
                    1, 0, 255 );

                if ( exists ${$CryObj_ph}{'rba_EcuSecu_SymmKey_IdNum'}{'content'} ) {
                    if ( !exists $UserDefinedIds_h{ ${$CryObj_ph}{'rba_EcuSecu_SymmKey_IdNum'}{'content'} } ) {
                        $UserDefinedIds_h{ ${$CryObj_ph}{'rba_EcuSecu_SymmKey_IdNum'}{'content'} } = $ErrCryObj_s;
                    }
                    else {
                        conf_process::Exit(
"ERROR ($nameAction_s): $ErrCryObj_s : The \"User Defined Number for the Symmetric Key\" should be unique
                        to a Symmetric Key. It cannot be reused !"
                        );
                    }
                }    #if(${$CryObj_ph}{'rba_EcuSecu_AES_IdNum'}{'content'})

                #type
                PutCryObjType(
                    \%{ $result_h{'ByName'}{$nameCryObj_s} },
                    $CryObjTypes_ph->{'M17SYM'}{ObjectType},
                    $CryObjTypes_ph->{'M17SYM'}{Id}
                );

                $DupliCheck_h{$nameCryObj_s} = $ErrCryObj_s;
            }
        }    #if( $ecuc_ph->{'rba_EcuSecu_LegacyKeys'}->{'rba_EcuSecu_PublicKey'})

    }    #if($ecuc_ph->{'rba_EcuSecu_LegacyKeys'})

    #RTTD related configurations
    if ( exists $ecuc_ph->{'rba_EcuSecu_Rttd'} ) {
        my $nameCryObj_s           = $ecuc_ph->{'rba_EcuSecu_Rttd'}->{'rba_EcuSecu_Rttd__KEY'}{'content'};
        my $nameActionWithCryObj_s = $nameAction_s . " (EcuSecu Cryptographic Object: $nameCryObj_s)";

        # RTTD On/Off
        GetEcucValueBoolean(
            $ecuc_ph->{'rba_EcuSecu_Rttd'},
            $nameActionWithCryObj_s, 'rba_EcuSecu_rttd_OnOff', \%{ $result_h{'ByName'}{$nameCryObj_s} },
            1, 0, 1
        );

        #If RTTD is On
        if ( $ecuc_ph->{'rba_EcuSecu_Rttd'}->{'rba_EcuSecu_rttd_OnOff'}{'content'} eq 'true' ) {

            #Extract Block Size
            GetEcucValueInteger(
                $ecuc_ph->{'rba_EcuSecu_Rttd'},
                $nameActionWithCryObj_s, 'rba_EcuSecu_rttd_Blocksize', \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, 16, 65520
            );

            #Extract Debounce Counter
            GetEcucValueInteger(
                $ecuc_ph->{'rba_EcuSecu_Rttd'},
                $nameActionWithCryObj_s, 'rba_EcuSecu_rttd_Debounce', \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, 0, 255
            );

            #Extract Debounce Time
            GetEcucValueInteger(
                $ecuc_ph->{'rba_EcuSecu_Rttd'},
                $nameActionWithCryObj_s, 'rba_EcuSecu_rttd_Delay', \%{ $result_h{'ByName'}{$nameCryObj_s} },
                1, 1, 255
            );

        }
        else {
            $result_h{'ByName'}{$nameCryObj_s}{'rba_EcuSecu_rttd_Blocksize'} = 0;
            $result_h{'ByName'}{$nameCryObj_s}{'rba_EcuSecu_rttd_Debounce'}  = 0;
            $result_h{'ByName'}{$nameCryObj_s}{'rba_EcuSecu_rttd_Delay'}     = 0;

        }
    }

    # General Settings
    if ( exists $ecuc_ph->{'rba_EcuSecu_General'} ) {
        my $nameCryObj_s           = $ecuc_ph->{'rba_EcuSecu_General'}->{'rba_EcuSecu_General__KEY'}{'content'};
        my $nameActionWithCryObj_s = $nameAction_s . " (EcuSecu Cryptographic Object: $nameCryObj_s)";

        # Reset On/Off
        GetEcucValueBoolean(
            $ecuc_ph->{'rba_EcuSecu_General'},
            $nameActionWithCryObj_s, 'rba_EcuSecu_Reset_OnOff', \%{ $result_h{'ByName'}{$nameCryObj_s} },
            1, 0, 1
        );

        if ( $ecuc_ph->{'rba_EcuSecu_General'}->{'rba_EcuSecu_Reset_OnOff'}{'content'} eq 'true' ) {
            conf_process::Exit(
"ERROR ($nameAction_s):Currently HSM resets are not supported. Contact EcuSecu team if you need them!!!!"
            );
        }

        # SHE supported or Not
        GetEcucValueBoolean(
            $ecuc_ph->{'rba_EcuSecu_General'},
            $nameActionWithCryObj_s, 'rba_EcuSecu_She_OnOff', \%{ $result_h{'ByName'}{$nameCryObj_s} },
            1, 0, 1
        );

        # Test serial state
        GetEcucValueBoolean(
            $ecuc_ph->{'rba_EcuSecu_General'},
            $nameActionWithCryObj_s, 'rba_EcuSecu_TestSerial', \%{ $result_h{'ByName'}{$nameCryObj_s} },
            1, 0, 1
        );

        # Switch-Over
        GetEcucValueBoolean(
            $ecuc_ph->{'rba_EcuSecu_General'},
            $nameActionWithCryObj_s, 'rba_EcuSecu_SwitchOver', \%{ $result_h{'ByName'}{$nameCryObj_s} },
            1, 0, 1
        );

        # Get HSM wait in RAM timeout value.
        GetEcucValueInteger(
            $ecuc_ph->{'rba_EcuSecu_General'},
            $nameActionWithCryObj_s, 'rba_EcuSecu_WaitTime', \%{ $result_h{'ByName'}{$nameCryObj_s} },
            1, 0, 7000
        );
    }

    if ( exists $ecuc_ph->{'rba_EcuSecu_Usage'} ) {

        # Extend the action name with block information for better error reporting
        my $nameCryObj_s = $ecuc_ph->{'rba_EcuSecu_Usage'}{'rba_EcuSecu_Usage__KEY'}{'content'};

        my $nameActionWithCryObj_s = $nameAction_s . " (EcuSecu Cryptographic Object: $nameCryObj_s)";

        # Loop through all the configurations tags
        while ( ( my $usageKeyElems_s, my $usageValueElems_s ) = each %{ $ecuc_ph->{'rba_EcuSecu_Usage'} } ) {

            #Loop through second level
            while ( ( my $usageValueKeyElems_s, my $usageValueValueElems_s ) = each %{$usageValueElems_s} ) {

                # The Hash key corresponding to '__KEY'
                if ( index( $usageValueKeyElems_s, '__KEY' ) != -1 ) {

                    GetEcucValueString( $usageValueElems_s, $nameActionWithCryObj_s,
                        $usageValueKeyElems_s, \%{ $result_h{'ByName'}{'Usage'}{$usageKeyElems_s} }, 1 );
                }
                else {
                    #Usages associated with multiple cryptographic objects
                    if ( ref($usageValueValueElems_s) eq 'ARRAY' ) {

                        my $idx_s = 0;
                        foreach my $arrayElem_s ( @{$usageValueValueElems_s} ) {

                            # Get the basename from the complete path
                            my $baseName_s = basename( $arrayElem_s->{'content'} );

                            # set the PreDefined ID and type
                            searchUserIdType( $baseName_s, \%result_h,
                                \%{ $result_h{'ByName'}{'Usage'}{$usageKeyElems_s}{'rba_EcuSecu_CryptoObj'}[$idx_s] } );

                            $idx_s++;
                        }
                    }    # Usages associated with single cryptographic object
                    elsif ( ref($usageValueValueElems_s) eq 'HASH' ) {

                        # Get the basename from the complete path
                        my $baseName_s = basename( $usageValueValueElems_s->{'content'} );

                        # set the PreDefined ID and type
                        searchUserIdType( $baseName_s, \%result_h,
                            \%{ $result_h{'ByName'}{'Usage'}{$usageKeyElems_s}{'rba_EcuSecu_CryptoObj'}[0] } );
                    }
                }
            }
        }
    }    #if($ecuc_ph->{'rba_EcuSecu_Usage'})

    return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# searchUserIdType: Do a mapping to the internal representation
#
# Parameters:
# $_[0]: Short Name of the cryptographic object to search [IN]
# $_[1]: Reference to the ECUC hash containing the "usages" value to be extracted [IN]
# $_[2]: Reference to a hash where the result is stored [IN]

#----------------------------------------------------------------------------------------------------------------------
sub searchUserIdType {

    # Store supplied information
    my $shortName_s = $_[0];
    my $ecuc_ph     = $_[1];
    my $result_ph   = $_[2];

    # Loop through all the configured cryptographic objects
    foreach my $keyLev1 ( keys %{ $ecuc_ph->{'ByName'} } ) {

        # Loop through the configuration items for each cryptographic objects
        while ( ( my $keyLev2, my $valueLev2 ) = each $ecuc_ph->{'ByName'}{$keyLev1} ) {

            # Check if it's a short name
            if ( index( $keyLev2, '__KEY' ) != -1 ) {

                # Check if it's the requested short name
                if ( $shortName_s eq $valueLev2 ) {

                    # extract the predefined Id and Crypto Obj Type
                    $result_ph->{'type'}     = $ecuc_ph->{'ByName'}{$keyLev1}{'rba_EcuSecu_ObjectType'};
                    $result_ph->{'preDefID'} = $keyLev1;
                }
            }
        }
    }
}

#**********************************************************************************************************************
# Getters extracting configuration information into a normalized from, including validation where appropriate
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueAddress: Check if configured value is either a valid linker symbol or hex value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueAddress {

    # Store supplied information
    my $ecuc_ph         = $_[0];
    my $nameAction_s    = $_[1];
    my $nameEcucParam_s = $_[2];
    my $ecucResult_ph   = $_[3];
    my $lowerMult_s     = $_[4];

    # Default value handling
    my $ecucValue_s = 'NULL_PTR';    # Default value taken if no explicit value given
    if ( !defined( $ecuc_ph->{$nameEcucParam_s}->{'content'} ) ) {
        if ( $lowerMult_s > 0 ) {
            conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
        }
    }
    else {
        $ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};
    }

    # Validate the parameter value
    if ( length($ecucValue_s) == 0 ) {
        conf_process::Exit("ERROR ($nameAction_s): Empty $nameEcucParam_s configuration value found!");
    }
    if ( ( $ecucValue_s !~ /([a-zA-Z_])([a-zA-Z0-9_])*/ ) && ( $ecucValue_s !~ /0x[0-9a-fA-F]+/ ) ) {
        conf_process::Exit(
            "ERROR ($nameAction_s): $ecucValue_s is not a valid linker symbol or hex value (found in $nameEcucParam_s)!"
        );
    }

    # Store value in the result hash
    $ecucResult_ph->{$nameEcucParam_s} = $ecucValue_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueBoolean: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
# $_[5]: Minimum value [IN]
# $_[6]: Maximum value [IN]
# $_[7]: Default value [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueBoolean {

    # Store supplied information
    my $ecuc_ph         = $_[0];
    my $nameAction_s    = $_[1];
    my $nameEcucParam_s = $_[2];
    my $ecucResult_ph   = $_[3];
    my $lowerMult_s     = $_[4];
    my $minValue_s      = $_[5];
    my $maxValue_s      = $_[6];
    my $ecucDefault_s   = $_[7];

    # Default value handling
    my $ecucValue_s = 'false';    # Default value taken if no explicit default value is given
    if ( !defined( $ecuc_ph->{$nameEcucParam_s}->{'content'} ) ) {
        if ( $lowerMult_s > 0 ) {
            conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
        }
        elsif ( defined($ecucDefault_s) ) {
            $ecucValue_s = $ecucDefault_s;
        }
    }
    else {
        $ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};
    }

    # Validate supplied parameter value and store it in the result hash
    $ecucValue_s = conf_process::GetBoolean( $ecucValue_s, $nameEcucParam_s );
    if ( ( $ecucValue_s < $minValue_s ) || ( $ecucValue_s > $maxValue_s ) ) {

        # Value is beyond the minimum and maximum limits
        conf_process::Exit(
"ERROR ($nameAction_s): $ecucValue_s is not in allowed range $nameEcucParam_s\[$minValue_s .. $maxValue_s\]!"
        );
    }
    $ecucResult_ph->{$nameEcucParam_s} = $ecucValue_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueEnumeration: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
# $_[5]: Reference to a list of allowed values [IN]
# $_[6]: Default value [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueEnumeration {

    # Store supplied information
    my $ecuc_ph           = $_[0];
    my $nameAction_s      = $_[1];
    my $nameEcucParam_s   = $_[2];
    my $ecucResult_ph     = $_[3];
    my $lowerMult_s       = $_[4];
    my $allowedContent_pa = $_[5];
    my $ecucDefault_s     = $_[6];
    my $nameEcucParamId_s = $_[7];

    my $i;
    my @Arrax = @$allowedContent_pa;

    # Default value handling
    my $ecucValue_s = ( @{$allowedContent_pa} )[0];    # Default value taken if no explicit default value is given
    if ( !defined( $ecuc_ph->{$nameEcucParam_s}->{'content'} ) ) {
        if ( $lowerMult_s > 0 ) {
            conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
        }
        elsif ( defined($ecucDefault_s) ) {
            $ecucValue_s = $ecucDefault_s;
        }
    }
    else {
        $ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};
    }

    # Validate supplied parameter value
    my $ecucValueValidated_s = undef;
    for ( $i = 0 ; $i <= $#{$allowedContent_pa} ; $i++ ) {
        if ( $ecucValue_s eq $$allowedContent_pa[$i] ) {
            $ecucValueValidated_s = $$allowedContent_pa[$i];
            last;
        }
    }
    if ( not defined($ecucValueValidated_s) ) {
        conf_process::Exit("ERROR ($nameAction_s): $ecucValue_s is not a valid value for $nameEcucParam_s!");
    }

    # Store validated value in the result hash
    $ecucResult_ph->{$nameEcucParam_s} = $ecucValueValidated_s;

    if ( ( defined $nameEcucParamId_s ) && ( $nameEcucParamId_s ne "" ) ) {
        $ecucResult_ph->{$nameEcucParamId_s} = $i;
    }
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueFloat: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
# $_[5]: Minimum value [IN]
# $_[6]: Maximum value [IN]
# $_[7]: Default value [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueFloat {

    # Store supplied information
    my $ecuc_ph         = $_[0];
    my $nameAction_s    = $_[1];
    my $nameEcucParam_s = $_[2];
    my $ecucResult_ph   = $_[3];
    my $lowerMult_s     = $_[4];
    my $minValue_s      = $_[5];
    my $maxValue_s      = $_[6];
    my $ecucDefault_s   = $_[7];

    # Default value handling
    my $ecucValue_s = $minValue_s;    # Default value taken if no explicit default value is given
    if ( !defined( $ecuc_ph->{$nameEcucParam_s}->{'content'} ) ) {
        if ( $lowerMult_s > 0 ) {
            conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
        }
        elsif ( defined($ecucDefault_s) ) {
            $ecucValue_s = $ecucDefault_s;
        }
    }
    else {
        $ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};
    }

    # Validate the parameter value
    if ( $ecucValue_s !~ /[+\-]?[0-9]+(\.[0-9]*)?([eE]([+\-]?)[0-9]+)?/ ) {

# Value is not a valid float number (pattern derived from AUTOSAR_TPS_GenericStructureTemplate, primitive type "Numerical")
        conf_process::Exit(
            "ERROR ($nameAction_s): $ecucValue_s is not a valid float value (found in $nameEcucParam_s)!");
    }
    if ( ( $ecucValue_s < $minValue_s ) || ( $ecucValue_s > $maxValue_s ) ) {

        # Value is beyond the minimum and maximum limits
        conf_process::Exit(
"ERROR ($nameAction_s): $ecucValue_s is not in allowed range $nameEcucParam_s\[$minValue_s .. $maxValue_s\]!"
        );
    }

    # Store value in the result hash
    $ecucResult_ph->{$nameEcucParam_s} = $ecucValue_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueFunctionName: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueFunctionName {

    # Store supplied information
    my $ecuc_ph         = $_[0];
    my $nameAction_s    = $_[1];
    my $nameEcucParam_s = $_[2];
    my $ecucResult_ph   = $_[3];
    my $lowerMult_s     = $_[4];

    # Default value handling
    my $ecucValue_s = 'NULL_PTR';    # Default value taken if no explicit value given
    if ( !defined( $ecuc_ph->{$nameEcucParam_s}->{'content'} ) ) {
        if ( $lowerMult_s > 0 ) {
            conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
        }
    }
    else {
        $ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};
    }

    # Validate the parameter value
    if ( length($ecucValue_s) == 0 ) {
        conf_process::Exit("ERROR ($nameAction_s): Empty $nameEcucParam_s configuration value found!");
    }
    if ( $ecucValue_s !~ /([a-zA-Z_])([a-zA-Z0-9_])*/ ) {
        conf_process::Exit(
            "ERROR ($nameAction_s): $ecucValue_s is not a valid C function name (found in $nameEcucParam_s)!");
    }

    # Store value in the result hash
    $ecucResult_ph->{$nameEcucParam_s} = $ecucValue_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueInteger: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
# $_[5]: Minimum allowed value [IN]
# $_[6]: Maximum allowed value [IN]
# $_[7]: Default value [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueInteger {

    # Store supplied information
    my $ecuc_ph         = $_[0];
    my $nameAction_s    = $_[1];
    my $nameEcucParam_s = $_[2];
    my $ecucResult_ph   = $_[3];
    my $lowerMult_s     = $_[4];
    my $minValue_s      = $_[5];
    my $maxValue_s      = $_[6];
    my $ecucDefault_s   = $_[7];

    # Default value handling
    my $ecucValue_s = $minValue_s;    # Minimum value taken if no explicit default value is given
    if ( !defined( $ecuc_ph->{$nameEcucParam_s}->{'content'} ) ) {
        if ( $lowerMult_s > 0 ) {
            conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
        }
        elsif ( defined($ecucDefault_s) ) {
            $ecucValue_s = $ecucDefault_s;
        }
    }
    else {
        $ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};
    }

    # Validate the parameter value
    if ( $ecucValue_s !~ /(0x[0-9a-fA-F]+)|(0[1-7][0-7]*)|(0b[0-1]+)|([+\-]?[0-9]+)/ ) {

# Value is not a valid integer number (pattern derived from AUTOSAR_TPS_GenericStructureTemplate, primitive type "Numerical")
        conf_process::Exit(
            "ERROR ($nameAction_s): $ecucValue_s is not a valid integer value (found in $nameEcucParam_s)!");
    }
    elsif ( $ecucValue_s =~ /^0/ ) {

        # Value is given in hexadecimal, octal, or binary notation -> convert it to decimal
        $ecucValue_s = oct($ecucValue_s);
    }
    if ( ( $ecucValue_s < $minValue_s ) || ( $ecucValue_s > $maxValue_s ) ) {

        # Value is beyond the minimum and maximum limits
        conf_process::Exit(
"ERROR ($nameAction_s): $ecucValue_s is not in allowed range $nameEcucParam_s\[$minValue_s .. $maxValue_s\]!"
        );
    }

    # Store value in the result hash
    $ecucResult_ph->{$nameEcucParam_s} = $ecucValue_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueString: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueString {

    # Store supplied information
    my $ecuc_ph         = $_[0];
    my $nameAction_s    = $_[1];
    my $nameEcucParam_s = $_[2];
    my $ecucResult_ph   = $_[3];
    my $lowerMult_s     = $_[4];

    # Default value handling
    my $ecucValue_s = undef;

    if ( !defined( $ecuc_ph->{$nameEcucParam_s}->{'content'} ) ) {
        if ( $lowerMult_s > 0 ) {
            conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
        }
    }
    else {
        $ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};

        # Check if the configuration is empty or has only spaces.
        if ( ( not defined $ecucValue_s ) || ( $ecucValue_s =~ /^[ ]*$/ ) ) {
            if ( $lowerMult_s > 0 ) {
                conf_process::Exit(
"ERROR ($nameAction_s): $nameEcucParam_s is either empty or has only spaces. This is not allowed. Fill the expected data"
                );
            }
            else {
                conf_process::Exit(
"ERROR ($nameAction_s): $nameEcucParam_s is either empty or has only spaces. This is not allowed. Fill the expected data or remove the tag!"
                );
            }
        }
    }

    # Store value in the result hash
    $ecucResult_ph->{$nameEcucParam_s} = $ecucValue_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueHexString: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueHexString {

    # Store supplied information
    my $ecuc_ph         = $_[0];
    my $nameAction_s    = $_[1];
    my $nameEcucParam_s = $_[2];
    my $ecucResult_ph   = $_[3];
    my $lowerMult_s     = $_[4];

    # Default value handling
    my $ecucValue_s = undef;

    if ( !defined( $ecuc_ph->{$nameEcucParam_s}->{'content'} ) ) {
        if ( $lowerMult_s > 0 ) {
            conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
        }
    }
    else {
        $ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};

        # Check if the configuration is empty or has only spaces.
        if ( ( not defined $ecucValue_s ) || ( $ecucValue_s =~ /^ *$/ ) ) {
            if ( $lowerMult_s > 0 ) {
                conf_process::Exit(
"ERROR ($nameAction_s): $nameEcucParam_s is either empty or has only spaces. This is not allowed. Fill the expected data"
                );
            }
            else {
                conf_process::Exit(
"ERROR ($nameAction_s): $nameEcucParam_s is either empty or has only spaces. This is not allowed. Fill the expected data or remove the tag!"
                );
            }
        }

        if ( $ecucValue_s =~ /[^0-9a-fA-F+ ]+/ ) {
            conf_process::Exit(
                "ERROR ($nameAction_s): $ecucValue_s is not a valid hex string (found in $nameEcucParam_s)!");
        }

        CheckValidHexStr( $ecucValue_s, $nameAction_s, $nameEcucParam_s );

        # Store value in the result hash
        $ecucResult_ph->{$nameEcucParam_s} = $ecucValue_s;
    }
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueHexStringMx17Modulus: Check if configured value is allowed and return correct configuration value of
# MEDC17 modulus of symmetric key.
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked and stored in the result hash as "encrypted modulus" [IN]
# $_[3]: Name of the tag to be stored in the result hash as "decrypted modulus" [IN]
# $_[4]: Reference to the result hash [OUT]
# $_[5]: Lower multiplicity of this parameter [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueHexStringMx17SymModulus {

    # Store supplied information
    my $ecuc_ph            = $_[0];
    my $nameAction_s       = $_[1];
    my $nameEcucParam_s    = $_[2];
    my $nameEcucParamEnc_s = $_[3];
    my $ecucResult_ph      = $_[4];
    my $lowerMult_s        = $_[5];

    # Default value handling
    my $ecucValue_s    = undef;
    my $ecucValueDec_s = undef;

    if ( !defined( $ecuc_ph->{$nameEcucParam_s}->{'content'} ) ) {
        if ( $lowerMult_s > 0 ) {
            conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
        }
    }
    else {
        $ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};

        # Check if the configuration is empty or has only spaces.
        if ( ( not defined $ecucValue_s ) || ( $ecucValue_s =~ /^ *$/ ) ) {
            if ( $lowerMult_s > 0 ) {
                conf_process::Exit(
"ERROR ($nameAction_s): $nameEcucParam_s is either empty or has only spaces. This is not allowed. Fill the expected data"
                );
            }
            else {
                conf_process::Exit(
"ERROR ($nameAction_s): $nameEcucParam_s is either empty or has only spaces. This is not allowed. Fill the expected data or remove the tag!"
                );
            }
        }

        if ( $ecucValue_s =~ /[^0-9a-fA-F+ ]+/ ) {
            conf_process::Exit(
                "ERROR ($nameAction_s): $ecucValue_s is not a valid hex string (found in $nameEcucParam_s)!");
        }

        CheckValidHexStr( $ecucValue_s, $nameAction_s, $nameEcucParam_s );

        # Store value in the result hash (encrypted modulus)
        $ecucResult_ph->{$nameEcucParamEnc_s} = $ecucValue_s;

        # Store value in the result hash (decrypted modulus i.e. the real modulus)
        $ecucValueDec_s = DecryptSymKey($ecucValue_s);

        # Store value in the result hash
        $ecucResult_ph->{$nameEcucParam_s} = $ecucValueDec_s;
    }
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueDotted: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
# $_[4]: Lower multiplicity of this parameter [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetEcucValueDotted {

    # Store supplied information
    my $ecuc_ph         = $_[0];
    my $nameAction_s    = $_[1];
    my $nameEcucParam_s = $_[2];
    my $ecucResult_ph   = $_[3];
    my $lowerMult_s     = $_[4];

    # Default value handling
    my $ecucValue_s;
    if ( !defined( $ecuc_ph->{$nameEcucParam_s}->{'content'} ) ) {
        if ( $lowerMult_s > 0 ) {
            conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
        }
    }
    else {
        $ecucValue_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};
    }

    if ( $ecucValue_s !~ /(([0-9])+\.)*/ ) {
        conf_process::Exit(
            "ERROR ($nameAction_s): $ecucValue_s is not a valid dotted string (found in $nameEcucParam_s)!");
    }

    # Store value in the result hash
    $ecucResult_ph->{$nameEcucParam_s} = $ecucValue_s;
}

#----------------------------------------------------------------------------------------------------------------------
# AddEcucValueDotted2Packed: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag with input data [IN]
# $_[3]: Name of configuration tag with result data [OUT]
# $_[4]: Reference to the result hash [OUT]
# $_[5]: Lower multiplicity of this parameter [IN]
#----------------------------------------------------------------------------------------------------------------------

sub AddEcucValueDotted2Packed {

    # Store supplied information
    my $ecuc_ph          = $_[0];
    my $nameAction_s     = $_[1];
    my $nameEcucParam_s  = $_[2];
    my $ecucResultName_s = $_[3];
    my $ecucResult_ph    = $_[4];
    my $lowerMult_s      = $_[5];

    # Default value handling
    my $ecucValueDotted_s;
    my $ecucValuePacked_s;
    if ( !defined( $ecuc_ph->{$nameEcucParam_s}->{'content'} ) ) {
        if ( $lowerMult_s > 0 ) {
            conf_process::Exit("ERROR ($nameAction_s): No $nameEcucParam_s configuration value found!");
        }
    }
    else {
        $ecucValueDotted_s = $ecuc_ph->{$nameEcucParam_s}->{'content'};

        $ecucValuePacked_s = uc( unpack( "H*", Oidpack($ecucValueDotted_s) ) );
    }

    if ( $ecucValuePacked_s !~ /(([A-F0-9])+)*/ ) {
        conf_process::Exit(
            "ERROR ($nameAction_s): $ecucValuePacked_s is not a valid dotted string (found in $nameEcucParam_s)!");
    }

    # Store value in the result hash
    $ecucResult_ph->{$ecucResultName_s} = $ecucValuePacked_s;
}


#----------------------------------------------------------------------------------------------------------------------
# PutCryObjType: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[1]: Value to be set as type [OUT]
#----------------------------------------------------------------------------------------------------------------------

sub PutCryObjType {

    # Store supplied information
    my $ecucResult_ph = $_[0];
    my $objType_s     = $_[1];
    my $objTypeId_s   = $_[2];

    # Store value in the result hash
    $ecucResult_ph->{'rba_EcuSecu_ObjectType'}   = $objType_s;
    $ecucResult_ph->{'rba_EcuSecu_ObjectTypeId'} = $objTypeId_s;
}

#----------------------------------------------------------------------------------------------------------------------
# Oidpack: Pack OID from Dotted Sequence
#
# Parameters:
# $_[0]: OID Dotted Sequence[IN]
# return : return the packed OID
#----------------------------------------------------------------------------------------------------------------------

sub Oidpack {
    my @nums = split /\./, $_[0];
    my $n = shift @nums;

    my $bin = pack "C", $n * 40 + ( shift @nums );

    while (@nums) {
        $n = shift @nums;

        my $x = "";
        while ($n) {
            $x = pack( "C", $n & 127 ) . $x;
            $n >>= 7;
        }
        $x |= "\x80" x ( length($x) - 1 );
        $x = "\x00" if length($x) == 0;
        $bin .= $x;
    }
    return $bin;
}

#----------------------------------------------------------------------------------------------------------------------
# Oidpack: UnPack OID
#
# Parameters:
# $_[0]: OID packed Sequence[IN]
# return : return the unpacked OID
#----------------------------------------------------------------------------------------------------------------------
sub Oidunpack {
    my $ofs = 0;
    my $c   = unpack( "C", substr( $_[0], $ofs++, 1 ) );
    my $top = ( $c < 40 ) ? 0 : ( $c < 80 ) ? 1 : 2;
    my $oid = sprintf( "%d.%d", $top, $c - $top * 40 );
    my $x   = 0;
    while ( $ofs < length( $_[0] ) ) {
        my $c = unpack( "C", substr( $_[0], $ofs++, 1 ) );
        $x = ( $x << 7 ) | ( $c & 0x7f );
        if ( !( $c & 0x80 ) ) {
            $oid .= ".$x";
            $x = 0;
        }
    }
    return $oid;
}

#---------------------------------------------------------------------------------------------------
# EncryptSymKey
#
# Converts the symmetric key:   plain text --> encryted text.
# (For more infomration to this algorithm, please look in document:
#  Core_tprot_ADD_Keys_edc17_v04.doc)
#---------------------------------------------------------------------------------------------------
sub EncryptSymKey {

    # formal parameters
    my $plainText_s = $_[0];    # input string to encrypt

    # local parameters
    my $byteOffset_s = 0x8A;          # byte offset of the encryption
    my $wordOffset_s = 0xF1569C21;    # word offset of the encryption
    my $encHexString_s;               # encrypted string to generate
    my $encHexStringTmp_s;            # encrypted modulus converted to a string
    my $byteStr_s;                    # byte in string format
    my $byte_s;                       # byte in number format
    my $wordStr_s;                    # word in string format
    my $word_s;                       # word in number format
    my $max_s;                        # maximum possible value of actual number
                                      # (e.g. actual number: 0xAB --> $max_s: 0xFF)
    my $mask_s;                       # bit mask to get only the significant part of a byte
                                      # sequence which has shorter length than a word
    my $numBytes_s;                   # length of substring to encrypt
    my $shiftValue_s;                 # number of digits to shift
    my $formatValue_s;                # length number for generation a hex string with sprintf()
    my $hexTempl_s;                   #generate  sprintf() template to generate a hex String

    while ( $plainText_s =~ /([\w]{1,2})/gs ) {
        $byteStr_s = $1;
        $byte_s    = hex($byteStr_s);
        $byte_s += $byteOffset_s;
        if ( $byte_s > 0xFF ) {
            $byte_s -= 0xFF;
        }
        $encHexStringTmp_s .= sprintf( "%02X", $byte_s );
    }
    while ( $encHexStringTmp_s =~ /([\w]{1,8})/gs ) {
        $wordStr_s    = $1;
        $word_s       = hex($wordStr_s);
        $numBytes_s   = length($wordStr_s) / 2;
        $shiftValue_s = ( 8 * ( 4 - $numBytes_s ) );
        $max_s        = 0xFFFFFFFF >> $shiftValue_s;
        $mask_s       = $max_s << $shiftValue_s;
        $wordOffset_s = ( ( $wordOffset_s & $mask_s ) >> $shiftValue_s );
        $word_s += $wordOffset_s;

        if ( $word_s > $max_s ) {
            $word_s -= $max_s;
        }
        $formatValue_s = $numBytes_s * 2;
        $hexTempl_s    = "%0" . $formatValue_s . "X";
        $encHexString_s .= sprintf( $hexTempl_s, $word_s );
    }
    return ($encHexString_s);
}

#---------------------------------------------------------------------------------------------------
# DecryptSymKey
#
# Converts the symmetric key:   encryted text --> plain text.
# (inverted functionlaity to EncryptSymKey())
#---------------------------------------------------------------------------------------------------

sub DecryptSymKey {

    # formal parameters
    my $decHexString_s = $_[0];    # input string to encrypt

    # local parameters
    my $byteOffset_s = 0x8A;          # byte offset of the decryption
    my $wordOffset_s = 0xF1569C21;    # byte offset of the decryption
    my $plainTextString_s;            # decrypted modulus (e.g plain text) string to generate
    my $plainTextStringTmp_s;         # decrypted modulus (e.g plain text) converted to a string
    my $byteStr_s;                    # byte in string format
    my $byte_s;                       # byte in number format
    my $wordStr_s;                    # word in string format
    my $word_s;                       # word in number format
    my $max_s;                        # maximum possible value of actual number
                                      # (e.g. actual number: 0xAB --> $max_s: 0xFF)
    my $mask_s;                       # bit mask to get only the significant part of a byte
                                      # sequence which has shorter length than a word
    my $numBytes_s;                   # length of substring to decrypt
    my $shiftValue_s;                 # number of digits to shift
    my $formatValue_s;                # length number for generation a hex string with sprintf()
    my $hexTempl_s;                   # generate sprintf() template to generate a hex String

    while ( $decHexString_s =~ /([\w]{1,8})/gs ) {
        $wordStr_s    = $1;
        $word_s       = hex($wordStr_s);
        $numBytes_s   = length($wordStr_s) / 2;
        $shiftValue_s = ( 8 * ( 4 - $numBytes_s ) );
        $max_s        = 0xFFFFFFFF >> $shiftValue_s;
        $mask_s       = $max_s << $shiftValue_s;
        $wordOffset_s = ( ( $wordOffset_s & $mask_s ) >> $shiftValue_s );
        if ( $word_s <= $wordOffset_s ) {
            $word_s += $max_s;
        }
        $word_s -= $wordOffset_s;

        $formatValue_s = $numBytes_s * 2;
        $hexTempl_s    = "%0" . $formatValue_s . "X";
        $plainTextStringTmp_s .= sprintf( $hexTempl_s, $word_s );
    }
    while ( $plainTextStringTmp_s =~ /([\w]{1,2})/gs ) {
        $byteStr_s = $1;
        $byte_s    = hex($byteStr_s);
        if ( $byte_s <= $byteOffset_s ) {
            $byte_s += 0xFF;
        }
        $byte_s -= $byteOffset_s;
        $plainTextString_s .= sprintf( "%02X", $byte_s );
    }
    return ($plainTextString_s);
}

#----------------------------------------------------------------------------------------------------------------------
# CheckValidHexStr: Check if the Hex String is valid
#
# Parameters:
# $_[0]: Input Hex String[IN]
# return : return the unpacked OID
#----------------------------------------------------------------------------------------------------------------------
sub CheckValidHexStr {

    #Input string without Spaces
    my $IpString_s   = $_[0];
    my $NameAction_s = $_[1];
    my $ConfigTag_s  = $_[2];

    #Input string without Spaces
    $IpString_s =~ s/\s+//g;

    # Check if short form with repeat pattern is used. The repeat pattern has '+' after the repeat string
    my $numberofPlus_s = () = $IpString_s =~ /\+/gi;

    # Short form used
    if ( $numberofPlus_s == 1 ) {

        # get the pattern to be repeated
        my $RepPattern_s = substr( $IpString_s, 0, index( $IpString_s, '+' ) );

        # Length of the repeat pattern
        my $lenPattern_s = length($RepPattern_s);

        # Check if the repeat pattern has even number of length
        if ( $lenPattern_s % 2 ) {
            conf_process::Exit("ERROR ($NameAction_s): $ConfigTag_s has odd number of hex data characters!");
        }
    }
    elsif ( $numberofPlus_s == 0 ) {

        # Check if the repeat pattern has even number of length
        if ( length($IpString_s) % 2 ) {
            conf_process::Exit("ERROR ($NameAction_s): $ConfigTag_s has odd number of hex data characters!");
        }
    }
    else {
        conf_process::Exit(
            "ERROR ($NameAction_s): $ConfigTag_s has invalid pattern. i.e. multiple \"+\" characters detected. !");
    }

    return;
}

# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
    1;
}
