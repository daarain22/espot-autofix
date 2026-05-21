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
 * $Name______:Cpl_Types$
 * $Variant___:AR40.6.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef CPL_TYPES_H
#define CPL_TYPES_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

/* Warning "unused parameter",
 * systematically produced as the abstract interfaces (if) have more parameters than the specific ones */
#define CPL_PARAM_UNUSED(param)          (void)(param)

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/
typedef struct
{
                     /* Id */
    rba_BCL_Cal_Id_t         rba_BCL_HashId;

					 /*  digest length */
	const size_t     rba_BCL_HashDigestLen;


					 /*  block length */
	const size_t     rba_BCL_HashBlockLen;

} Cpl_HashConfigType;

typedef struct
{
                        /* rba_BCL identifier for crypto primitive */
    rba_BCL_Cal_Id_t    rba_BCL_SymBlockId;

                        /* key length */
    const size_t        rba_BCL_SymKey_l;

                        /*input block length for sym  */
    const size_t        rba_BCL_SymBlock_l;

} Cpl_SymBlockConfigType;

typedef struct
{
                                        /* rba_BCL identifier for
                                           crypto primitive ^
                                           mode ^ padding*/
    rba_BCL_Cal_Id_t    rba_BCL_SymId;

                        /* key length */
    const size_t        rba_BCL_SymKey_l;

                        /*input block length for sym  */
    const size_t        rba_BCL_SymBlock_l;


} Cpl_SymConfigType;

typedef struct
{
                        /* rba_BCL identifier for the CMAC type */
    rba_BCL_Cal_Id_t    rba_BCL_MacId;

                        /* Total Message length */
    const size_t        rba_BCL_MacBlock_l;


} Cpl_MacConfigType;

typedef struct
{
                        /* rba_BCL identifier for the signature type */
    rba_BCL_Cal_Id_t    rba_BCL_SignatureId;

                        /* digest length */
    const size_t        rba_BCL_HashDigestLen;

                        /* position of private context */
    const uint32        posPrivCtx;

} Cpl_SignatureConfigType;


typedef enum
{
    /* valid configurations */
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v21 == 1)
    RBA_BCL_SHA1_160_V21,
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v21 == 1)
	RBA_BCL_SHA2_256_V21,
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160v20 == 1)
	RBA_BCL_RIPEMD_160_V20,
#endif

	/* number of valid configurations */
	CPL_HASH_CONFIGS
}Cpl_Hash_Configs;


typedef enum
{
    RBA_BCL_AES128_V21   = (Cal_ConfigIdType) 0,

	/* number of valid configurations */
    CPL_SYMBLOCK_CONFIGS
}Cpl_SymBlock_Configs;


typedef enum
{
    RBA_BCL_AES128_ECB_ZERO_V21   = (Cal_ConfigIdType) 0,
    RBA_BCL_AES128_CBC_PKCS7_V21,

	/* number of valid configurations */
    CPL_SYM_CONFIGS
}Cpl_Sym_Configs;

typedef enum
{
    RBA_BCL_CMAC_CAL_V00   = (Cal_ConfigIdType) 0,

	/* number of valid configurations */
    CPL_MAC_CONFIGS
}Cpl_Mac_Configs;

typedef enum
{
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v21 == 1)
    RBA_BCL_RSASSA_PKCS1_V15_SHA1_160,
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v21 == 1)
    RBA_BCL_RSASSA_PKCS1_V15_SHA2_256,
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160v20 == 1)
    RBA_BCL_RSASSA_PKCS1_V15_RIPEMD_160,
#endif

    /* number of valid configurations */
    CPL_SIGNATURE_CONFIGS
}Cpl_Signature_Configs;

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

    /*
     **********************************************************************************************************************

    Prototypes for global Bcl to Cal conversion routines
    These routines are for exclusive use of Cpl or Cal routines (Private interfaces)
    The interfaces of these routines should not be exported!

     **********************************************************************************************************************
     */

LOCAL_INLINE Cal_ReturnType rba_BCL_Ret_2_Cal_ReturnType_Prv(rba_BCL_Ret_t rba_BCL_Return_Value);

/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
*/

/**
 ***********************************************************************************************************************
 * \brief  Maps the return Value of the Bcl to the Return Value of the abstract Interface Cal
 *         Error message: "CAL_E_ENTROPY_EXHAUSTION is not supported"
 *
 * Restrictions:
 *  - Bcl_Ret_t does not include a value for entropy exhaustion
 *  - Thus detection of entropy exhaustion is not supported
 *  - Entropy exhaustion is exclusively used for Random Number Generators
 *
 * Dependencies:
 *
 * Resources:
 *
 * \param   rba_BCL_Return_Value   return value to map
 * \return  return value of type \a Cal_ReturnType
 ***********************************************************************************************************************
*/
LOCAL_INLINE Cal_ReturnType rba_BCL_Ret_2_Cal_ReturnType_Prv(rba_BCL_Ret_t rba_BCL_Return_Value)
{
    Cal_ReturnType returnType;


    switch(rba_BCL_Return_Value)
    {
        case rba_BCL_RET_OK:     /* fall through to next case */
        case rba_BCL_RET_AGAIN:
        {
            returnType = CAL_E_OK;
            break;
        }
        case rba_BCL_ERR_BUFSIZE:
        {
            /* Insufficient buffer size */
            returnType = CAL_E_SMALL_BUFFER;
            break;
        }
        default:
        {
            /* Unspecific error occurs */
            returnType = CAL_E_NOT_OK;
            break;
        }
    }

    return (returnType);
}

/* CPL_TYPES_H */
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.6.0.0; 1     27.04.2015 BRH4ABT
 *   Hex neutral SRC change:
 *   Variable name in prototype changed:
 *   BCL_Return_Value ->
 *   rba_BCL_Return_Value
 * 
 * AR40.6.0.0; 0     21.11.2014 BRH4ABT
 *   Adaptation to new rba_BCL for Cpl release AR40.6.0.0
 * 
 * AR40.5.1.0; 1     06.06.2014 SW84FE
 *   correction for compilation ability
 * 
 * AR40.5.1.0; 0     27.05.2014 SW84FE
 *   Prototype implemantation for buffered CMAC
 * 
 * AR40.4.2.0; 0     31.03.2014 SSL2ABT
 *   CSCRM00645154: RSASSA-PKCS1-v1_5 als Project Provision fuer Projekt 
 *   Parkpilot GM O1SL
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
 * AR40.3.1.0; 0     08.08.2013 BRH4ABT
 *   Added specific MemMaps.
 *   Changed Header-Structure like it is required.
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Cpl_Types$
 **********************************************************************************************************************
</BASDKey>*/
