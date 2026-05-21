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
 * $Namespace_:\Comp\Cal$
 * $Class_____:H$
 * $Name______:Cal_Types$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


#ifndef CAL_TYPES_H
#define CAL_TYPES_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
/*
* individual include of rba_BCL_Hash_calhash.h
* to get the make the size information of rba_BCL_Hash_Cal_Ctx_ut accessible
*/
#include "rba_BCL_Hash_calhash.h"

/*
 * to make the size information of rba_BCL_Nae_Cal_Ctx_ut accessible
*/
#include "rba_BCL_Nae_calnae.h"

/*
* individual include of rba_BCL_Mac_calmac.h
* to get the make the size information of rba_BCL_Mac_Cal_Ctx_ut accessible
*/
#include "rba_BCL_Mac_calmac.h"

/*
* individual include of rba_BCL_Sig_calsig.h
* to get the make the size information of rba_BCL_Sig_Cal_VerifyCtx_ut accessible
*/
#include "rba_BCL_Sig_calsig.h"
#include "Cpl_Signature_Prv.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

/*
 * Note: preprocessor constants/functions defined by the SecuLibs team are defined explicitly to
 * show the units, either with:
 * 1. _CTXLEN as postfix for lengths in multiples of sizeof(Cal_AlignType), or
 * 2. _LEN_IN_<unit> as postfix for constants using another unit.
 *
 * However, constants defined in Autosar end ambiguously in _SIZE, so the units
 * should be checked when referencing in code
 */
#define CTX_ALIGNSIZE       sizeof(Cal_AlignType)
#define MAX_CTX_ALIGN_ERROR ((CTX_ALIGNSIZE) - 1)

/* calculate the aligned context buffer size based on length in bytes */
#define CALC_BYTELEN_TO_ALIGNED_CTXLEN(TARGET_SIZE_IN_BYTES)        \
    (((TARGET_SIZE_IN_BYTES) + (MAX_CTX_ALIGN_ERROR)) /  (CTX_ALIGNSIZE))
/* calculate the aligned context buffer size based on the type to be stored */
#define CALC_TYPE_TO_ALIGNED_CTXLEN(TARGET_TYPE) CALC_BYTELEN_TO_ALIGNED_CTXLEN(sizeof(TARGET_TYPE))

/* Explanation of the Context Buffer definitions.
 * ==============================================
 * The context buffer cannot be defined with fixed types because of Autosar rules. The complete
 * context buffer type definition provided by Cal_Cpl_rba_BCL to external modules must contain the
 * following parts:
 *
 * +-----------+--------------+-----------------+
 * |   Status  | BCL context  | Additional Info |
 * +-+---------+-+------------+-+---------------+
 *   |           |              |
 *   |           |              +--Info specific to an operation that must be stored between calls
 *   |           |                     e.g. remainder/position information for symmetric cipher algorithms
 *   |           |
 *   |           +--The context buffer used internally in the rba_BCL primitive functions e.g. rba_BCL_Hash_Cal_Ctx_ut
 *   |              Note: the size may include padding due to alignment restrictions so CALC_TYPE_TO_ALIGNED_CTXLEN is used
 *   |
 *   +--Status is the current status of the operation e.g. CAL_SERVICE_ACTIVE
 *
 */

/* The status is the same size for all operations */
#define STATUS_CTXLEN CALC_TYPE_TO_ALIGNED_CTXLEN(Cal_Service_Status)
/* The start position of the BCL context buffer within the Cal context buffer */
#define CAL_STATUS_POS 0
#define BCLCTX_POS     (CAL_STATUS_POS) + (STATUS_CTXLEN)

/* =============================================== */
/* definitions for Symmetric Encryption algorithms */
/* =============================================== */
/* The Additional info should contain enough space to hold the max. possible remaining size */
#define SYM_BLK_LEN_IN_BYTES 16
#define SYM_MAXJUNK_CTXLEN   (((SYM_BLK_LEN_IN_BYTES) + (MAX_CTX_ALIGN_ERROR)) / (CTX_ALIGNSIZE))

