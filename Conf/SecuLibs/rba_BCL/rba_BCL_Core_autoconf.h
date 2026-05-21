/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_BCL$
 * $Class_____:H$
 * $Name______:rba_BCL_Core_autoconf$
 * $Variant___:AR40_IFX.6.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

/*
 * Automatically generated C config: don't edit
 * Bosch Cryptography Library version: 2.7.0-rc.1
 * Mon Nov 03 14:04:05 2014
 */
#ifndef CORE_AUTOCONF_H
#define CORE_AUTOCONF_H

/* CONFIG_ARCH_ENDIAN
 **********************************************************************************************************************
 *
 * The user of rba_BCL has to SELECT the BYTE ENDIANES correspondent to the controller (-seetings)
 * The user has to activate either the variant LITTLE BYTE ENDIANESS or BIG BYTE ENDIANESS
 * If no variant is activate or both variants are activated, the compilation will break
 * 
 * LITTLE BYTE ENDIANESS  => Ifx (Like in this file)
 * -----------------------------
 * #define rba_BCL_CONFIG_ARCH_ENDIAN_LITTLE 1
 * #define rba_BCL_CONFIG_ARCH_ENDIAN_BIG    0
 *
 * BIG BYTE ENDIANESS => Jdp
 * -----------------------------
 * #define rba_BCL_CONFIG_ARCH_ENDIAN_LITTLE 0
 * #define rba_BCL_CONFIG_ARCH_ENDIAN_BIG    1
 *
 * This file is a configuration example for IFX.
 *********************************************************************************************************
 */

#define rba_BCL_CONFIG_ARCH_ENDIAN_LITTLE 1
#define rba_BCL_CONFIG_ARCH_ENDIAN_BIG 0

#if (rba_BCL_CONFIG_ARCH_ENDIAN_LITTLE != 1)
    #error "rba_BCL_CONFIG_ARCH_ENDIAN is not properly defined for Ifx, file rba_BCL_autoconf.h";
#endif
#if (rba_BCL_CONFIG_ARCH_ENDIAN_LITTLE == rba_BCL_CONFIG_ARCH_ENDIAN_BIG)
    #error "rba_BCL_CONFIG_ARCH_ENDIAN is not properly defined for rbaBCL, file rba_BCL_autoconf.h";
#endif

