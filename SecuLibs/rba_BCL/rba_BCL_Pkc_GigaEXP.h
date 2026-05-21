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
 * $Name______:rba_BCL_Pkc_GigaEXP$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/















































































































/*!
 * \file
 * \brief Pseudo-abstraction layer for exponentiation using GIGA moduli.
 * 
 * \author Christoph Poepper, ESCRYPT GmbH
 *         <christoph.poepper@escrypt.com>
 *
 * Pseudo-abstraction layer for modular exponentiation using GIGA moduli.
 * I.e., an auto-generated wrapper around the modular exponentiation variant
 * selected by configuration.
 *
 * Currently, two exponentiations are provided through this wrapper, one for
 * public key and one for private key operations, whereby the private key
 * operation can be a non-CRT or a CRT function - depending on the
 * configuration.
 *
 * It is a pseudo-abstraction layer as no descriptors etc. are used and thus
 * configuration needs to be done at compile time.
 * The actual documentation can be seen in the included header file.
 *
 * Currently, the selected exponentiation variant for public key operations
 * is EXPv1101, whereby the selected variant for private key operation is
 * EXPv1101.
 */
#ifndef RBA_BCL_PKC_GIGAEXP_H
#define RBA_BCL_PKC_GIGAEXP_H

#include "rba_BCL_Pkc_GigaEXPv1101.h"
#include "rba_BCL_Pkc_GigaEXPv1101.h"


/************************************************************
 * C preprocessor definitions
 */

/* Private key RSA operation */

/*!
 * \brief Number of temporary MPI spaces needed for private key operation.
 *
 * This define shows the number of full-size GIGA MPIs needed for temporary
 * storage. Each space shall have at least #rba_BCL_PkC_Mpi_LIMBS_PER_GIGA limbs.
 */
#define rba_BCL_PkC_GigaEXP_PRIV_TMP_MPI_SPACES rba_BCL_PkC_GigaEXPv1101_TMP_MPI_SPACES

/*!
 * \brief Pseudo-context type for GigaEXP - private key operation.
 *
 * This context type encapsulates the state needed for all functions in the
 * selected exponentiation module for private key operation, including the
 * necessary MPI backing store for the modulus and constants computed based on
 * it.
 * However, storage for temporary MPIs is not included and needs to be passed
 * in via rba_BCL_PkC_GigaEXP_PrivInitPrepare().
 */
#define rba_BCL_PkC_GigaEXP_PrivCtx_st rba_BCL_PkC_GigaEXPv1101_Ctx_st


#if (rba_BCL_CONFIG_PkC_USE_GigaCrtEXP)
/* A CRT Function is selected */

/*!
 * \brief Initialise GigaEXP context - CRT private key operation.
 *
 * For the detailed documentation of the used function, refer to the according
 * header file.
 *
 * Initialise the GigaEXP context for use with the provided modulus.
 * This will involve computing constants needed for all
 * operations involving the modulus. After successful initialisation, the
 * resulting context may be used for rba_BCL_PkC_GigaEXP_CrtPrivPowPrepare().
 *
 * To actually compute the initialisation, call this function once, followed
 * by one or more calls rba_BCL_PkC_GigaEXP_CrtPrivInitRun().
 */
#define rba_BCL_PkC_GigaEXP_CrtPrivInitPrepare rba_BCL_PkC_GigaEXPv1101_InitPrepare

/*!
 * \brief Actually initialise GigaEXP context - CRT private key operation.
 *
 * For the detailed documentation of the used function, refer to the according
 * header file.
 *
 * Actually initialise context. After successfully calling
 * rba_BCL_PkC_GigaEXP_CrtPrivInitPrepare(), call this function one or more times until it
 * returns #rba_BCL_RET_OK.
 *
 * All calls to rba_BCL_PkC_GigaEXP_CrtPrivInitPrepare() and rba_BCL_PkC_GigaEXP_CrtPrivInitRun()
 * shall be provided consistent parameters.
 */
#define rba_BCL_PkC_GigaEXP_CrtPrivInitRun rba_BCL_PkC_GigaEXPv1101_InitRun

