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
 * $Class_____:C$
 * $Name______:rba_BCL_Hash_Ripemd160v20$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

























































































































/****************************************************************
 * $Id: 839065ae2f95117ffa33c2af04e9dd022ade0f82 $
 * This file is auto-generated. DO NOT EDIT!
 */
/*!
 * \file
 * \brief RIPEMD-160 hash function, variant 20.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *	   <robert.szerwinski@de.bosch.com>
 *
 * RIPEMD-160 implementation with 160 bit digest length,
 * as specified in corrected version of the paper
 * "RIPEMD-160: A Strenghened Version of RIPEMD"
 * by Dobbertin, Bosselaers and Preneel at FSE 1996 (LNCS 1039).
 * Furthermore, RIPEMD-160 is contained in ISO 10113-3.
 *
 * This variant is optimised for code segment usage.
 */












































#include "rba_BCL_Hash_Ripemd160v20.h"
#include "rba_BCL_Hash_B512L64.h"
#include "rba_BCL_Core_au8lib.h"
#include "rba_BCL_Core_au32lib.h"


/************************************************************
 * Private type definitions
 */


/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Private declarations
 */

#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  
  
/*!
 * \brief Ripemd160v20: Compress input into state.
 * 	\param[in,out] ctx_ps		Pointer to context.
 * 	\param[in] input_pau32		Block to compress.
 *
 * Internal Ripemd160v20 compression function, processing
 * the block at \a input_pau32 and mixing it into the
 * hash state contained at the context at \a ctx_ps.
 * The input shall be in big endian byte order.
 *
 * \a input_pau32 may be an alias to &ctx_ps->msgBuf_au32[0].
 */
static
void rba_BCL_Hash_Ripemd160v20_Compress(
		rba_BCL_Hash_Ripemd160v20_Ctx_st *ctx_ps,
		const uint32 input_pau32[rba_BCL_Hash_Ripemd160v20_BLOCK_LEN /4U] );

#define rba_BCL_Hash_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

#define rba_BCL_Hash_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"   		
		
/*!
 * \brief Internal B512L64 descriptor for Ripemd160v20.
 *
 * This struct encapsulates all information needed
 * to call the generic B512L64 functions to be used
 * by Ripemd160v20.
 */
static const
rba_BCL_Hash_B512L64_Descr_st rba_BCL_Hash_Ripemd160v20_descrB512L64_s;

#define rba_BCL_Hash_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"  

/************************************************************
 * Public implementation
 */
 
#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"   

void rba_BCL_Hash_Ripemd160v20_Update(
	/*@unique@*/ rba_BCL_Hash_Ripemd160v20_Ctx_st *ctx_ps,
	const size_t inputLen_l,
	const uint8 input_pau8[] )
{
	rba_BCL_Hash_B512L64_Update(
				/* MISRA RULE 11.4 VIOLATION: cast necessary for B512L64 abstraction */
				(rba_BCL_Hash_B512L64_AbstractCtx_st *)ctx_ps,
				inputLen_l,
				input_pau8,
				&rba_BCL_Hash_Ripemd160v20_descrB512L64_s );
}

rba_BCL_Ret_t rba_BCL_Hash_Ripemd160v20_Finish(
		/*@unique@*/ rba_BCL_Hash_Ripemd160v20_Ctx_st *ctx_ps,
		const size_t digestLen_l,
		/*@out@*/ uint8 digest_pau8[] )
{
	return rba_BCL_Hash_B512L64_Finish(
				/* MISRA RULE 11.4 VIOLATION: cast necessary for B512L64 abstraction */
				(rba_BCL_Hash_B512L64_AbstractCtx_st *)ctx_ps,
				digestLen_l,
				digest_pau8,
				&rba_BCL_Hash_Ripemd160v20_descrB512L64_s,
				&ctx_ps->state_au32[0] );
}

#define rba_BCL_Hash_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"   

#define rba_BCL_Hash_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"   