#define rba_BCL_CONFIG_Blkc_WITH_Aes128v00 0
#define rba_BCL_CONFIG_Kem_OaepShaOne160_WITH_katEncCustom_m1024e17 0
#define rba_BCL_CONFIG_Blkc_WITH_Aes128v10 0
#define rba_BCL_CONFIG_Blkc_WITH_Aes128v01 0
#define rba_BCL_CONFIG_Blkc_WITH_Aes128v20 0
#define rba_BCL_CONFIG_Blkc_WITH_Aes128v11 0
#define rba_BCL_CONFIG_FRAME_WARN 0
#define rba_BCL_CONFIG_Blkc_WITH_Aes128v21 1
#define rba_BCL_CONFIG_MISC_WITH_LEDS_TRIBOARD 0
#define rba_BCL_CONFIG_ARCH_TRICORE_HAVE_TC17X6 1
#define rba_BCL_CONFIG_Sig_WITH_ANY 1
#define rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00 1
#define rba_BCL_CONFIG_Misc_WITH_Drbg 0
#define rba_BCL_CONFIG_ARCH_TRICORE_HAVE_LEDALIGHT 0
#define rba_BCL_CONFIG_Kem_OaepShaOne160_WITH_katEncCustom_m3072e17 0
#define rba_BCL_CONFIG_Kem_OaepShaOne160_WITH_katEncCustom_m2048e17 0
#define rba_BCL_CONFIG_PkC_WITH_CvcProfile1_TESTS 0
#define rba_BCL_CONFIG_MISC_WITH_LOG 0
#define rba_BCL_CONFIG_Kem_OaepShaOne160_WITH_katEncCustom_m1536e17 0
#define rba_BCL_CONFIG_Blkc_WITH_TESTS 0
#define rba_BCL_CONFIG_CC_ADD_LDFLAGS ""
#define rba_BCL_CONFIG_PkC_WITH_DerDec_TESTS_TR03110 0
#define rba_BCL_CONFIG_Drbg_WITH_Sp800d90HashCalv00 0
#define rba_BCL_CONFIG_Drbg_WITH_TESTS 0
/* #define rba_BCL_CONFIG_ARCH_X86_64 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Mac_HmacShaTwo224_WITH_katgenCavs5 0
#define rba_BCL_CONFIG_Hash_Ripemd160_WITH_katPaper 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCavs11m3072e24s0 0
#define rba_BCL_CONFIG_PkC_GigaCrtEXP_PRIVUSE_v1000 0
#define rba_BCL_CONFIG_PkC_WITH_MPI0 1
#define rba_BCL_CONFIG_MISC_WITH_PLL 0
#define rba_BCL_CONFIG_Nae_WITH_DECRYPTION 1
#define rba_BCL_CONFIG_PkC_GigaCrtEXP_PRIVUSE_v1100 0
#define rba_BCL_CONFIG_PkC_GigaCrtEXP_PRIVUSE_v1001 0
#define rba_BCL_CONFIG_PkC_WITH_MPI1 0
#define rba_BCL_CONFIG_Misc_Benm_RANDRAM_LEN 0
#define rba_BCL_CONFIG_Kem_OaepShaTwo224_WITH_katDecCustom_m1024e17 0
#define rba_BCL_CONFIG_Dem_EtmCtr32Aes128HmacShaOne160_WITH_katCustom0 0
#define rba_BCL_CONFIG_PkC_GigaCrtEXP_PRIVUSE_v1101 0
#define rba_BCL_CONFIG_PkC_WITH_MPI2 1
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1020e17s160 0
#define rba_BCL_CONFIG_Dem_WITH_DECRYPTION 0
#define rba_BCL_CONFIG_PkC_WITH_MPI3 0
#define rba_BCL_CONFIG_Hash_Ripemd128_WITH_katPaper 0
#define rba_BCL_CONFIG_Hash_WITH_TESTS 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1021e17s160 0
#define rba_BCL_CONFIG_Dem_WITH_NaeCbcCalv00 0
#define rba_BCL_CONFIG_Mac_HmacShaTwo256_WITH_katgenCavs5 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCavs11m3072e24s0 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1022e17s160 0
#define rba_BCL_CONFIG_Drbg_Ais20Lfsr64_WITH_katCustom 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1023e17s160 0
#define rba_BCL_CONFIG_Dem_EtmCbcIsoRandAes128CmacAes128_WITH_katCustom0 0
#define rba_BCL_CONFIG_Dem_WITH_NaeEcbCalv00 0
#define rba_BCL_CONFIG_Kem_OaepShaTwo256_WITH_katDecCustom_m1024e17 0
#define rba_BCL_CONFIG_Kem_OaepShaTwo224_WITH_katDecCustom_m3072e17 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m2041e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1024e17s160 0
#define rba_BCL_CONFIG_ARCH_UC "tc1796b"
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m2042e17s160 0
#define rba_BCL_CONFIG_Nae_WITH_Cbc 1
#define rba_BCL_CONFIG_PkC_WITH_CvcProfile1 0
#define rba_BCL_CONFIG_PkC_WITH_Spi_TESTS 0
#define rba_BCL_CONFIG_Kem_OaepShaTwo224_WITH_katDecCustom_m2048e17 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m2043e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1530e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1017e17s160 0
#define rba_BCL_CONFIG_Kem_OaepShaTwo224_WITH_katDecCustom_m1536e17 0
#define rba_BCL_CONFIG_Kem_WITH_DECRYPTION 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m3070e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m2044e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1531e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1018e17s160 0
#define rba_BCL_CONFIG_Nae_WITH_Ecb 1
#define rba_BCL_CONFIG_Blkc_SUPPORT 1
/* #define rba_BCL_CONFIG_MODULES 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m3071e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m2045e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1532e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1019e17s160 0
#define rba_BCL_CONFIG_PkC_WITH_DerDec_TR03110 0
#define rba_BCL_CONFIG_Kem_OaepShaTwo224_WITH_katEncCustom_m1024e17 0
#define rba_BCL_CONFIG_Kem_OaepShaTwo256_WITH_katDecCustom_m3072e17 0
#define rba_BCL_CONFIG_Kem_OaepRipemd160_WITH_katDecCustom_m1024e17 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m3072e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m2046e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1533e17s160 0
#define rba_BCL_CONFIG_CHECK_MIN_TAG_LEN 1
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m2047e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1534e17s160 0
#define rba_BCL_CONFIG_Drbg_SUPPORT 1
#define rba_BCL_CONFIG_Kem_OaepShaTwo256_WITH_katDecCustom_m2048e17 0
#define rba_BCL_CONFIG_Kem_WITH_OaepMgf1ShaOne160_DECRYPTION 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m3065e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m2048e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1535e17s160 0
#define rba_BCL_CONFIG_Dem_WITH_EtmCalv00 0
#define rba_BCL_CONFIG_MISC_WITH_TLV 0
#define rba_BCL_CONFIG_Kem_OaepShaTwo256_WITH_katDecCustom_m1536e17 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m3066e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1536e17s160 0
#define rba_BCL_CONFIG_Sig_WITH_PssMgf1ShaOne160_GENERATE 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m3067e17s160 0
#define rba_BCL_CONFIG_PkC_WITH_Rsa 1
#define rba_BCL_CONFIG_MISC_TESTS 0
#define rba_BCL_CONFIG_MISC_WITH_TRICORE_SIMIO 0
#define rba_BCL_CONFIG_Kem_OaepShaTwo256_WITH_katEncCustom_m1024e17 0
#define rba_BCL_CONFIG_Kem_OaepShaTwo224_WITH_katEncCustom_m3072e17 0
#define rba_BCL_CONFIG_Kem_OaepRipemd160_WITH_katDecCustom_m3072e17 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m3068e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m1529e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCustom0m3069e17s160 0
#define rba_BCL_CONFIG_Dem_EtmCbcIsoRandAes128OmacAes128_WITH_katCustom0 0
#define rba_BCL_CONFIG_Hash_SUPPORT 1
#define rba_BCL_CONFIG_Kem_OaepShaTwo224_WITH_katEncCustom_m2048e17 0
#define rba_BCL_CONFIG_Kem_OaepRipemd160_WITH_katDecCustom_m2048e17 0
#define rba_BCL_CONFIG_Sig_WITH_CAL_VERIFY 1
#define rba_BCL_CONFIG_Kem_OaepShaTwo224_WITH_katEncCustom_m1536e17 0
#define rba_BCL_CONFIG_Kem_OaepRipemd160_WITH_katDecCustom_m1536e17 0
#define rba_BCL_CONFIG_Kem_WITH_ENCRYPTION 0
#define rba_BCL_CONFIG_ARCH_TRICORE_HAVE_TC1766A 0
#define rba_BCL_CONFIG_Kem_OaepShaTwo256_WITH_katEncCustom_m3072e17 0
#define rba_BCL_CONFIG_Kem_OaepRipemd160_WITH_katEncCustom_m1024e17 0
#define rba_BCL_CONFIG_Sig_PKCS1v1d5 1
#define rba_BCL_CONFIG_Drbg_WITH_Sp800d90Hash 0
#define rba_BCL_CONFIG_Kem_OaepShaTwo256_WITH_katEncCustom_m2048e17 0
#define rba_BCL_CONFIG_Kem_WITH_OaepMgf1ShaOne160_ENCRYPTION 0
#define rba_BCL_CONFIG_Blkc_WITH_MCTDEC 0
#define rba_BCL_CONFIG_Kem_OaepShaTwo256_WITH_katEncCustom_m1536e17 0
#define rba_BCL_CONFIG_Sig_KATVER_SHOW_ALL 0
#define rba_BCL_CONFIG_CHECK_MIN_KEY_LEN 1
#define rba_BCL_CONFIG_ARCH_TRICORE_HAVE_TC1796B 1
#define rba_BCL_CONFIG_Kem_KATDEC 0
#define rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5ShaOne160_VERIFY 1
#define rba_BCL_CONFIG_Kem_OaepRipemd160_WITH_katEncCustom_m3072e17 0
#define rba_BCL_CONFIG_Dem_EtmCtr32Aes128HmacShaTwo224_WITH_katCustom0 0
#define rba_BCL_CONFIG_Hash_WITH_ShaOne160v00 0
#define rba_BCL_CONFIG_Dem_EtmCbcPkcs5Aes128CmacAes128_WITH_katCustom0 0
#define rba_BCL_CONFIG_Dem_WITH_NAE_EMU 0
#define rba_BCL_CONFIG_Mac_KATGEN 0
#define rba_BCL_CONFIG_Hash_WITH_ShaOne160v10 0
#define rba_BCL_CONFIG_Hash_WITH_ShaOne160v01 0
#define rba_BCL_CONFIG_Blkc_WITH_Aes128 1
#define rba_BCL_CONFIG_Kem_OaepRipemd160_WITH_katEncCustom_m2048e17 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1020e17s224 0
#define rba_BCL_CONFIG_Hash_WITH_ShaOne160v20 0
#define rba_BCL_CONFIG_Hash_WITH_ShaOne160v11 0
#define rba_BCL_CONFIG_Kem_OaepRipemd160_WITH_katEncCustom_m1536e17 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1021e17s224 0
#define rba_BCL_CONFIG_Hash_WITH_ShaOne160v21 1
#define rba_BCL_CONFIG_Kem_WITH_OaepMgf1Calv00_DECRYPTION 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1022e17s224 0
#define rba_BCL_CONFIG_Mac_WITH_BENM 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1023e17s224 0
#define rba_BCL_CONFIG_Sig_WITH_PssMgf1Calv00_GENERATE 0
#define rba_BCL_CONFIG_Dem_EtmCtr32Aes128HmacShaTwo256_WITH_katCustom0 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m2041e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1024e17s224 0
#define rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Cal 1
#define rba_BCL_CONFIG_Dem_EtmCbcIsoZeroAes128CmacAes128_WITH_katCustom0 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m2042e17s224 0
#define rba_BCL_CONFIG_Blkc_WITH_MCTENC 0
#define rba_BCL_CONFIG_Nae_WITH_BENM 0
/* #define rba_BCL_CONFIG_0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m2043e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1530e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1017e17s224 0
/* #define rba_BCL_CONFIG_1 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Kem_KATENC 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m3070e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m2044e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1531e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1018e17s224 0
#define rba_BCL_CONFIG_Dem_WITH_BENM 0
/* #define rba_BCL_CONFIG_2 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m3071e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m2045e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1532e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1019e17s224 0
#define rba_BCL_CONFIG_Dem_EtmCtr32Aes128HmacRipemd160_WITH_katCustom0 0
#define rba_BCL_CONFIG_Mac_HmacRipemd160_WITH_katgenRipemdPage 0
#define rba_BCL_CONFIG_Mac_WITH_CmacAes128 1
/* #define rba_BCL_CONFIG_3 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m3072e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m2046e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1533e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1020e17s160 0
#define rba_BCL_CONFIG_Mac_CmacAes128_WITH_katverCavs5S 0
/* #define rba_BCL_CONFIG_4 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Kem_WITH_OaepMgf1ShaTwo224_DECRYPTION 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1020e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m2047e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1534e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1021e17s160 0
#define rba_BCL_CONFIG_PkC_MPI_TESTS 0
/* #define rba_BCL_CONFIG_5 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1021e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m3065e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m2048e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1535e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1022e17s160 0
#define rba_BCL_CONFIG_Sig_WITH_PssMgf1ShaTwo224_GENERATE 0
#define rba_BCL_CONFIG_Dem_EtmCbcPkcs5Aes128OmacAes128_WITH_katCustom0 0
#define rba_BCL_CONFIG_Dem_WITH_Etm 0
#define rba_BCL_CONFIG_MISC_HAVE_LEDS 1
#define rba_BCL_CONFIG_CC_OPTIMIZE_FOR_SIZE 1
#define rba_BCL_CONFIG_Kem_WITH_OaepMgf1Calv00_ENCRYPTION 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1022e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m3066e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1536e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1023e17s160 0
#define rba_BCL_CONFIG_PkC_USE_GigaCrtEXP 0
#define rba_BCL_CONFIG_Drbg_Sp800d90HashRipemd160_WITH_katCustom 0
#define rba_BCL_CONFIG_Mac_HmacRipemd128_WITH_katgenRipemdPage 0
#define rba_BCL_CONFIG_Kem_OaepMgf1Calv00_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1023e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m3067e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m2041e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1024e17s160 0
/* #define rba_BCL_CONFIG_8 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_GCOV_PROFILING 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m2041e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1024e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m3068e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m1529e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m2042e17s160 0
#define rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00_VERIFY 1
#define rba_BCL_CONFIG_Sig_WITH_ANY_VERIFY 1
#define rba_BCL_CONFIG_Drbg_ALLOW_K2 0
#define rba_BCL_CONFIG_Mac_OmacAes128_WITH_katgenOmacProp 0
/* #define rba_BCL_CONFIG_Kem_WITH_BENM 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Kem_WITH_OaepMgf1ShaTwo256_DECRYPTION 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m2042e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCustom0m3069e17s224 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m2043e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1530e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1017e17s160 0
#define rba_BCL_CONFIG_Dem_EtmCbcIsoRandAes128HmacShaOne160_WITH_katCustom0 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m2043e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1530e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1017e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m3070e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m2044e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1531e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1018e17s160 0
#define rba_BCL_CONFIG_Sig_WITH_PssMgf1ShaTwo256_GENERATE 0
#define rba_BCL_CONFIG_Dem_EtmCbcIsoZeroAes128OmacAes128_WITH_katCustom0 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m3070e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m2044e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1531e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1018e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m3071e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m2045e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1532e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1019e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m3071e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m2045e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1532e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1019e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m3072e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m2046e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1533e17s160 0
#define rba_BCL_CONFIG_Mac_KATVER 0
#define rba_BCL_CONFIG_MISC_HAVE_TIME 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m3072e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m2046e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1533e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m2047e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1534e17s160 0
#define rba_BCL_CONFIG_Kem_WITH_OaepMgf1Ripemd160_DECRYPTION 0
#define rba_BCL_CONFIG_Kem_WITH_OaepMgf1ShaTwo224_ENCRYPTION 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m2047e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1534e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m3065e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m2048e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1535e17s160 0
#define rba_BCL_CONFIG_Mac_WITH_OmacAes128 0
#define rba_BCL_CONFIG_Sig_WITH_BENM 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m3065e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m2048e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1535e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m3066e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1536e17s160 0
#define rba_BCL_CONFIG_Sig_WITH_PssMgf1Ripemd160_GENERATE 0
#define rba_BCL_CONFIG_PkC_WITH_Mpi0_TESTS 0
#define rba_BCL_CONFIG_MISC_TESTS_WITH_LEDS 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m3066e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1536e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m3067e17s160 0
#define rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5ShaTwo224_VERIFY 0
#define rba_BCL_CONFIG_PkC_WITH_Mpi1_TESTS 0
#define rba_BCL_CONFIG_MISC_PLL_TC17X6_OSC_CLOCKS_PER_SEC 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m3067e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m3068e17s160 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m1529e17s160 0
#define rba_BCL_CONFIG_PkC_WITH_Mpi2_TESTS 0
#define rba_BCL_CONFIG_Drbg_Ais20BlkcAes128_WITH_katCustom 0
#define rba_BCL_CONFIG_Mac_HmacRipemd160_WITH_katgenRfc2286 0
#define rba_BCL_CONFIG_Hash_WITH_ShaTwo224v00 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m3068e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m1529e17s256 0
#define rba_BCL_CONFIG_Sig_PssMgf1Ripemd160_WITH_katverCustom0m3069e17s160 0
#define rba_BCL_CONFIG_PkC_WITH_Mpi3_TESTS 0
#define rba_BCL_CONFIG_Hash_WITH_ShaTwo224v10 0
#define rba_BCL_CONFIG_Hash_WITH_ShaTwo224v01 0
/* #define rba_BCL_CONFIG_ARCH_X86 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Kem_WITH_OaepMgf1ShaTwo256_ENCRYPTION 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCustom0m3069e17s256 0
#define rba_BCL_CONFIG_Hash_WITH_ShaTwo224v20 0
#define rba_BCL_CONFIG_Hash_WITH_ShaTwo224v11 0
#define rba_BCL_CONFIG_Hash_WITH_ShaTwo224v21 0
#define rba_BCL_CONFIG_MISC_WITH_DRBG 0
#define rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5ShaTwo256_VERIFY 1
#define rba_BCL_CONFIG_Mac_HmacRipemd128_WITH_katgenRfc2286 0
#define rba_BCL_CONFIG_Blkc_WITH_CAL 1
#define rba_BCL_CONFIG_Hash_WITH_ShaTwo256v00 0
#define rba_BCL_CONFIG_Hash_WITH_ShaTwo256v10 0
#define rba_BCL_CONFIG_Hash_WITH_ShaTwo256v01 0
#define rba_BCL_CONFIG_MISC_WITH_BENM 0
#define rba_BCL_CONFIG_ARCH_TRICORE_HAVE_EXTRAM 1
#define rba_BCL_CONFIG_Kem_WITH_OaepMgf1Ripemd160_ENCRYPTION 0
#define rba_BCL_CONFIG_Drbg_WITH_CAL 1
#define rba_BCL_CONFIG_Hash_WITH_ShaTwo256v20 0
#define rba_BCL_CONFIG_Hash_WITH_ShaTwo256v11 0
#define rba_BCL_CONFIG_Hash_WITH_ShaTwo256v21 1
#define rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Ripemd160_VERIFY 1
#define rba_BCL_CONFIG_Hash_WITH_Ripemd160v00 0
#define rba_BCL_CONFIG_Hash_WITH_Ripemd160v10 0
#define rba_BCL_CONFIG_Drbg_WITH_Ais20Lcg64v00 0
#define rba_BCL_CONFIG_Hash_WITH_Ripemd160v20 1
#define rba_BCL_CONFIG_Hash_WITH_CAL 1
#define rba_BCL_CONFIG_MISC_WITH_LEDS 0
#define rba_BCL_CONFIG_ARCH_TRICORE_REGION_IROM 1
#define rba_BCL_CONFIG_Sig_KATVER 0
/* #define rba_BCL_CONFIG_Dem_EtmCtr32Aes128CmacAes128_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_PkC_WITH_GigaEXP_TESTS 0
#define rba_BCL_CONFIG_Drbg_WITH_Ais20Lcg64v10 0
#define rba_BCL_CONFIG_Dem_EtmCbcPkcs5Aes128HmacShaOne160_WITH_katCustom0 0
#define rba_BCL_CONFIG_Drbg_WITH_Ais20Lcg64v11 0
#define rba_BCL_CONFIG_Hash_WITH_Ripemd128v00 0
#define rba_BCL_CONFIG_Hash_WITH_Ripemd128v10 0
#define rba_BCL_CONFIG_Hash_WITH_Ripemd128v20 0
#define rba_BCL_CONFIG_CHECK_MIN_TAG_LEN_STRICT 1
#define rba_BCL_CONFIG_MISC_TESTS_WITH_DOTS 0
#define rba_BCL_CONFIG_Core_WITH_CAL 1
#define rba_BCL_CONFIG_Dem_EtmCbcIsoRandAes128HmacShaTwo224_WITH_katCustom0 0
#define rba_BCL_CONFIG_Nae_KAT 0
#define rba_BCL_CONFIG_PkC_WITH_Mgf1Cal 0
#define rba_BCL_CONFIG_Hash_WITH_ShaOne160 1
#define rba_BCL_CONFIG_CHECK_MIN_TAG_LEN_OFF 0
#define rba_BCL_CONFIG_Dem_EtmCbcIsoZeroAes128HmacShaOne160_WITH_katCustom0 0
#define rba_BCL_CONFIG_Dem_KAT 0
#define rba_BCL_CONFIG_MISC_WITH_TIME 0
#define rba_BCL_CONFIG_Blkc_WITH_KAT 0
#define rba_BCL_CONFIG_ARCH_TRICORE_HAVE_EXTROM 1
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCavs11m1024e24s160 0
#define rba_BCL_CONFIG_PkC_WITH_EXAMPLES 0
#define rba_BCL_CONFIG_Dem_EtmCbcIsoRandAes128HmacShaTwo256_WITH_katCustom0 0
#define rba_BCL_CONFIG_Drbg_WITH_KAT 0
#define rba_BCL_CONFIG_Mac_KATVER_REUSE_GEN 0
#define rba_BCL_CONFIG_Mac_KATGEN_REUSE_VER 0
#define rba_BCL_CONFIG_Mac_WITH_HmacShaOne160 0
#define rba_BCL_CONFIG_Drbg_WITH_Ais20BlkcCalv00 0
#define rba_BCL_CONFIG_ARCH_TRICORE_TRIBOARD_TC1796B 1
/* #define rba_BCL_CONFIG_Dem_EtmCtr32Aes128OmacAes128_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Dem_EtmCbcIsoRandAes128HmacRipemd160_WITH_katCustom0 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXP 1
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCavs11m2048e24s160 0
#define rba_BCL_CONFIG_Drbg_Ais20Lfsr64 0
#define rba_BCL_CONFIG_Mac_CmacAes128_WITH_katverCavs5L1 0
#define rba_BCL_CONFIG_Hash_WITH_KAT 0
#define rba_BCL_CONFIG_Blkc_WITH_ANY 1
#define rba_BCL_CONFIG_Mac_CmacAes128_WITH_katverCavs5L2 0
#define rba_BCL_CONFIG_Mac_CmacAes128_WITH_katverCavs5L3 0
#define rba_BCL_CONFIG_Drbg_WITH_ANY 0
#define rba_BCL_CONFIG_Mac_CmacAes128_WITH_katverCavs5L4 0
/* #define rba_BCL_CONFIG_10 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_PkC_GIGAEXP 1
#define rba_BCL_CONFIG_Drbg_WITH_Ais20HashCalv00 0
#define rba_BCL_CONFIG_Hash_WITH_MCT 0
#define rba_BCL_CONFIG_Misc_Benm_WITH_CALIB_60SEC 0
/* #define rba_BCL_CONFIG_20 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_PkC_WITH_Rsa_PUB 1
#define rba_BCL_CONFIG_Nae_WITH_PaddingZero 1
#define rba_BCL_CONFIG_Mac_WITH_CmacCalv00 1
/* #define rba_BCL_CONFIG_32 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Hash_WITH_ANY 1
#define rba_BCL_CONFIG_Dem_WITH_PaddingZero 0
#define rba_BCL_CONFIG_Nae_CbcCalv00_WITH_EXAMPLE 0
/* #define rba_BCL_CONFIG_16 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Dem_EtmCbcPkcs5Aes128HmacShaTwo224_WITH_katCustom0 0
/* #define rba_BCL_CONFIG_90 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Nae_Ctr32Aes128_WITH_katCustom 0
#define rba_BCL_CONFIG_Nae_PADDING 1
#define rba_BCL_CONFIG_Mac_WITH_HmacCalv00 0
#define rba_BCL_CONFIG_Mac_WITH_EXAMPLES 0
#define rba_BCL_CONFIG_Drbg_Ais20HashShaOne160_WITH_katCustom 0
#define rba_BCL_CONFIG_Hash_WITH_ShaTwo224 0
#define rba_BCL_CONFIG_Nae_WITH_EXAMPLES 0
#define rba_BCL_CONFIG_Dem_EtmCbcPkcs5Aes128HmacShaTwo256_WITH_katCustom0 0
#define rba_BCL_CONFIG_Dem_EtmCbcIsoZeroAes128HmacShaTwo224_WITH_katCustom0 0
#define rba_BCL_CONFIG_Blkc_Aes128v21_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_Dem_WITH_EXAMPLES 0
/* #define rba_BCL_CONFIG_1048576 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCavs11m1024e24s160 0
#define rba_BCL_CONFIG_Mac_WITH_OmacCalv00 0
#define rba_BCL_CONFIG_Hash_WITH_ShaTwo256 1
#define rba_BCL_CONFIG_MISC_WITH_BUILDENV_TESTS 0
#define rba_BCL_CONFIG_Mac_WITH_HmacShaTwo224 0
#define rba_BCL_CONFIG_Sig_WITH_BENM_VERIFY 0
#define rba_BCL_CONFIG_Dem_EtmCbcPkcs5Aes128HmacRipemd160_WITH_katCustom0 0
#define rba_BCL_CONFIG_Dem_EtmCbcIsoZeroAes128HmacShaTwo256_WITH_katCustom0 0
#define rba_BCL_CONFIG_Drbg_WITH_Ais20Blkc 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCavs11m1024e24s160 0
/* #define rba_BCL_CONFIG_Dem_EtmCtr32Aes128HmacShaOne160_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Nae_WITH_PaddingIsoRand 0
#define rba_BCL_CONFIG_PkC_DerDec_TESTS 0
#define rba_BCL_CONFIG_Drbg_Sp800d90HashCalv00_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_Hash_WITH_Ripemd160 1
#define rba_BCL_CONFIG_Kem_WITH_EXAMPLES 0
#define rba_BCL_CONFIG_Dem_WITH_PaddingIsoRand 0
#define rba_BCL_CONFIG_Mac_WITH_HmacShaTwo256 0
#define rba_BCL_CONFIG_Blkc_WITH_DECRYPTION 1
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo224_WITH_katverCavs11m2048e24s224 0
#define rba_BCL_CONFIG_Sig_PSS 0
#define rba_BCL_CONFIG_Dem_EtmCbcIsoZeroAes128HmacRipemd160_WITH_katCustom0 0
#define rba_BCL_CONFIG_Drbg_WITH_Ais20Lcg64 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcIsoRandAes128CmacAes128_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Hash_WITH_Ripemd128 0
#define rba_BCL_CONFIG_Drbg_WITH_Ais20Hash 0
#define rba_BCL_CONFIG_Mac_WITH_HmacRipemd160 0
#define rba_BCL_CONFIG_Sig_WITH_EXAMPLES 0
#define rba_BCL_CONFIG_Dem_NaeCbcCalv00_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_MISC_WITH_CLOCK_TC17X6 0
#define rba_BCL_CONFIG_PkC_Mpi_1024_BITS_PER_GIGA_MODULUS 0
#define rba_BCL_CONFIG_Dem_NaeCtr32Aes128_WITH_katCustom 0
#define rba_BCL_CONFIG_Mac_WITH_HmacRipemd128 0
#define rba_BCL_CONFIG_PkC_CvcProfile1_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaTwo256_WITH_katverCavs11m2048e24s256 0
#define rba_BCL_CONFIG_Nae_WITH_Ctr32Calv00 0
/* #define rba_BCL_CONFIG_20000000 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_ARCH_TRICORE_LEDALIGHT 0
#define rba_BCL_CONFIG_PkC_WITH_DerDec_TESTS_ASN1 0
#define rba_BCL_CONFIG_Misc_Benm_CHUNK_LEN 0
#define rba_BCL_CONFIG_Sig_WITH_PssMgf1Calv00 0
#define rba_BCL_CONFIG_PkC_Mpi_MIN_2048_BITS 1
#define rba_BCL_CONFIG_PkC_Mpi_3072_BITS_PER_GIGA_MODULUS 0
#define rba_BCL_CONFIG_Drbg_Ais20HashShaTwo224_WITH_katCustom 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcIsoRandAes128OmacAes128_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_MISC_WITH_EXAMPLES 0
#define rba_BCL_CONFIG_MISC_WITH_DRBG_FWD 0
#define rba_BCL_CONFIG_PkC_WITH_GigaCrtEXP 0
#define rba_BCL_CONFIG_PkC_Mpi_2048_BITS_PER_GIGA_MODULUS 1
#define rba_BCL_CONFIG_Mac_Cal_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_Dem_EtmCalv00_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_PkC_Mpi_1536_BITS_PER_GIGA_MODULUS 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1020e17 0
/* #define rba_BCL_CONFIG_Dem_WITH_NaeCtr32v00 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Drbg_Sp800d90HashShaOne160_WITH_katCavs11 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1021e17 0
#define rba_BCL_CONFIG_Nae_Cal_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_Drbg_Ais20HashShaTwo256_WITH_katCustom 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1022e17 0
#define rba_BCL_CONFIG_PkC_GigaEXP_PUBUSE_v0000 0
#define rba_BCL_CONFIG_Drbg_Sp800d90Hash 0
#define rba_BCL_CONFIG_MISC_LOG_MIN_SEVERITY 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1023e17 0
#define rba_BCL_CONFIG_Dem_Cal_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_Nae_WITH_PaddingPkcs5 1
#define rba_BCL_CONFIG_PkC_GigaEXP_PUBUSE_v1000 0
#define rba_BCL_CONFIG_PkC_GigaEXP_PUBUSE_v0100 0
#define rba_BCL_CONFIG_PkC_GigaEXP_PUBUSE_v0001 0
#define rba_BCL_CONFIG_Blkc_MCTDEC 0
#define rba_BCL_CONFIG_Blkc_Aes128_WITH_katCavs5 0
#define rba_BCL_CONFIG_PkC_WITH_TESTS 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m2041e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1024e17 0
#define rba_BCL_CONFIG_PkC_GigaEXP_PUBUSE_v1100 0
#define rba_BCL_CONFIG_PkC_GigaEXP_PUBUSE_v1001 0
#define rba_BCL_CONFIG_PkC_GigaEXP_PUBUSE_v0101 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m2042e17 0
#define rba_BCL_CONFIG_Dem_WITH_PaddingPkcs5 0
#define rba_BCL_CONFIG_PkC_GigaEXP_PUBUSE_v1101 1
#define rba_BCL_CONFIG_MISC_WITH_DEBUG 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m2043e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1530e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1017e17 0
/* #define rba_BCL_CONFIG_Dem_EtmCtr32Aes128HmacShaTwo224_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Drbg_Ais20HashRipemd160_WITH_katCustom 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m3070e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m2044e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1531e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1018e17 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcPkcs5Aes128CmacAes128_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Mac_WITH_CmacCal 1
#define rba_BCL_CONFIG_Blkc_Aes128 1
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m3071e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m2045e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1532e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1019e17 0
#define rba_BCL_CONFIG_Nae_WITH_PaddingIsoZero 1
#define rba_BCL_CONFIG_CC_OPTIMIZE_OFF 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m3072e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m2046e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1533e17 0
#define rba_BCL_CONFIG_PkC_WITH_DerDec_ASN1 0
/* #define rba_BCL_CONFIG_100 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_MISC_HAVE_STDIO 1
#define rba_BCL_CONFIG_Kem_Cal_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m2047e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1534e17 0
#define rba_BCL_CONFIG_Dem_WITH_PaddingIsoZero 0
#define rba_BCL_CONFIG_Drbg_Ais20Lcg64_WITH_katCustom 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m3065e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m2048e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1535e17 0
/* #define rba_BCL_CONFIG_Dem_EtmCtr32Aes128HmacShaTwo256_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_PkC_WITH_GigaEXPv0000 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m3066e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1536e17 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcIsoZeroAes128CmacAes128_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Nae_CbcIsoRandAes128_WITH_katCustom 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXPv1000 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXPv0100 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXPv0001 0
#define rba_BCL_CONFIG_Mac_WITH_HmacCal 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m3067e17 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXPv1100 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXPv1001 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXPv0101 0
#define rba_BCL_CONFIG_Blkc_MCTENC 0
#define rba_BCL_CONFIG_CHECK_MIN_TAG_LEN_MINIMUM 0
#define rba_BCL_CONFIG_ARCH_TRICORE 1
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m3068e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m1529e17 0
#define rba_BCL_CONFIG_Nae_CbcZeroAes128_WITH_katCavs 0
#define rba_BCL_CONFIG_Nae_EcbIsoRandAes128_WITH_katCustom 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXPv1101 1
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCustom0m3069e17 0
#define rba_BCL_CONFIG_Sig_WITH_CAL_GENERATE 0
#define rba_BCL_CONFIG_Sig_Cal_WITH_EXAMPLE 0
/* #define rba_BCL_CONFIG_Dem_EtmCtr32Aes128HmacRipemd160_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Dem_WITH_NaeCtr32Calv00 0
#define rba_BCL_CONFIG_Nae_EcbZeroAes128_WITH_katCavs 0
#define rba_BCL_CONFIG_Blkc_WITH_BENM 0
/* #define rba_BCL_CONFIG_512 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_PkC_SUPPORT 1
/* #define rba_BCL_CONFIG_Dem_EtmCbcPkcs5Aes128OmacAes128_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Mac_WITH_OmacCal 0
#define rba_BCL_CONFIG_Drbg_WITH_BENM 0
#define rba_BCL_CONFIG_MISC_LEDS_COUNT 0
#define rba_BCL_CONFIG_Nae_WITH_Ctr32 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXP_KAT 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXP_katCustom_1024 0
#define rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5ShaOne160_GENERATE 0
#define rba_BCL_CONFIG_Mac_WITH_TESTS 0
#define rba_BCL_CONFIG_CC_OPTIMIZE_FOR_SPEED2 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcIsoRandAes128HmacShaOne160_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_CC_OPTIMIZE_FOR_SPEED3 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcIsoZeroAes128OmacAes128_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_PkC_WITH_GigaEXP_MCT 0
#define rba_BCL_CONFIG_Hash_WITH_BENM 0
#define rba_BCL_CONFIG_Kem_OAEP 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1020e17 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXP_mctCustom_1024 0
#define rba_BCL_CONFIG_Drbg_Sp800d90HashShaTwo224_WITH_katCavs11 0
#define rba_BCL_CONFIG_Nae_WITH_TESTS 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1021e17 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXP_katCustom_3072 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1022e17 0
#define rba_BCL_CONFIG_Dem_WITH_TESTS 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1023e17 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXP_katCustom_2048 0
#define rba_BCL_CONFIG_PkC_Mpi_1024_BITS_PER_GIGA_MODULUS_SUPPORTED 1
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m2041e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1024e17 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXP_katCustom_1536 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1020e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m2042e17 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXP_mctCustom_3072 0
#define rba_BCL_CONFIG_Drbg_Sp800d90HashShaTwo256_WITH_katCavs11 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1021e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m2043e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1530e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1017e17 0
#define rba_BCL_CONFIG_Sig_WITH_PssMgf1ShaOne160_VERIFY 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1022e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m3070e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m2044e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1531e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1018e17 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXP_mctCustom_2048 0
#define rba_BCL_CONFIG_MAP_FILE_GENERATION 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1023e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m3071e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m2045e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1532e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1019e17 0
#define rba_BCL_CONFIG_PkC_WITH_GigaEXP_mctCustom_1536 0
#define rba_BCL_CONFIG_PkC_Mpi_3072_BITS_PER_GIGA_MODULUS_SUPPORTED 0
#define rba_BCL_CONFIG_MISC_WITH_STDIO 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m2041e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1024e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m3072e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m2046e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1533e17 0
#define rba_BCL_CONFIG_Dem_NaeCbcIsoRandAes128_WITH_katCustom 0
#define rba_BCL_CONFIG_Nae_CbcPkcs5Aes128_WITH_katCustom 0
#define rba_BCL_CONFIG_Kem_WITH_TESTS 0
#define rba_BCL_CONFIG_ARCH_HAVE_UINT64 1
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m2042e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m2047e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1534e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1020e17 0
#define rba_BCL_CONFIG_PkC_Mpi_2048_BITS_PER_GIGA_MODULUS_SUPPORTED 1
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m2043e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1530e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1017e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m3065e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m2048e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1535e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1021e17 0
#define rba_BCL_CONFIG_Dem_NaeCbcZeroAes128_WITH_katCavs 0
#define rba_BCL_CONFIG_Dem_NaeEcbIsoRandAes128_WITH_katCustom 0
#define rba_BCL_CONFIG_Nae_EcbPkcs5Aes128_WITH_katCustom 0
#define rba_BCL_CONFIG_PkC_Mpi_1536_BITS_PER_GIGA_MODULUS_SUPPORTED 1
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m3070e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m2044e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1531e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1018e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m3066e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1536e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1022e17 0
#define rba_BCL_CONFIG_Mac_SUPPORT 1
#define rba_BCL_CONFIG_MISC_BENM 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m3071e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m2045e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1532e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1019e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m3067e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1023e17 0
#define rba_BCL_CONFIG_Sig_WITH_PssMgf1Cal 0
#define rba_BCL_CONFIG_Dem_NaeEcbZeroAes128_WITH_katCavs 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m3072e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m2046e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1533e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m3068e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m1529e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m2041e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1024e17 0
#define rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00_GENERATE 0
#define rba_BCL_CONFIG_Sig_WITH_ANY_GENERATE 0
#define rba_BCL_CONFIG_Nae_CbcIsoZeroAes128_WITH_katCustom 0
#define rba_BCL_CONFIG_ALLOW_DEPRECATED 0
#define rba_BCL_CONFIG_HAVE_CORE_AU8LIB 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m2047e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1534e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCustom0m3069e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m2042e17 0
#define rba_BCL_CONFIG_Nae_SUPPORT 1
#define rba_BCL_CONFIG_Sig_WITH_TESTS 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m3065e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m2048e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1535e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m2043e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1530e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1017e17 0
#define rba_BCL_CONFIG_Nae_EcbIsoZeroAes128_WITH_katCustom 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m3066e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1536e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m3070e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m2044e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1531e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1018e17 0
#define rba_BCL_CONFIG_Dem_SUPPORT 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m3067e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m3071e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m2045e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1532e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1019e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m3068e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m1529e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m3072e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m2046e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1533e17 0
#define rba_BCL_CONFIG_Hash_ShaOne160_WITH_katCavs5 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCustom0m3069e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m2047e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1534e17 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcPkcs5Aes128HmacShaOne160_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_PkC_WITH_BENM_KEYS 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m3065e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m2048e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1535e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m3066e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1536e17 0
#define rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5ShaTwo224_GENERATE 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m3067e17 0
#define rba_BCL_CONFIG_Sig_WITH_PssMgf1Calv00_VERIFY 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcIsoRandAes128HmacShaTwo224_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Hash_ShaOne160_WITH_mctCavs5 0
#define rba_BCL_CONFIG_Hash_ShaOne160 1
#define rba_BCL_CONFIG_Kem_SUPPORT 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m3068e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m1529e17 0
#define rba_BCL_CONFIG_Hash_Ripemd160v20_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_MISC_WITH_TESTS 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5Ripemd160_WITH_katverCustom0m3069e17 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcIsoZeroAes128HmacShaOne160_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Blkc_KAT 0
#define rba_BCL_CONFIG_CC_ADD_AFLAGS ""
#define rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5ShaTwo256_GENERATE 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcIsoRandAes128HmacShaTwo256_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_PkC_WITH_GigaCrtEXPv1000 0
#define rba_BCL_CONFIG_CC_ADD_CFLAGS ""
#define rba_BCL_CONFIG_Dem_Cal_WITH_EXAMPLE_NAE 0
#define rba_BCL_CONFIG_PkC_WITH_Rsa_PRIV 1
#define rba_BCL_CONFIG_PkC_WITH_GigaCrtEXPv1100 0
#define rba_BCL_CONFIG_PkC_WITH_GigaCrtEXPv1001 0
#define rba_BCL_CONFIG_Drbg_KAT 0
#define rba_BCL_CONFIG_Sig_SUPPORT 1
#define rba_BCL_CONFIG_PkC_WITH_GigaCrtEXPv1101 0
#define rba_BCL_CONFIG_Sig_WITH_PssMgf1ShaTwo224_VERIFY 0
#define rba_BCL_CONFIG_Dem_NaeCbcPkcs5Aes128_WITH_katCustom 0
#define rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Ripemd160_GENERATE 0
#define rba_BCL_CONFIG_Blkc_Aes128_WITH_mctdecAescomp 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcIsoRandAes128HmacRipemd160_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Dem_NaeEcbPkcs5Aes128_WITH_katCustom 0
#define rba_BCL_CONFIG_Kem_WITH_KATDEC 0
#define rba_BCL_CONFIG_Hash_KAT 0
#define rba_BCL_CONFIG_Sig_WITH_PssMgf1ShaTwo256_VERIFY 0
#define rba_BCL_CONFIG_Dem_NaeCbcIsoZeroAes128_WITH_katCustom 0
#define rba_BCL_CONFIG_Nae_WITH_Padding 1
#define rba_BCL_CONFIG_Mac_WITH_KATGEN 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverNessie 0
#define rba_BCL_CONFIG_Dem_NaeEcbIsoZeroAes128_WITH_katCustom 0
#define rba_BCL_CONFIG_Dem_WITH_Padding 0
#define rba_BCL_CONFIG_Hash_MCT 0
/* #define rba_BCL_CONFIG_1024 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_MISC_HAVE_LEDS_4 0
#define rba_BCL_CONFIG_Sig_WITH_PssMgf1Ripemd160_VERIFY 0
#define rba_BCL_CONFIG_Blkc_Aes128_WITH_mctencAescomp 0
#define rba_BCL_CONFIG_Kem_WITH_KATENC 0
#define rba_BCL_CONFIG_Kem_WITH_OaepMgf1Calv00 0
#define rba_BCL_CONFIG_Hash_ShaTwo224_WITH_katCavs5 0
#define rba_BCL_CONFIG_MISC_HAVE_LEDS_8 1
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCavs11m1024e24 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcPkcs5Aes128HmacShaTwo224_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Mac_CmacAes128_WITH_katgenCavs5 0
#define rba_BCL_CONFIG_ARCH_TRICORE_HAVE_TRIBOARD 1
#define rba_BCL_CONFIG_Drbg_WITH_Ais20Lfsr64v00 0
#define rba_BCL_CONFIG_Hash_ShaTwo224_WITH_mctCavs5 0
#define rba_BCL_CONFIG_Hash_ShaTwo224 0
#define rba_BCL_CONFIG_Misc_Benm_TARGET_LEN 0
#define rba_BCL_CONFIG_Hash_ShaTwo256_WITH_katCavs5 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCavs11m3072e24 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcPkcs5Aes128HmacShaTwo256_katCustom0 0 -- removed due to type S_UNKNOWN */
/* #define rba_BCL_CONFIG_Dem_EtmCbcIsoZeroAes128HmacShaTwo224_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCavs11m2048e24 0
#define rba_BCL_CONFIG_Mac_HmacCalv00_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_Blkc_WITH_EXAMPLES 0
#define rba_BCL_CONFIG_ARCH_SIZET_64 0
#define rba_BCL_CONFIG_Hash_ShaTwo256_WITH_mctCavs5 0
#define rba_BCL_CONFIG_Hash_ShaTwo256 1
#define rba_BCL_CONFIG_UNAME_RELEASE 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcPkcs5Aes128HmacRipemd160_katCustom0 0 -- removed due to type S_UNKNOWN */
/* #define rba_BCL_CONFIG_Dem_EtmCbcIsoZeroAes128HmacShaTwo256_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_Mac_WITH_KATVER 0
#define rba_BCL_CONFIG_Drbg_WITH_EXAMPLES 0
#define rba_BCL_CONFIG_MISC_PLL_TC17X6_HALFSYS 0
#define rba_BCL_CONFIG_Drbg_Ais20Blkc 0
#define rba_BCL_CONFIG_Mac_WITH_CAL 1
#define rba_BCL_CONFIG_Hash_Ripemd160 1
#define rba_BCL_CONFIG_HAVE_CORE_AU32LIB 0
/* #define rba_BCL_CONFIG_Dem_EtmCbcIsoZeroAes128HmacRipemd160_katCustom0 0 -- removed due to type S_UNKNOWN */
#define rba_BCL_CONFIG_PkC_Mpi_BITS_PER_LIMB 32
#define rba_BCL_CONFIG_Drbg_Ais20Lcg64 0
#define rba_BCL_CONFIG_Hash_WITH_EXAMPLES 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaOne160_WITH_katverCavs5m1536 0
#define rba_BCL_CONFIG_Nae_WITH_CAL 1
#define rba_BCL_CONFIG_Hash_Ripemd128 0
#define rba_BCL_CONFIG_Dem_WITH_CAL 0
#define rba_BCL_CONFIG_PkC_WITH_ANY 1
#define rba_BCL_CONFIG_Drbg_Ais20Hash 0
#define rba_BCL_CONFIG_ARCH_TRICORE_HAVE_TC1766 0
#define rba_BCL_CONFIG_PkC_GigaEXP_PRIVUSE_v0000 0
#define rba_BCL_CONFIG_PkC_GigaEXP_PRIVUSE_v1000 0
#define rba_BCL_CONFIG_PkC_GigaEXP_PRIVUSE_v0100 0
#define rba_BCL_CONFIG_PkC_GigaEXP_PRIVUSE_v0001 0
#define rba_BCL_CONFIG_ARCH_TRICORE_HAVE_TC1796 1
#define rba_BCL_CONFIG_PkC_GigaEXP_PRIVUSE_v1100 0
#define rba_BCL_CONFIG_PkC_GigaEXP_PRIVUSE_v1001 0
#define rba_BCL_CONFIG_PkC_GigaEXP_PRIVUSE_v0101 0
#define rba_BCL_CONFIG_Kem_WITH_CAL 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCavs11m1024e24 0
#define rba_BCL_CONFIG_PkC_GigaEXP_PRIVUSE_v1101 1
#define rba_BCL_CONFIG_Sig_WITH_BENM_GENERATE 0
#define rba_BCL_CONFIG_Sig_WITH_KATVER 0
#define rba_BCL_CONFIG_Dem_EtmCtr32Aes128CmacAes128_WITH_katCustom0 0
#define rba_BCL_CONFIG_MISC_EXAMPLES 0
#define rba_BCL_CONFIG_TOOLCHAIN_GNU 1
#define rba_BCL_CONFIG_ARCH_HAVE_TOOLCHAIN_GNU 1
#define rba_BCL_CONFIG_FRAME_POINTER 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCavs11m1024e24 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCavs11m3072e24 0
#define rba_BCL_CONFIG_MISC_PLL_TC17X6_KDIV 0
#define rba_BCL_CONFIG_Sig_WITH_CAL 1
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCavs11m2048e24 0
#define rba_BCL_CONFIG_Nae_WITH_KAT 0
#define rba_BCL_CONFIG_Sig_PssMgf1Calv00_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_MISC_PLL_TC17X6_NDIV 0
#define rba_BCL_CONFIG_Dem_WITH_KAT 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCavs11m3072e24 0
#define rba_BCL_CONFIG_Blkc_Cal_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_MISC_PLL_TC17X6_PDIV 0
#define rba_BCL_CONFIG_DEBUG_INFO 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCavs11m2048e24 0
#define rba_BCL_CONFIG_Mac_WITH_ANY 1
#define rba_BCL_CONFIG_MISC_PLL_TC17X6_STM_RMC 0
#define rba_BCL_CONFIG_Drbg_Cal_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_Mac_HmacShaOne160_WITH_katgenCavs5 0
#define rba_BCL_CONFIG_Sig_PssMgf1ShaOne160_WITH_katverCavs11m3072e24s0 0
#define rba_BCL_CONFIG_Dem_EtmCtr32Aes128OmacAes128_WITH_katCustom0 0
#define rba_BCL_CONFIG_Nae_WITH_ANY 1
#define rba_BCL_CONFIG_MISC_HAVE_PLL 1
#define rba_BCL_CONFIG_Kem_OaepShaOne160_WITH_katDecCustom_m1024e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo224_WITH_katverCavs5m1536 0
#define rba_BCL_CONFIG_Dem_WITH_ANY 0
#define rba_BCL_CONFIG_ARCH_TRICORE_HAVE_SIMIO 1
#define rba_BCL_CONFIG_PkC_Mpi_EXTRA_LIMBS_PER_GIGA 1
#define rba_BCL_CONFIG_Drbg_WITH_Ais20Lfsr64 0
#define rba_BCL_CONFIG_Hash_Cal_WITH_EXAMPLE 0
#define rba_BCL_CONFIG_ARCH_WITH_ASM 0
#define rba_BCL_CONFIG_MISC_HAVE_LEDS_32 0
#define rba_BCL_CONFIG_MISC_WITH_PLL_TC17X6 0
#define rba_BCL_CONFIG_Kem_OaepShaOne160_WITH_katDecCustom_m3072e17 0
#define rba_BCL_CONFIG_Sig_Pkcs1v1d5ShaTwo256_WITH_katverCavs5m1536 0
#define rba_BCL_CONFIG_Nae_WITH_CbcCalv00 1
#define rba_BCL_CONFIG_CHECK_DRBG_MIN_K3 0
#define rba_BCL_CONFIG_MISC_HAVE_LEDS_16 0
#define rba_BCL_CONFIG_Kem_OaepShaOne160_WITH_katDecCustom_m2048e17 0
#define rba_BCL_CONFIG_Nae_WITH_EcbCalv00 1
#define rba_BCL_CONFIG_Kem_OaepShaOne160_WITH_katDecCustom_m1536e17 0