/*!
 * \brief Compute GIGA exponentiation - CRT private key operation.
 *
 * For the detailed documentation of the used function, refer to the according
 * header file.
 *
 * Compute the power of base to exponent, using the method selected upon
 * configuration. At the successful end of this routine, the resulting MPI
 * will hold the result of the computation base^exponent mod N,
 * where N is the modulus set in rba_BCL_PkC_GigaEXP_CrtPrivInitPrepare() and
 * rba_BCL_PkC_GigaEXP_CrtPrivInitRun().
 */
#define rba_BCL_PkC_GigaEXP_CrtPrivPowPrepare rba_BCL_PkC_GigaEXPv1101_PowPrepare

/*!
 * \brief Actually compute GIGA exponentiation - CRT private key operation.
 *
 * For the detailed documentation of the used function, refer to the according
 * header file.
 *
 * Actually compute the exponentiation. After successfully calling
 * rba_BCL_PkC_GigaEXP_CrtPrivPowPrepare(), call this function one or more times until it
 * returns #rba_BCL_RET_OK.
 *
 * All calls to rba_BCL_PkC_GigaEXP_CrtPrivPowPrepare() and rba_BCL_PkC_GigaEXP_CrtPrivPowRun()
 * shall be provided consistent parameters.
 */
#define rba_BCL_PkC_GigaEXP_CrtPrivPowRun rba_BCL_PkC_GigaEXPv1101_PowRun


#else
/* A non-CRT Function is selected */

/*!
 * \brief Initialise GigaEXP context - private key operation.
 *
 * For the detailed documentation of the used function, refer to the according
 * header file.
 *
 * Initialise the GigaEXP context for use with the provided modulus.
 * This will involve computing constants needed for all
 * operations involving the modulus. After successful initialisation, the
 * resulting context may be used for rba_BCL_PkC_GigaEXP_PrivPowPrepare().
 *
 * To actually compute the initialisation, call this function once, followed
 * by one or more calls rba_BCL_PkC_GigaEXP_PrivInitRun().
 */
#define rba_BCL_PkC_GigaEXP_PrivInitPrepare rba_BCL_PkC_GigaEXPv1101_InitPrepare

/*!
 * \brief Actually initialise GigaEXP context - private key operation.
 *
 * For the detailed documentation of the used function, refer to the according
 * header file.
 *
 * Actually initialise context. After successfully calling
 * rba_BCL_PkC_GigaEXP_PrivInitPrepare(), call this function one or more times until it
 * returns #rba_BCL_RET_OK.
 *
 * All calls to rba_BCL_PkC_GigaEXP_PrivInitPrepare() and rba_BCL_PkC_GigaEXP_PrivInitRun()
 * shall be provided consistent parameters.
 */
#define rba_BCL_PkC_GigaEXP_PrivInitRun rba_BCL_PkC_GigaEXPv1101_InitRun

/*!
 * \brief Compute GIGA exponentiation - private key operation.
 *
 * For the detailed documentation of the used function, refer to the according
 * header file.
 *
 * Compute the power of base to exponent, using the method selected upon
 * configuration. At the successful end of this routine, the resulting MPI
 * will hold the result of the computation base^exponent mod N,
 * where N is the modulus set in rba_BCL_PkC_GigaEXP_PrivInitPrepare() and
 * rba_BCL_PkC_GigaEXP_PrivInitRun().
 */
#define rba_BCL_PkC_GigaEXP_PrivPowPrepare rba_BCL_PkC_GigaEXPv1101_PowPrepare

/*!
 * \brief Actually compute GIGA exponentiation - private key operation.
 *
 * For the detailed documentation of the used function, refer to the according
 * header file.
 *
 * Actually compute the exponentiation. After successfully calling
 * rba_BCL_PkC_GigaEXP_PrivPowPrepare(), call this function one or more times until it
 * returns #rba_BCL_RET_OK.
 *
 * All calls to rba_BCL_PkC_GigaEXP_PrivPowPrepare() and rba_BCL_PkC_GigaEXP_PrivPowRun()
 * shall be provided consistent parameters.
 */
#define rba_BCL_PkC_GigaEXP_PrivPowRun rba_BCL_PkC_GigaEXPv1101_PowRun

#endif


/* Public key RSA oepration */