/* The size (as a multiple of Cal_AlignType) of the storage area for position in symmetric cipher
 * calls. The type is not specific; the source code uses uint32 in calling functions so it is
 * specified here also as uint32
 */
#define SYM_POS_CTXLEN CALC_TYPE_TO_ALIGNED_CTXLEN(uint32)

/* The additional info for the symmetric cipher calls contains all of the above parts */
#define SYM_ADDINFO_CTXLEN (SYM_POS_CTXLEN + SYM_MAXJUNK_CTXLEN)

/* ===================================================== */
/* definitions for Symmetric Block Encryption algorithms */
/* ===================================================== */
/* no additional info necessary */
#define SYMBLOCK_ADDINFO_CTXLEN 0

/* =============================== */
/* definitions for Hash algorithms */
/* =============================== */
/* no additional info necessary */
#define HASH_ADDINFO_CTXLEN 0

/* ==================== */
/* definitions for CMAC */
/* ==================== */
#define CMAC_BLK_LEN_IN_BYTES 16
#define CMAC_MAXJUNK_CTXLEN   (((CMAC_BLK_LEN_IN_BYTES) + (MAX_CTX_ALIGN_ERROR)) / (CTX_ALIGNSIZE))
#define CMAC_POS_CTXLEN CALC_TYPE_TO_ALIGNED_CTXLEN(uint32)
#define CMAC_ADDINFO_CTXLEN (CMAC_POS_CTXLEN + CMAC_MAXJUNK_CTXLEN) 

/* =================================== */
/* definitions for Signature Interface */
/* =================================== */
/* no additional info necessary for signature generation */
#define CAL_SIGNATUREGEN_ADDINFO_CTXLEN 0

/* additional info for signature verification: */
/* storage for public key and hash value       */
#define CAL_SIGNATUREVRFY_ADDINFO_CTXLEN CALC_TYPE_TO_ALIGNED_CTXLEN(Sig_Cal_privVerifyCtx_st)
#define CAL_POS_PRIV_CTX ((CAL_SIGNATUREVERIFY_CONTEXT_BUFFER_SIZE) - (CAL_SIGNATUREVRFY_ADDINFO_CTXLEN))


/* ============================== */
/* constants specified in Autosar */
/* ============================== */
/* SecuLibs_Todo */
/* The definition for CAL_SYM_KEY_MAX_SIZE should be generated. Currently only AES128 is provided
 * for the symmetric (block) cipher. Autosar defines this size to be in units of Cal_AlignType not
 * bytes as defined in previous source versions
 */
#define CAL_SYM_KEY_MAX_SIZE CALC_BYTELEN_TO_ALIGNED_CTXLEN((rba_BCL_Blkc_Aes128v21_KEY_LEN))

/* definition of maximum key size for signature generation and verification:
 * size of public key is max. modulus length + max. length of public/private exponent +
 *   4 length bytes (for modulus and exponent length) + 1 byte for type of key
 */
#define CAL_ASYM_PUB_KEY_MAX_SIZE CALC_BYTELEN_TO_ALIGNED_CTXLEN(rba_BCL_PkC_Mpi_GIGA_MODULUS_LEN + rba_BCL_PkC_Rsa_MAX_PUBEXP_LEN + 5)
#define CAL_ASYM_PRIV_KEY_MAX_SIZE CALC_BYTELEN_TO_ALIGNED_CTXLEN(rba_BCL_PkC_Mpi_GIGA_MODULUS_LEN + rba_BCL_PkC_Mpi_GIGA_MODULUS_LEN + 5)