#endif /* CORE_AUTOCONF_H */

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40_IFX.6.0.0; 1     01.12.2014 BRH4ABT
 *   Add of comment to autoconf file.
 * 
 * AR40_IFX.6.0.0; 0     20.11.2014 BRH4ABT
 *   IFX autoconf for rba_BCL release AR40.6.0.0
 * 
 * AR40_IFX.4.2.0; 0     01.04.2014 SSL2ABT
 *   Update for BCl release v2.6.0
 * 
 * AR40_IFX.4.1.0; 0     11.03.2014 SSL2ABT
 *   Implementation of signature generation/verification interface, BLC update
 * 
 * AR40_IFX.4.0.0; 1     13.12.2013 BRH4ABT
 *   CSCRM00482668: With header protection
 * 
 * AR40_IFX.4.0.0; 0     06.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * AR40_IFX.3.0.0; 0     20.06.2013 SW84FE
 *   adaption of new auto configuration file create with rba_BCL generator
 * 
 * AR40_IFX.2.0.0; 0     11.06.2013 SW84FE
 *   IFX specific configuration for rba_BCL
 * 
 * AR40.2.1.0; 0     02.05.2013 SW84FE
 *   Source Code version
 * 
 * AR40.2.0.0; 0     07.11.2012 SW84FE
 *   .
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/