/*!
 * \brief Number of temporary MPI spaces needed for public key operation.
 *
 * This define shows the number of full-size GIGA MPIs needed for temporary
 * storage. Each space shall have at least #rba_BCL_PkC_Mpi_LIMBS_PER_GIGA limbs.
 */
#define rba_BCL_PkC_GigaEXP_PUB_TMP_MPI_SPACES rba_BCL_PkC_GigaEXPv1101_TMP_MPI_SPACES

/*!
 * \brief Pseudo-context type for GigaEXP - public key operation.
 *
 * This context type encapsulates the state needed for all functions in the
 * selected exponentiation module for public key operation, including the
 * necessary MPI backing store for the modulus and constants computed based on
 * it.
 * However, storage for temporary MPIs is not included and needs to be passed
 * in via rba_BCL_PkC_GigaEXP_PubInitPrepare().
 */
#define rba_BCL_PkC_GigaEXP_PubCtx_st rba_BCL_PkC_GigaEXPv1101_Ctx_st

/*!
 * \brief Initialise GigaEXP context - public key operation.
 *
 * For the detailed documentation of the used function, refer to the according
 * header file.
 *
 * Initialise the GigaEXP context for use with the provided modulus.
 * This will involve computing constants needed for all
 * operations involving the modulus. After successful initialisation, the
 * resulting context may be used for rba_BCL_PkC_GigaEXP_PubPowPrepare().
 *
 * To actually compute the initialisation, call this function once, followed
 * by one or more calls rba_BCL_PkC_GigaEXP_PubInitRun().
 */
#define rba_BCL_PkC_GigaEXP_PubInitPrepare rba_BCL_PkC_GigaEXPv1101_InitPrepare

/*!
 * \brief Actually initialise GigaEXP context - public key operation.
 *
 * For the detailed documentation of the used function, refer to the according
 * header file.
 *
 * Actually initialise context. After successfully calling
 * rba_BCL_PkC_GigaEXP_PubInitPrepare(), call this function one or more times until it
 * returns #rba_BCL_RET_OK.
 *
 * All calls to rba_BCL_PkC_GigaEXP_PubInitPrepare() and rba_BCL_PkC_GigaEXP_PubInitRun()
 * shall be provided consistent parameters.
 */
#define rba_BCL_PkC_GigaEXP_PubInitRun rba_BCL_PkC_GigaEXPv1101_InitRun

/*!
 * \brief Compute GIGA exponentiation - public key operation.
 *
 * For the detailed documentation of the used function, refer to the according
 * header file.
 *
 * Compute the power of base to exponent, using the method selected upon
 * configuration. At the successful end of this routine, the resulting MPI
 * will hold the result of the computation base^exponent mod N,
 * where N is the modulus set in rba_BCL_PkC_GigaEXP_PubInitPrepare() and
 * rba_BCL_PkC_GigaEXP_PubInitRun().
 */
#define rba_BCL_PkC_GigaEXP_PubPowPrepare rba_BCL_PkC_GigaEXPv1101_PowPrepare

/*!
 * \brief Actually compute GIGA exponentiation - public key operation.
 *
 * For the detailed documentation of the used function, refer to the according
 * header file.
 *
 * Actually compute the exponentiation. After successfully calling
 * rba_BCL_PkC_GigaEXP_PubPowPrepare(), call this function one or more times until it
 * returns #rba_BCL_RET_OK.
 *
 * All calls to rba_BCL_PkC_GigaEXP_PubPowPrepare() and rba_BCL_PkC_GigaEXP_PubPowRun()
 * shall be provided consistent parameters.
 */
#define rba_BCL_PkC_GigaEXP_PubPowRun rba_BCL_PkC_GigaEXPv1101_PowRun

/************************************************************
 * Type definitions
 */

/************************************************************
 * Public declarations
 */



#endif /* RBA_BCL_PKC_GIGAEXP_H */

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.6.0.0; 0     19.11.2014 BRH4ABT
 *   File updated to BCL v 2.7.0:
 *   Update for Release AR40.6.0.0 of COMP: rba_BCL
 * 
 * AR40.4.2.0; 0     31.03.2014 SSL2ABT
 *   BCL release v2.6.0
 * 
 * AR40.4.1.0; 0     10.03.2014 SSL2ABT
 *   BCL update v2.6.0 pre-release r105
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/