/* Context buffer "sizes" are defined in Autosar to be the defined in multiples of sizeof(Cal_AlignType) */
#define CAL_HASH_CONTEXT_BUFFER_SIZE                  (STATUS_CTXLEN + CALC_TYPE_TO_ALIGNED_CTXLEN(rba_BCL_Hash_Cal_Ctx_ut)         + HASH_ADDINFO_CTXLEN)
#define CAL_SYMENCRYPT_CONTEXT_BUFFER_SIZE            (STATUS_CTXLEN + CALC_TYPE_TO_ALIGNED_CTXLEN(rba_BCL_Nae_Cal_Ctx_ut)          + SYM_ADDINFO_CTXLEN)
#define CAL_SYMDECRYPT_CONTEXT_BUFFER_SIZE            (STATUS_CTXLEN + CALC_TYPE_TO_ALIGNED_CTXLEN(rba_BCL_Nae_Cal_Ctx_ut)          + SYM_ADDINFO_CTXLEN)
#define CAL_SYMBLOCKENCRYPT_CONTEXT_BUFFER_SIZE       (STATUS_CTXLEN + CALC_TYPE_TO_ALIGNED_CTXLEN(rba_BCL_Blkc_Aes128v21_Ctx_st)   + SYMBLOCK_ADDINFO_CTXLEN)
#define CAL_SYMBLOCKDECRYPT_CONTEXT_BUFFER_SIZE       (STATUS_CTXLEN + CALC_TYPE_TO_ALIGNED_CTXLEN(rba_BCL_Blkc_Aes128v21_Ctx_st)   + SYMBLOCK_ADDINFO_CTXLEN)
#define CAL_MACGENERATE_CONTEXT_BUFFER_SIZE           (STATUS_CTXLEN + CALC_TYPE_TO_ALIGNED_CTXLEN(rba_BCL_Mac_Cal_Ctx_ut)          + CMAC_ADDINFO_CTXLEN)
#define CAL_MACVERIFY_CONTEXT_BUFFER_SIZE             (STATUS_CTXLEN + CALC_TYPE_TO_ALIGNED_CTXLEN(rba_BCL_Mac_Cal_Ctx_ut)          + CMAC_ADDINFO_CTXLEN)
#define CAL_SIGNATUREVERIFY_CONTEXT_BUFFER_SIZE       (STATUS_CTXLEN + CALC_TYPE_TO_ALIGNED_CTXLEN(rba_BCL_Sig_Cal_VerifyCtx_ut)    + CAL_SIGNATUREVRFY_ADDINFO_CTXLEN)
#define CAL_SIGNATUREGENERATE_CONTEXT_BUFFER_SIZE     (STATUS_CTXLEN + CALC_TYPE_TO_ALIGNED_CTXLEN(Sig_Cal_GenerateCtx_ut)  + CAL_SIGNATUREGEN_ADDINFO_CTXLEN)


/* ========================================= */
/* constants related to Autosar buffer-sizes */
/* ========================================= */
/* The remainder size is used to indicate the start of the additional info in the SYM buffers*/
#define SYM_REMAINDER_L        ((CAL_SYMENCRYPT_CONTEXT_BUFFER_SIZE) - (SYM_ADDINFO_CTXLEN))
#define CMAC_REMAINDER_L        ((CAL_MACGENERATE_CONTEXT_BUFFER_SIZE) - (CMAC_ADDINFO_CTXLEN))

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/
/* Data types for service context */
typedef uint32                 CalMaxAlignScalarType;
typedef CalMaxAlignScalarType  Cal_AlignType;

/*  Cal_ReturnType spread information about constraints */
typedef enum
{
    /* No error, success */
    CAL_E_OK                  = 0x0,

    /* Unspecific error occurs */
    CAL_E_NOT_OK              = 0x1,

    /* Insufficient buffer size */
    CAL_E_SMALL_BUFFER        = 0x3,

    /* For Random Number Generators Only: Entropy Exhaustion */
    CAL_E_ENTROPY_EXHAUSTION  = 0x4

} Cal_ReturnType;

/*  Cal_VerifyResultType spreads information about validity of result*/
typedef enum
{
    /* Calculation is without error */
    CAL_E_VER_OK          = 0x0,

    /* Error occurs during calculation */
    CAL_E_VER_NOT_OK      = 0x1

} Cal_VerifyResultType;


typedef enum
{
    CAL_SERVICE_IDLE   =  0,
    CAL_SERVICE_ACTIVE,
    CAL_SERVICE_AGAIN

} Cal_Service_Status;


typedef uint16                 Cal_ConfigIdType;