#if (rba_BCL_CONFIG_Hash_WITH_CAL == 1)

const
rba_BCL_Hash_Cal_Descr_st rba_BCL_Hash_Ripemd160v20_calDescr_s =
{
	rba_BCL_Cal_MAKE_CAL_DESCR_S( (uint8)0x20U, sizeof(rba_BCL_Hash_Ripemd160v20_Ctx_st), "Ripemd160[20]" ),
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Hash_Cal_Start_pft)&rba_BCL_Hash_Ripemd160v20_Start,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Hash_Cal_Finish_pft)&rba_BCL_Hash_Ripemd160v20_Finish,
	&rba_BCL_Hash_Ripemd160v20_descrB512L64_s
};

#endif /* (rba_BCL_CONFIG_Hash_WITH_CAL == 1) */


/************************************************************
 * Private implementation
 */

static const
rba_BCL_Hash_B512L64_Descr_st rba_BCL_Hash_Ripemd160v20_descrB512L64_s =
{
	/* MISRA RULE 11.1 VIOLATION: cast necessary for B512L64 abstraction */
	(rba_BCL_Hash_B512L64_Compress_pft)&rba_BCL_Hash_Ripemd160v20_Compress,

	TRUE,

	(uint8)rba_BCL_Hash_Ripemd160v20_DIGEST_LEN,
	(uint8)rba_BCL_Hash_Ripemd160v20_STATE_LEN
};

#define rba_BCL_Hash_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"  



/************************************************************
 * C preprocessor definitions
 */

/* short cut to BCL rotation function */
#define ROTL(x_u32,n)	rba_BCL_Core_BitOps_Rol((x_u32),(n))


/* RIPEMD-1xx round functions */
#define F00(x_u32,y_u32,z_u32)	((x_u32) ^ (y_u32) ^ (z_u32))
#define F16(x_u32,y_u32,z_u32)	(((x_u32) & (y_u32)) | (~(x_u32) & (z_u32)))
#define F32(x_u32,y_u32,z_u32)	(((x_u32) | ~(y_u32)) ^ (z_u32))
#define F48(x_u32,y_u32,z_u32)	(((x_u32) & (z_u32)) | ((y_u32) & ~(z_u32)))
#define F64(x_u32,y_u32,z_u32)	((x_u32) ^((y_u32) | ~(z_u32)))


/* RIPEMD-1xx round constants (left lane) */
#define K00L		((uint32)0U)
#define K16L		((uint32)0x5a827999U)
#define K32L		((uint32)0x6ed9eba1U)
#define K48L		((uint32)0x8f1bbcdcU)
#define K64L		((uint32)0xa953fd4eU)

/* RIPEMD-1xx round constants (right lane) */
#define K00R		((uint32)0x50a28be6U)
#define K16R		((uint32)0x5c4dd124U)
#define K32R		((uint32)0x6d703ef3U)
#define K48R		((uint32)0x7a6d76e9U)
#define K64R		((uint32)0x00000000U)


/************************************************************
 * Public implementation
 */
 
#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  

void rba_BCL_Hash_Ripemd160v20_Start(
		/*@out@*/ rba_BCL_Hash_Ripemd160v20_Ctx_st *ctx_ps )
{
	ctx_ps->totalLen_au32[0] = (uint32)0U;
    ctx_ps->totalLen_au32[1] = (uint32)0U;

    ctx_ps->state_au32[0] = (uint32)0x67452301U;
    ctx_ps->state_au32[1] = (uint32)0xefcdab89U;
    ctx_ps->state_au32[2] = (uint32)0x98badcfeU;
    ctx_ps->state_au32[3] = (uint32)0x10325476U;

    ctx_ps->state_au32[4] = (uint32)0xc3d2e1f0U;

}

#define rba_BCL_Hash_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  



