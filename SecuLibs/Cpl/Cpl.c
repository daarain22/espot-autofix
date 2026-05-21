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
 * $Namespace_:\Comp\Cpl$
 * $Class_____:C$
 * $Name______:Cpl$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
*********************************************************************************************************
</BASDKey>*/

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "Cpl.h"




/*
**********************************************************************************************************************
* Cpl to rba_Bcl: Cpl_<Primitive>ConfigType
**********************************************************************************************************************
*/

#define CPL_START_SEC_CONST_32
#include "Cpl_MemMap.h"

/* Configuration of Cpl Hash functions */
const Cpl_HashConfigType Cpl_Hash_2_rbaBCL[CPL_HASH_CONFIGS] =
{
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v21 == 1)
    {
		/* Id */
		rba_BCL_Cal_ID_HASH_ShaOne160,

		/* digest length */
		rba_BCL_Hash_ShaOne160v21_DIGEST_LEN,

		/* block length */
		rba_BCL_Hash_ShaOne160v21_BLOCK_LEN
	},
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v21 == 1)
	{
		/* Id */
		rba_BCL_Cal_ID_HASH_ShaTwo256,

		/* digest length */
		rba_BCL_Hash_ShaTwo256v21_DIGEST_LEN,

		/* block length */
		rba_BCL_Hash_ShaTwo256v21_BLOCK_LEN
	},
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160v20 == 1)
	{
		/* Id */
		rba_BCL_Cal_ID_HASH_Ripemd160,

		/* digest length */
		rba_BCL_Hash_Ripemd160v20_DIGEST_LEN,

		/* block length */
		rba_BCL_Hash_Ripemd160v20_BLOCK_LEN
	}
#endif
};

/* Configuration of Cpl Symmetric Block Cipher functions */
const Cpl_SymBlockConfigType Cpl_SymBlock_2_rbaBCL[CPL_SYMBLOCK_CONFIGS] =
{
    /* Id*/
    {rba_BCL_Cal_ID_BLKC_Aes128, rba_BCL_Blkc_Aes128v21_KEY_LEN, rba_BCL_Blkc_Aes128v21_BLOCK_LEN}
};

/* Configurations of Cpl Symmetric Cipher functions */

const Cpl_SymConfigType Cpl_Sym_2_rbaBCL[CPL_SYM_CONFIGS] =
{
    /* Configuration for RBA_BCL_AES128_ECB_ZERO_V21 */
    {
        /* Id */
        rba_BCL_Cal_ID_BLKC_Aes128 | rba_BCL_Cal_ID_NAE_Ecb | rba_BCL_Cal_ID_NAE_PadZero,

        /* key*/
        rba_BCL_Blkc_Aes128v21_KEY_LEN,

        /*blocklength */
        rba_BCL_Blkc_Aes128v21_BLOCK_LEN

        /* index to get remainder
           length from context */
    },
    /* Configuration for RBA_BCL_AES128_CBC_PKCS7_V21 */
    {
        rba_BCL_Cal_ID_BLKC_Aes128 | rba_BCL_Cal_ID_NAE_Cbc | rba_BCL_Cal_ID_NAE_PadPkcs5,

        /* key*/
        rba_BCL_Blkc_Aes128v21_KEY_LEN,

        /*blocklength */
        rba_BCL_Blkc_Aes128v21_BLOCK_LEN

        /* index to get remainder
           length from context */
    }
};

const Cpl_MacConfigType Cpl_Mac_2_rbaBCL[CPL_MAC_CONFIGS] =
{
    /* Configuration for RBA_BCL_CMAC_CAL_V00 */
    {
        /* Id */
        (rba_BCL_Cal_ID_MAC_Cmac | rba_BCL_Cal_ID_BLKC_Aes128),

        /* Total Message length */
        rba_BCL_Blkc_Aes128v21_BLOCK_LEN

        /* Remainder length */
        /* not used by CMAC but maybe for other entries added later */
    }
};

const Cpl_SignatureConfigType Cpl_Sig_2_rbaBCL[CPL_SIGNATURE_CONFIGS] =
{
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v21 == 1)
    /* Configuration for RBA_BCL_RSASSA_PKCS1_V15_SHA1_160 */
    {
        /* Id */
        (rba_BCL_Cal_ID_SIG_RsaSsaPkcs1v1d5 | rba_BCL_Cal_ID_HASH_ShaOne160),

        /* digest length */
        rba_BCL_Hash_ShaOne160v21_DIGEST_LEN,

		/* position of private context */
        CAL_POS_PRIV_CTX
    },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v21 == 1)
    /* Configuration for RBA_BCL_RSASSA_PKCS1_V15_SHA2_256 */
    {
       /* Id */
       (rba_BCL_Cal_ID_SIG_RsaSsaPkcs1v1d5 | rba_BCL_Cal_ID_HASH_ShaTwo256),

       /* digest length */
       rba_BCL_Hash_ShaTwo256v21_DIGEST_LEN,

       /* position of private context */
       CAL_POS_PRIV_CTX
    },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160v20 == 1)
    /* Configuration for RBA_BCL_RSASSA_PKCS1_V15_RIPEMD_160 */
    {
       /* Id */
       (rba_BCL_Cal_ID_SIG_RsaSsaPkcs1v1d5 | rba_BCL_Cal_ID_HASH_Ripemd160),

       /* digest length */
       rba_BCL_Hash_Ripemd160v20_DIGEST_LEN,

       /* position of private context */
       CAL_POS_PRIV_CTX
    }
#endif
};

#define CPL_STOP_SEC_CONST_32
#include "Cpl_MemMap.h"


/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.6.0.0; 0     21.11.2014 BRH4ABT
 *   Adaptation to new rba_BCL for Cpl release AR40.6.0.0
 * 
 * AR40.5.1.0; 1     06.06.2014 SW84FE
 *   correction for compilation ability
 * 
 * AR40.5.1.0; 0     27.05.2014 SW84FE
 *   Prototype for Buffered CMAC
 * 
 * AR40.4.2.0; 0     31.03.2014 SSL2ABT
 *   CSCRM00645154: RSASSA-PKCS1-v1_5 als Project Provision fuer Projekt 
 *   Parkpilot GM O1SL
 * 
 * AR40.4.1.0; 3     10.03.2014 SSL2ABT
 *   Fixes after BCL update
 * 
 * AR40.4.1.0; 2     28.02.2014 SSL2ABT
 *   Fixes after review
 * 
 * AR40.4.1.0; 1     28.02.2014 SSL2ABT
 *   Fixes after review
 * 
 * AR40.4.1.0; 0     26.02.2014 ASS2FR
 *   CSCRM00602132: Development of Cal Interfaces for signature verification and
 *    generation
 * 
 * AR40.4.0.0; 1     11.12.2013 BRH4ABT
 *   CSCRM00482668: Review findings for CMAC
 * 
 * AR40.4.0.0; 0     06.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