/* ========================================
 * Autosar Key Type definitions
 * ========================================
*/
typedef struct
{
    uint32         length;
    Cal_AlignType  data[CAL_SYM_KEY_MAX_SIZE];
} Cal_SymKeyType;

typedef struct
{
    uint32         length;
    Cal_AlignType  data[CAL_ASYM_PUB_KEY_MAX_SIZE];
} Cal_AsymPublicKeyType;

typedef struct
{
    uint32         length;
    Cal_AlignType  data[CAL_ASYM_PRIV_KEY_MAX_SIZE];
} Cal_AsymPrivateKeyType;

/* ========================================
 * Autosar Context Buffer Type definitions
 * ========================================
 * The following buffers cannot be specified with a fixed structure type because of restrictions in
 * Autosar. Please refer to the comments in the #define section for details.
 */

/* Hash buffer types */
typedef Cal_AlignType Cal_HashCtxBufType[CAL_HASH_CONTEXT_BUFFER_SIZE];

/* Symmetrical Cipher buffer types */
typedef Cal_AlignType Cal_SymEncryptCtxBufType[CAL_SYMENCRYPT_CONTEXT_BUFFER_SIZE];
typedef Cal_AlignType Cal_SymDecryptCtxBufType[CAL_SYMDECRYPT_CONTEXT_BUFFER_SIZE];

/* Symmetrical Block Cipher buffer types */
typedef Cal_AlignType Cal_SymBlockEncryptCtxBufType[CAL_SYMBLOCKENCRYPT_CONTEXT_BUFFER_SIZE];
typedef Cal_AlignType Cal_SymBlockDecryptCtxBufType[CAL_SYMBLOCKDECRYPT_CONTEXT_BUFFER_SIZE];

/* CMAC context buffer types */
typedef Cal_AlignType Cal_MacGenerateCtxBufType[CAL_MACGENERATE_CONTEXT_BUFFER_SIZE];
typedef Cal_AlignType Cal_MacVerifyCtxBufType[CAL_MACVERIFY_CONTEXT_BUFFER_SIZE];

/* signature context buffer types */
typedef Cal_AlignType Cal_SignatureVerifyCtxBufType[CAL_SIGNATUREVERIFY_CONTEXT_BUFFER_SIZE];
typedef Cal_AlignType Cal_SignatureGenerateCtxBufType[CAL_SIGNATUREGENERATE_CONTEXT_BUFFER_SIZE];

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/


/* CAL_TYPES_H */
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.6.0.0; 0     21.11.2014 BRH4ABT
 *   Adaptation to new rba_BCL.
 *   Cal release AR40.6.0.0.
 * 
 * AR40.5.1.0; 1     08.10.2014 BRH4ABT
 *   Change Enum Cal_VerifyResultType:
 *   CAL_E_VER_NOT_OK   = 0x0,
 *   CAL_E_VER_OK             = 0x1
 *   
 *   to:
 *   
 *   CAL_E_VER_OK             = 0x0,
 *   CAL_E_VER_NOT_OK    = 0x1
 *   
 *   Reason: Change in AUTOSAR
 * 
 * AR40.5.1.0; 0     27.05.2014 SW84FE
 *   Prototype i mplemantation for buffered CMAC
 * 
 * AR40.4.1.0; 2     11.03.2014 ASS2FR
 *   fix after rba_BCL update
 * 
 * AR40.4.1.0; 1     28.02.2014 SSL2ABT
 *   Fixes after review
 * 
 * AR40.4.1.0; 0     26.02.2014 ASS2FR
 *   CSCRM00602132: Development of Cal Interfaces for signature verification and
 *    generation
 * 
 * AR40.4.0.0; 2     09.01.2014 WWA2ABT
 *   Correction for CALC macro based on test-results
 * 
 * AR40.4.0.0; 1     11.12.2013 BRH4ABT
 *   CSCRM00482668: Review findings for CMAC
 * 
 * AR40.4.0.0; 0     06.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * AR40.3.1.0; 1     23.09.2013 WWA2ABT
 *   Changed references from CalMaxAlignScalarType to Cal_AlignType
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Cal_Types$
 **********************************************************************************************************************
</BASDKey>*/