/*!
 * \brief Permutation Pi.
 * 	\param[in] i	Input index.
 * 	\return 		(9*i)+5 mod 16
 *
 * This is the permutation Pi, as defined in sect. 3.1,
 * item 2.
 */
#define PI(i)	(((9*(i))+5) & 15)

#define rba_BCL_Hash_START_SEC_CONST_8
#include "rba_BCL_Core_MemMap.h"

/*!
 * \brief Permutation rho.
 *
 * This is the permutation rho, as defined in sect. 3.1,
 * item 2.
 */
static const
uint8 rba_BCL_Hash_Ripemd160v20_rho_au8[16] =
{
    7, 4, 13, 1, 10, 6, 15, 3, 12, 0, 9, 5, 2, 14, 11, 8,
};

#define rba_BCL_Hash_STOP_SEC_CONST_8
#include "rba_BCL_Core_MemMap.h"

/*!
 * \brief Message word order for left lane.
 * 	\param[in] roundIdx		Round index.
 * 	\param[in] i			Sub-index.
 * 	\return Message word permutation for left lane.
 *
 * Return message word index for given round index
 * \a roundIdx, 0 <= roundIdx < 5, and value \a i,
 * 0 <= i < 16, as specified in first row of second
 * table of sect. 3.1, item 2.
 * This will return i for roundIdx==0 (first round),
 * and rho^{roundIdx}(i) for all other rounds.
 *
 * To compute the index for the right lane, apply #PI
 * to \a i first.
 */
LOCAL_INLINE
int rba_BCL_Hash_Ripemd160v20_RhoT( const int roundIdx, const int i );


LOCAL_INLINE
int rba_BCL_Hash_Ripemd160v20_RhoT( const int roundIdx, const int i )
{
	int k, rhoT;


	rhoT = i;
	for( k = roundIdx; k > 0; k-- )
	{
		rhoT = (int)rba_BCL_Hash_Ripemd160v20_rho_au8[ rhoT ];
	}

	return rhoT;
}

#define rba_BCL_Hash_START_SEC_CONST_8
#include "rba_BCL_Core_MemMap.h"

/*!
 * \brief Shift constants.
 *
 * These are the shift constants for the left lanes for
 * all 80 iterations, as defined in item 4 of sect. 3.1.
 * Note that this already includes the permutations of
 * the message words when compared to the raw shift
 * constants given in sect. 3.1, item 4.
 *
 * To use these constants also for the right lane,
 * you have to #PI permute the index first.
 */
static const
uint8 rba_BCL_Hash_Ripemd160v20_SL_au8[80] =
{
	11, 14, 15, 12,  5,  8,  7,  9, 11, 13, 14, 15,  6,  7,  9,  8,
	 7,  6,  8, 13, 11,  9,  7, 15,  7, 12, 15,  9, 11,  7, 13, 12,
	11, 13,  6,  7, 14,  9, 13, 15, 14,  8, 13,  6,  5, 12,  7,  5,
	11, 12, 14, 15, 14, 15,  9,  8,  9, 14,  5,  6,  8,  6,  5, 12,
	 9, 15,  5, 11,  6,  8, 13, 12,  5, 12, 13, 14, 11,  8,  5,  6
};

#define rba_BCL_Hash_STOP_SEC_CONST_8
#include "rba_BCL_Core_MemMap.h"

