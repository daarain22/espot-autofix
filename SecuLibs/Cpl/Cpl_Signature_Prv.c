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
 * $Name______:Cpl_Signature_Prv$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#include "Cpl_Signature_Prv.h"

#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160 == 1)
/*!
 * \brief DigestInfo prefix for RIPEMD-160
 *
 * This is the prefix for DER-encoded DigestInfo (except the hash value itself)
 * for RIPEMD-160, as standardised in sect. 4.1.4 of MailTrusT Version 2.
 *
 * It contains a NULL parameters field in the AlgorithmIdentifier.
 */
static const
uint8 _diPrefix_Ripemd160_au8[] = {
        0x30, 0x21, 0x30, 0x09, 0x06, 0x05, 0x2B, 0x24,
        0x03, 0x02, 0x01, 0x05, 0x00, 0x04, 0x14
};
#endif /* (rba_BCL_CONFIG_Hash_WITH_Ripemd160 == 1) */

#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160 == 1)
/*!
 * \brief DigestInfo prefix for SHA-1
 *
 * This is the prefix for DER-encoded DigestInfo (except the hash value itself)
 * for SHA-1, as given in sect. 9.2 note 1 and sect. A.2.4.
 *
 * It contains a NULL parameters field in the AlgorithmIdentifier.
 */
static const
uint8 _diPrefix_ShaOne160_au8[] = {
        0x30, 0x21, 0x30, 0x09, 0x06, 0x05, 0x2b, 0x0e,
        0x03, 0x02, 0x1a, 0x05, 0x00, 0x04, 0x14
};
#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaOne160 == 1) */


#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224 == 1)
/*!
 * \brief DigestInfo prefix for SHA2-224
 *
 * This is the prefix for DER-encoded DigestInfo (except the hash value itself)
 * for SHA2-224, as given in sect. 9.2 note 1 and sect. A.2.4 of PKCS#1 v2.2
 * and in the separate note on RSA Labs' homepage for v2.1.
 *
 * It contains a NULL parameters field in the AlgorithmIdentifier.
 */
static const
uint8 _diPrefix_ShaTwo224_au8[] = {
        0x30, 0x2d, 0x30, 0x0d, 0x06, 0x09, 0x60, 0x86,
        0x48, 0x01, 0x65, 0x03, 0x04, 0x02, 0x04, 0x05,
        0x00, 0x04, 0x1c
};
#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaTwo224 == 1) */


#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256 == 1)
/*!
 * \brief DigestInfo prefix for SHA2-256
 *
 * This is the prefix for DER-encoded DigestInfo (except the hash value itself)
 * for SHA2-256, as given in sect. 9.2 note 1 and sect. A.2.4.
 *
 * It contains a NULL parameters field in the AlgorithmIdentifier.
 */
static const
uint8 _diPrefix_ShaTwo256_au8[] = {
        0x30, 0x31, 0x30, 0x0d, 0x06, 0x09, 0x60, 0x86,
        0x48, 0x01, 0x65, 0x03, 0x04, 0x02, 0x01, 0x05,
        0x00, 0x04, 0x20
};
#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaTwo256 == 1) */


/*!
 * \brief Executes the EMSA-PKCS1-v1_5 encoding operation
 *
 * Performs EMSA-PKCS1-v1_5 encoding of the hash value \a hash_pau8
 * based on the encoding steps in sect. 9.2. of the PKCS#1 RSA Cryptography Standard.
 *
 * \param[in]  hashId      identifier of the hash function used for signature generation
 * \param[in]  hashLen_l   length of hash value at \a hash_pau8, in bytes.
 * \param[in]  hash_pau8   pointer to buffer containing the hash value.
 * \param[in]  emLen_l     intended length of the encoded message (EM) at \a em_pau8, in bytes.
 * \param[out] em_pau8     pointer to buffer where the encoded message (EM) is stored.
 *
 * \return TRUE           encoding is valid.
 * \return FALSE          encoding is invalid.
 */
boolean Sig_EmsaPkcs1v1d5Encode(
        rba_BCL_Cal_Id_t hashId,
        size_t hashLen_l,
        const uint8 hash_pau8[],
        size_t emLen_l,
        uint8 em_pau8[] )
{
    boolean valid = FALSE;
    size_t diPrefixLen_l;
    size_t tLen_l;
    size_t offset_l;
    size_t i;
    const uint8 *diPrefix_pau8;

    /* determine DigestInfo length and reference value */
    switch(hashId)
    {
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160 == 1)
        case rba_BCL_Cal_ID_HASH_Ripemd160:
        {
            diPrefix_pau8 = &_diPrefix_Ripemd160_au8[0];
            diPrefixLen_l = sizeof(_diPrefix_Ripemd160_au8);
            break;
        }
#endif /* (rba_BCL_CONFIG_Hash_WITH_Ripemd160 == 1) */
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160 == 1)
        case rba_BCL_Cal_ID_HASH_ShaOne160:
        {
            diPrefix_pau8 = &_diPrefix_ShaOne160_au8[0];
            diPrefixLen_l = sizeof(_diPrefix_ShaOne160_au8);
            break;
        }
#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaOne160 == 1) */
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224 == 1)
        case rba_BCL_Cal_ID_HASH_ShaTwo224:
        {
            diPrefix_pau8 = &_diPrefix_ShaTwo224_au8[0];
            diPrefixLen_l = sizeof(_diPrefix_ShaTwo224_au8);
            break;
        }
#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaTwo224 == 1) */
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256 == 1)
        case rba_BCL_Cal_ID_HASH_ShaTwo256:
        {
            diPrefix_pau8 = &_diPrefix_ShaTwo256_au8[0];
            diPrefixLen_l = sizeof(_diPrefix_ShaTwo256_au8);
            break;
        }
#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaTwo256 == 1) */
        default:
        {
            diPrefixLen_l = 0U;
            diPrefix_pau8 = NULL_PTR;
            break;
        }
    }

    /* Got a valid hashId? */
    if (diPrefixLen_l > 0)
    {
        tLen_l = (diPrefixLen_l + hashLen_l);
        if (emLen_l >= (tLen_l + 11))
        {
            em_pau8[0] = 0;
            em_pau8[1] = 1;

            /* generate octed string PS consisting of emLen - tLen - 3 octets with
             * hexadecimal value 0xff
			 * Note: we start at offset_l = 2 => add this to -3
             */
            for (offset_l = 2U; offset_l < (emLen_l - tLen_l - 1U); offset_l++)
            {
                em_pau8[offset_l] = 0xFF;
            }

            /* octet after PS string is 0 */
            em_pau8[offset_l] = 0;
            offset_l++;

            /* add DigestInfo prefix */
            for (i = 0U; i < diPrefixLen_l; i++, offset_l++)
            {
                em_pau8[offset_l] = diPrefix_pau8[i];
            }

            /* append encoded hash value */
            for(i = 0U; i < hashLen_l; i++, offset_l++)
            {
                em_pau8[offset_l] = hash_pau8[i];
            }

            valid = TRUE;
        }
    }
    return valid;
}

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.6.0.0; 0     21.11.2014 BRH4ABT
 *   Adaptation to new rba_BCL for Cpl release AR40.6.0.0
 * 
 * AR40.4.1.0; 0     26.02.2014 ASS2FR
 *   CSCRM00602132: Development of Cal Interfaces for signature verification and
 *    generation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
