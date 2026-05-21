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
 * $Class_____:H$
 * $Name______:Cpl_Signature_Prv$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef CPL_SIGNATURE_PRV_H
#define CPL_SIGNATURE_PRV_H

/**
 * \rba_comp SecuLibs
 * \defgroup CPL Cryptographic Primitive Library
 * \ingroup SecuLibs
 * @{
 */
 
/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_BCL_Hash_calhash.h"
/* include type PkC_Cal_PrivKey_ut */
#include "rba_BCL_Pkc_calpkc_Priv.h"    
/* include type PkC_Cal_PubKey_ut */
#include "rba_BCL_Pkc_calpkc_Pub.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/
#if (rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00 == 1)

#define rba_BCL_SIG_PKCS1_CPL_FINISHED      0x0A
#define rba_BCL_SIG_PKCS1_CPL_AGAIN         0xA0

#define rba_BCL_SIG_PKCS1_STATE_START       0xF0
#define rba_BCL_SIG_PKCS1_STATE_EMSA        0xE1
#define rba_BCL_SIG_PKCS1_STATE_RSA         0xC2
#define rba_BCL_SIG_PKCS1_STATE_FINISH      0xB3
#define rba_BCL_SIG_PKCS1_STATE_FAIL        0x0F

#define rba_BCL_SIG_PKCS1_STATE_FACTORY     0xED
#define rba_BCL_SIG_PKCS1_STATE_VERIFYPREP  0xC3
#define rba_BCL_SIG_PKCS1_STATE_VERIFYRUN   0xF3


/**
 * \brief Context type for the RSASSA-PKCS1-v1_5 signature generation service
 *
 * This context type encapsulates the necessary state for the RSASSA-PKCS1-v1_5
 * signature generation service.
 */
typedef struct
{
    const rba_BCL_Cal_Descr_st  genDescr_s;             /*!< Generic descriptor */

    /* Persistent after state INIT_DONE */
    rba_BCL_PkC_Cal_PrivKey_ut privKey_u;               /*!< RSA private key */
    rba_BCL_PkC_Rsa_Sp1Ctx_st sp1Ctx_s;                 /*!< RSA SP1 context */

    /* Temporary buffers, non-persistent between calls */
    union {
        /*! Temp. storage for signature as MPI, reused to store EM as MPI */
        rba_BCL_PkC_Mpi_Limb_t sigOrEm_aL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA];
    } tmp0_u;
    union {
        /*! Temp. buffer used between SP1 calls */
        rba_BCL_PkC_Mpi_Limb_t sp1Tmp_aL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * rba_BCL_PkC_Rsa_SP1_TMP_MPI_SPACES];
        /*! Temp. buffer to hold EM as uint8 array */
        uint8 em_au8[rba_BCL_PkC_Mpi_GIGA_LEN];
    } tmp1_u;

    /* Persistent in any state */
    uint16 emLen_u16;                   /*!< Length of encoded message */
    uint8 state_u8;                     /*!< State of signature generation */

} Sig_Pkcs1v1d5Calv00_GenerateCtx_st;

#endif /* (rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00 == 1) */

/**
 * \brief CAL SIG: context type for the signature generation service
 *
 * This union encapsulates all information necessary to use CAL
 * for digital signature generation, including the internal
 * state of all configured signature schemes to ensure that
 * the memory reserved is big enough to host the context
 * of any configured scheme.
 *
 * If CAL for digital signatures is enabled by configuration,
 * all low-level context types are required to be compatible,
 * i.e., it shall be valid to cast any context into a
 * generic descriptor \a rba_BCL_Cal_Descr_st.
 */
typedef union
{
    const rba_BCL_Cal_Descr_st  genDescr_s;         /*!< Generic descriptor */

    /* Not supported currently
#if (rba_BCL_CONFIG_Sig_WITH_PssMgf1Calv00 == 1)
    Sig_PssMgf1Calv00_GenerateCtx_st  ctx_PssMgf1Calv00_s;
#endif
    */
    
#if (rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00 == 1)
    Sig_Pkcs1v1d5Calv00_GenerateCtx_st  ctx_Pkcs1v1d5Calv00_s;
#endif

} Sig_Cal_GenerateCtx_ut;

/** 
 * private context for signature verification 
 */
typedef struct
{
    uint8 state_u8;
    uint8 hash_pau8 [rba_BCL_Hash_Cal_MAX_DIGEST_LEN];
    uint8 hash_length_u8;
    rba_BCL_PkC_Cal_PubKey_ut pubKey_u;
} Sig_Cal_privVerifyCtx_st;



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

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */
extern boolean Sig_EmsaPkcs1v1d5Encode(
        rba_BCL_Cal_Id_t hashId,
        size_t hashLen_l,
        const uint8 hash_pau8[],
        size_t emLen_l,
        uint8 em_pau8[]);


/* CPL_SIGNATURE_PRV_H */
#endif

/**
 * @}
*/

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.6.0.0; 0     21.11.2014 BRH4ABT
 *   Adaptation to new rba_BCL for Cpl release AR40.6.0.0
 * 
 * AR40.4.1.0; 1     28.02.2014 SSL2ABT
 *   Fixes after review
 * 
 * AR40.4.1.0; 0     26.02.2014 ASS2FR
 *   CSCRM00602132: Development of Cal Interfaces for signature verification and
 *    generation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