#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"
static
void rba_BCL_Hash_Ripemd160v20_Compress(
		rba_BCL_Hash_Ripemd160v20_Ctx_st *ctx_ps,
		const uint32 input_pau32[16] )
{
	int t;
	uint32 aL_u32, bL_u32, cL_u32, dL_u32, eL_u32;	/* left lane */
	uint32 aR_u32, bR_u32, cR_u32, dR_u32, eR_u32;	/* right lane */
	uint32 temp_u32;
#if (rba_BCL_CONFIG_ARCH_ENDIAN_LITTLE == 1)
	const uint32 *work_pau32 = input_pau32;
#else
	uint32 *work_pau32 = &ctx_ps->msgBuf_au32[0];


	for( t = 0; t < 16; t++ )
	{
		work_pau32[t] = rba_BCL_Core_ENDIAN_L2H_U32( input_pau32[t] );
	}
#endif /* (rba_BCL_CONFIG_ARCH_ENDIAN_LITTLE == 1) */


	aL_u32 = ctx_ps->state_au32[0];
	aR_u32 = aL_u32;
	bL_u32 = ctx_ps->state_au32[1];
	bR_u32 = bL_u32;
	cL_u32 = ctx_ps->state_au32[2];
	cR_u32 = cL_u32;
	dL_u32 = ctx_ps->state_au32[3];
	dR_u32 = dL_u32;
	eL_u32 = ctx_ps->state_au32[4];
	eR_u32 = eL_u32;



	/*
	 * interleaved left and right lanes
	 */
	for( t = 0; t < 80; t++ )
	{
		/* round 1 */
		if( t < 16 )
		{
			aL_u32 += F00(bL_u32,cL_u32,dL_u32) + K00L;
			aR_u32 += F64(bR_u32,cR_u32,dR_u32) + K00R;
		}
		/* round 2 */
		else if( t < 32 )
		{
			aL_u32 += F16(bL_u32,cL_u32,dL_u32) + K16L;
			aR_u32 += F48(bR_u32,cR_u32,dR_u32) + K16R;
		}
		/* round 3 */
		else if( t < 48 )
		{
			aL_u32 += F32(bL_u32,cL_u32,dL_u32) + K32L;
			aR_u32 += F32(bR_u32,cR_u32,dR_u32) + K32R;
		}
		/* round 4 */
		else if( t < 64 )
		{
			aL_u32 += F48(bL_u32,cL_u32,dL_u32) + K48L;
			aR_u32 += F16(bR_u32,cR_u32,dR_u32) + K48R;
		}
		/* round 5 */
		else
		{
			aL_u32 += F64(bL_u32,cL_u32,dL_u32) + K64L;
			aR_u32 += F00(bR_u32,cR_u32,dR_u32) + K64R;
		}


		aL_u32 += work_pau32[ rba_BCL_Hash_Ripemd160v20_RhoT(t >> 4, t & 15) ];
		temp_u32 = bL_u32;
		bL_u32 = ROTL( aL_u32, rba_BCL_Hash_Ripemd160v20_SL_au8[t] ) + eL_u32;
		aL_u32 = eL_u32;
		eL_u32 = dL_u32;
		dL_u32 = ROTL(cL_u32,10);
		cL_u32 = temp_u32;

		aR_u32 += work_pau32[ rba_BCL_Hash_Ripemd160v20_RhoT( t >> 4, PI(t)) ];
		temp_u32 = bR_u32;
		bR_u32 = ROTL( aR_u32, rba_BCL_Hash_Ripemd160v20_SL_au8[ (t & 0xF0) + PI(t) ] ) + eR_u32;
		aR_u32 = eR_u32;
		eR_u32 = dR_u32;
		dR_u32 = ROTL(cR_u32,10);
		cR_u32 = temp_u32;
	}


	temp_u32 = ctx_ps->state_au32[1] + cL_u32 + dR_u32;
	ctx_ps->state_au32[1] = ctx_ps->state_au32[2] + dL_u32 + eR_u32;
	ctx_ps->state_au32[2] = ctx_ps->state_au32[3] + eL_u32 + aR_u32;
	ctx_ps->state_au32[3] = ctx_ps->state_au32[4] + aL_u32 + bR_u32;
	ctx_ps->state_au32[4] = ctx_ps->state_au32[0] + bL_u32 + cR_u32;
	ctx_ps->state_au32[0] = temp_u32;
}

#define rba_BCL_Hash_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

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
 * AR40.4.0.0; 0     06.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * AR40.2.1.0; 0     02.05.2013 SW84FE
 *   first source code versionof rba_BCL
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/