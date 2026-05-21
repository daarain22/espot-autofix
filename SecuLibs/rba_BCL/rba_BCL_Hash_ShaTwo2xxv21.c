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
 * $Name______:rba_BCL_Hash_ShaTwo2xxv21$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/





































































































































/****************************************************************
 * $Id: cf8ab9c66bad5bda65df33a3c9529f979cf76a85 $
 * This file is auto-generated. DO NOT EDIT!
 */
/*!
 * \file
 * \brief SHA2-2xx hash function, variant 21.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 * 		   <robert.szerwinski@de.bosch.com>
 *
 * NIST's Secure Hash Algorithm 2 (SHA2) implementation
 * with 224 and 256 bit digest lengths, according to FIPS
 * 180-3.
 *
 * This variant is optimised for code segment usage.

 * Furthermore, it saves RAM by holding a 16 words temporary
 * buffer only.

 */




















#include "rba_BCL_Core_au8lib.h"
#include "rba_BCL_Core_au32lib.h"
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v21 == 1)
#  include "rba_BCL_Hash_ShaTwo224v21.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v21 == 1)
#  include "rba_BCL_Hash_ShaTwo256v21.h"
#endif
#include "rba_BCL_Hash_B512L64.h"


/************************************************************
 * Private type definitions
 */

/* this is the same type, but we may only have one definition */
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v21 == 1)
typedef struct rba_BCL_Hash_ShaTwo224v21_Ctx_s rba_BCL_Hash_ShaTwo2xxv21_Ctx_st;
#else
typedef struct rba_BCL_Hash_ShaTwo256v21_Ctx_s rba_BCL_Hash_ShaTwo2xxv21_Ctx_st;
#endif


/************************************************************
 * C preprocessor definitions
 */

/* short cut to BCL shift/rotation functions */
#define ROTR(x_u32,n)	rba_BCL_Core_BitOps_Ror((x_u32),(n))
#define SHR(x_u32,n)	rba_BCL_Core_BitOps_Shr((x_u32),(n))


/* SHA2-2xx sub functions, from sect. 4.1.2 */
#define S0(x) (ROTR((x), 7) ^ ROTR((x),18) ^ SHR((x), 3)) /* small sigma0 */
#define S1(x) (ROTR((x),17) ^ ROTR((x),19) ^ SHR((x),10)) /* small sigma1 */
#define S2(x) (ROTR((x), 2) ^ ROTR((x),13) ^ ROTR((x),22)) /* capital sigma0 */
#define S3(x) (ROTR((x), 6) ^ ROTR((x),11) ^ ROTR((x),25)) /* capital sigma1*/

#define MAJ(x,y,z) (((x) & (y)) | ((z) & ((x) | (y))))
#define CH(x,y,z) ((z) ^ ((x) & ((y) ^ (z))))







/*!
 * \brief SHA2-2xx round function: common part.
 * 	\param[in] a		The A register.
 * 	\param[in] b		The B register.
 * 	\param[in] c		The C register.
 * 	\param[in,out] d	The D register.
 * 	\param[in] e		The E register.
 * 	\param[in] f		The F register.
 * 	\param[in] g		The G register.
 * 	\param[in,out] h	The H register.
 * 	\param[in] t		Round index t.
 * 	\param[in] K		Round key for index \a t.
 *
 * This is the common part of the SHA2-2xx round function.
 * It will update the state registers, based on the
 * temporary result already stored in temp_u32.
 */
#define STEP(a,b,c,d,e,f,g,h,t,K)									\
		do {														\
			temp_u32 += (h) + S3(e) + CH((e),(f),(g)) + (K);		\
			(d) += temp_u32;										\
			(h) = temp_u32 + S2(a) + MAJ((a),(b),(c));          	\
		} while( FALSE )


/*!
 * \brief SHA2-2xx round function: rounds 1-16.
 * 	\param[in] a		The A register.
 * 	\param[in] b		The B register.
 * 	\param[in] c		The C register.
 * 	\param[in,out] d	The D register.
 * 	\param[in] e		The E register.
 * 	\param[in] f		The F register.
 * 	\param[in] g		The G register.
 * 	\param[in,out] h	The H register.
 * 	\param[in] t		Round index t, 0 <= t < 16.
 * 	\param[in] K		Round key for index \a t.
 *
 * This is SHA2-2xx round function for rounds 1-16.
 * It will update the state registers.
 * Furthermore, it will read the message words from input_pau32,
 * and store them endianess-converted into work_pau32.
 */
#define STEP0(a,b,c,d,e,f,g,h,t,K)									\
		do {														\
			temp_u32 = rba_BCL_Core_ENDIAN_B2H_U32( input_pau32[t] );		\
			work_pau32[t] = temp_u32;								\
			STEP((a),(b),(c),(d),(e),(f),(g),(h),(t),(K));			\
		} while( FALSE )

/*!
 * \brief SHA2-2xx round function: rounds 17-64.
 * 	\param[in] a		The A register.
 * 	\param[in] b		The B register.
 * 	\param[in] c		The C register.
 * 	\param[in,out] d	The D register.
 * 	\param[in] e		The E register.
 * 	\param[in] f		The F register.
 * 	\param[in] g		The G register.
 * 	\param[in,out] h	The H register.
 * 	\param[in] t		Round index t, 16 <= t < 64.
 * 	\param[in] K		Round key for index \a t.
 *
 * This is SHA2-2xx round function for rounds 1-16.
 * It will update the state registers.
 * Furthermore, it will read update the temporary buffer
 * Wt(\a t), based on the old values and the round key
 * \a K.
 */
#define STEP16(a,b,c,d,e,f,g,h,t,K)								\
		do {														\
			temp_u32 =  S1( work_pau32[((t)- 2) & 0xF]) + work_pau32[((t)- 7) & 0xF];			\
			temp_u32 += S0( work_pau32[((t)-15) & 0xF]) + work_pau32[((t)-16) & 0xF];			\
			work_pau32[(t) & 0xF] = temp_u32;										\
			STEP((a),(b),(c),(d),(e),(f),(g),(h),(t),(K));			\
		} while( FALSE )


/************************************************************
 * Private declarations
 */

#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 
 
/*!
 * \brief ShaTwo2xxv21: Compress input into state.
 * 	\param[in,out] ctx_ps		Pointer to context.
 * 	\param[in] input_pau32		Block to compress.
 *
 * Internal ShaTwo2xxv21 compression function, processing
 * the block at \a input_pau32 and mixing it into the
 * hash state contained at the context at \a ctx_ps.
 * The input shall be in big endian byte order.
 *
 * \a input_pau32 may be an alias to &ctx_ps->msgBuf_au32[0].
 */
static
void rba_BCL_Hash_ShaTwo2xxv21_Compress(
		rba_BCL_Hash_ShaTwo2xxv21_Ctx_st *ctx_ps,
		const uint32 input_pau32[16] );

#define rba_BCL_Hash_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

#define rba_BCL_Hash_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 
		
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v21 == 1)

/*!
 * \brief Internal B512L64 descriptor for ShaTwo224v21.
 *
 * This struct encapsulates all information needed
 * to call the generic B512L64 functions to be used
 * by ShaTwo224v21.
 */
static const
rba_BCL_Hash_B512L64_Descr_st rba_BCL_Hash_ShaTwo224v21_descrB512L64_s;
#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v21 == 1) */


#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v21 == 1)
/*!
 * \brief Internal B512L64 descriptor for ShaTwo256v21.
 *
 * This struct encapsulates all information needed
 * to call the generic B512L64 functions to be used
 * by ShaTwo256v21.
 */
static const
rba_BCL_Hash_B512L64_Descr_st rba_BCL_Hash_ShaTwo256v21_descrB512L64_s;
#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v21 == 1) */

#define rba_BCL_Hash_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 

/************************************************************
 * Public implementation
 */

/*
 * SHA2-224
 */
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v21 == 1)

#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

void rba_BCL_Hash_ShaTwo224v21_Start(
		/*@out@*/ rba_BCL_Hash_ShaTwo224v21_Ctx_st *ctx_ps )
{
	ctx_ps->totalLen_au32[0] = (uint32)0U;
    ctx_ps->totalLen_au32[1] = (uint32)0U;

    ctx_ps->state_au32[0] = (uint32)0xc1059ed8U;
    ctx_ps->state_au32[1] = (uint32)0x367cd507U;
    ctx_ps->state_au32[2] = (uint32)0x3070dd17U;
    ctx_ps->state_au32[3] = (uint32)0xf70e5939U;
    ctx_ps->state_au32[4] = (uint32)0xffc00b31U;
    ctx_ps->state_au32[5] = (uint32)0x68581511U;
    ctx_ps->state_au32[6] = (uint32)0x64f98fa7U;
    ctx_ps->state_au32[7] = (uint32)0xbefa4fa4U;
}

void rba_BCL_Hash_ShaTwo224v21_Update(
	/*@unique@*/ rba_BCL_Hash_ShaTwo224v21_Ctx_st *ctx_ps,
	const size_t inputLen_l,
	const uint8 input_pau8[] )
{
	rba_BCL_Hash_B512L64_Update(
				/* MISRA RULE 11.4 VIOLATION: cast necessary for B512L64 abstraction */
				(rba_BCL_Hash_B512L64_AbstractCtx_st *)ctx_ps,
				inputLen_l,
				input_pau8,
				&rba_BCL_Hash_ShaTwo224v21_descrB512L64_s );
}

rba_BCL_Ret_t rba_BCL_Hash_ShaTwo224v21_Finish(
		/*@unique@*/ rba_BCL_Hash_ShaTwo224v21_Ctx_st *ctx_ps,
		const size_t digestLen_l,
		/*@out@*/ uint8 digest_pau8[] )
{
	return rba_BCL_Hash_B512L64_Finish(
				/* MISRA RULE 11.4 VIOLATION: cast necessary for B512L64 abstraction */
				(rba_BCL_Hash_B512L64_AbstractCtx_st *)ctx_ps,
				digestLen_l,
				digest_pau8,
				&rba_BCL_Hash_ShaTwo224v21_descrB512L64_s,
				&ctx_ps->state_au32[0] );
}

#define rba_BCL_Hash_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

#define rba_BCL_Hash_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 

#if (rba_BCL_CONFIG_Hash_WITH_CAL == 1)


const
rba_BCL_Hash_Cal_Descr_st rba_BCL_Hash_ShaTwo224v21_calDescr_s =
{
	rba_BCL_Cal_MAKE_CAL_DESCR_S((uint8)0x21U, sizeof(rba_BCL_Hash_ShaTwo224v21_Ctx_st), "ShaTwo224[21]" ),
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Hash_Cal_Start_pft)&rba_BCL_Hash_ShaTwo224v21_Start,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Hash_Cal_Finish_pft)&rba_BCL_Hash_ShaTwo224v21_Finish,
	&rba_BCL_Hash_ShaTwo224v21_descrB512L64_s
};

#endif /* (rba_BCL_CONFIG_Hash_WITH_CAL == 1) */

static const
rba_BCL_Hash_B512L64_Descr_st rba_BCL_Hash_ShaTwo224v21_descrB512L64_s =
{
	/* MISRA RULE 11.1 VIOLATION: cast necessary for B512L64 abstraction */
	(rba_BCL_Hash_B512L64_Compress_pft)&rba_BCL_Hash_ShaTwo2xxv21_Compress,
	FALSE,
	(uint8)rba_BCL_Hash_ShaTwo224v21_DIGEST_LEN,
	(uint8)rba_BCL_Hash_ShaTwo224v21_STATE_LEN
};

#define rba_BCL_Hash_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 

#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v21 == 1) */



/*
 * SHA2-256
 */
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v21 == 1)

#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

void rba_BCL_Hash_ShaTwo256v21_Start(
		/*@out@*/ rba_BCL_Hash_ShaTwo256v21_Ctx_st *ctx_ps )
{
	ctx_ps->totalLen_au32[0] = (uint32)0U;
    ctx_ps->totalLen_au32[1] = (uint32)0U;

    ctx_ps->state_au32[0] = (uint32)0x6A09E667U;
    ctx_ps->state_au32[1] = (uint32)0xBB67AE85U;
    ctx_ps->state_au32[2] = (uint32)0x3C6EF372U;
    ctx_ps->state_au32[3] = (uint32)0xA54FF53AU;
    ctx_ps->state_au32[4] = (uint32)0x510E527FU;
    ctx_ps->state_au32[5] = (uint32)0x9B05688CU;
    ctx_ps->state_au32[6] = (uint32)0x1F83D9ABU;
    ctx_ps->state_au32[7] = (uint32)0x5BE0CD19U;
}

void rba_BCL_Hash_ShaTwo256v21_Update(
	/*@unique@*/ rba_BCL_Hash_ShaTwo256v21_Ctx_st *ctx_ps,
	const size_t inputLen_l,
	const uint8 input_pau8[] )
{
	rba_BCL_Hash_B512L64_Update(
				/* MISRA RULE 11.4 VIOLATION: cast necessary for B512L64 abstraction */
				(rba_BCL_Hash_B512L64_AbstractCtx_st*)ctx_ps,
				inputLen_l,
				input_pau8,
				&rba_BCL_Hash_ShaTwo256v21_descrB512L64_s );
}

rba_BCL_Ret_t rba_BCL_Hash_ShaTwo256v21_Finish(
		/*@unique@*/ rba_BCL_Hash_ShaTwo256v21_Ctx_st *ctx_ps,
		const size_t digestLen_l,
		/*@out@*/ uint8 digest_pau8[] )
{
	return rba_BCL_Hash_B512L64_Finish(
				/* MISRA RULE 11.4 VIOLATION: cast necessary for B512L64 abstraction */
				(rba_BCL_Hash_B512L64_AbstractCtx_st *)ctx_ps,
				digestLen_l,
				digest_pau8,
				&rba_BCL_Hash_ShaTwo256v21_descrB512L64_s,
				&ctx_ps->state_au32[0] );
}

#define rba_BCL_Hash_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

#define rba_BCL_Hash_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 

#if (rba_BCL_CONFIG_Hash_WITH_CAL == 1)

const
rba_BCL_Hash_Cal_Descr_st rba_BCL_Hash_ShaTwo256v21_calDescr_s =
{
	rba_BCL_Cal_MAKE_CAL_DESCR_S((uint8)0x21U, sizeof(rba_BCL_Hash_ShaTwo256v21_Ctx_st), "ShaTwo256[21]" ),
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Hash_Cal_Start_pft)&rba_BCL_Hash_ShaTwo256v21_Start,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Hash_Cal_Finish_pft)&rba_BCL_Hash_ShaTwo256v21_Finish,
	&rba_BCL_Hash_ShaTwo256v21_descrB512L64_s
};

#endif /* (rba_BCL_CONFIG_Hash_WITH_CAL == 1) */

static const
rba_BCL_Hash_B512L64_Descr_st rba_BCL_Hash_ShaTwo256v21_descrB512L64_s =
{
	/* MISRA RULE 11.1 VIOLATION: cast necessary for B512L64 abstraction */
	(rba_BCL_Hash_B512L64_Compress_pft)&rba_BCL_Hash_ShaTwo2xxv21_Compress,
	FALSE,
	(uint8)rba_BCL_Hash_ShaTwo256v21_DIGEST_LEN,
	(uint8)rba_BCL_Hash_ShaTwo256v21_STATE_LEN
};

#define rba_BCL_Hash_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 

#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v21 == 1) */


#define rba_BCL_Hash_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 

/*!
 * \brief SHA2-2xx round constants.
 *
 * This constant array contains the round constants
 * K_i^{256} needed in the compression step, as specified
 * in sect. 4.2.2.
 */
static const
uint32 rba_BCL_Hash_ShaTwo2xxv21_k_au32[64] =
{
    (uint32)0x428A2F98U, (uint32)0x71374491U, (uint32)0xB5C0FBCFU, (uint32)0xE9B5DBA5,
    (uint32)0x3956C25BU, (uint32)0x59F111F1U, (uint32)0x923F82A4U, (uint32)0xAB1C5ED5,
    (uint32)0xD807AA98U, (uint32)0x12835B01U, (uint32)0x243185BEU, (uint32)0x550C7DC3,
    (uint32)0x72BE5D74U, (uint32)0x80DEB1FEU, (uint32)0x9BDC06A7U, (uint32)0xC19BF174,
    (uint32)0xE49B69C1U, (uint32)0xEFBE4786U, (uint32)0x0FC19DC6U, (uint32)0x240CA1CC,
    (uint32)0x2DE92C6FU, (uint32)0x4A7484AAU, (uint32)0x5CB0A9DCU, (uint32)0x76F988DA,
    (uint32)0x983E5152U, (uint32)0xA831C66DU, (uint32)0xB00327C8U, (uint32)0xBF597FC7,
    (uint32)0xC6E00BF3U, (uint32)0xD5A79147U, (uint32)0x06CA6351U, (uint32)0x14292967,
    (uint32)0x27B70A85U, (uint32)0x2E1B2138U, (uint32)0x4D2C6DFCU, (uint32)0x53380D13,
    (uint32)0x650A7354U, (uint32)0x766A0ABBU, (uint32)0x81C2C92EU, (uint32)0x92722C85,
    (uint32)0xA2BFE8A1U, (uint32)0xA81A664BU, (uint32)0xC24B8B70U, (uint32)0xC76C51A3,
    (uint32)0xD192E819U, (uint32)0xD6990624U, (uint32)0xF40E3585U, (uint32)0x106AA070,
    (uint32)0x19A4C116U, (uint32)0x1E376C08U, (uint32)0x2748774CU, (uint32)0x34B0BCB5,
    (uint32)0x391C0CB3U, (uint32)0x4ED8AA4AU, (uint32)0x5B9CCA4FU, (uint32)0x682E6FF3,
    (uint32)0x748F82EEU, (uint32)0x78A5636FU, (uint32)0x84C87814U, (uint32)0x8CC70208,
    (uint32)0x90BEFFFAU, (uint32)0xA4506CEBU, (uint32)0xBEF9A3F7U, (uint32)0xC67178F2
};

#define rba_BCL_Hash_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 

#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

static
void rba_BCL_Hash_ShaTwo2xxv21_Compress(
		rba_BCL_Hash_ShaTwo2xxv21_Ctx_st *ctx_ps,
		const uint32 input_pau32[16] )
{
	uint32 *work_pau32 = &ctx_ps->msgBuf_au32[0];	/* shortcut */
    uint32 a_u32, b_u32, c_u32, d_u32;
    uint32 e_u32, f_u32, g_u32, h_u32;
    uint32 temp_u32;
    int t;

    a_u32 = ctx_ps->state_au32[0];
    b_u32 = ctx_ps->state_au32[1];
    c_u32 = ctx_ps->state_au32[2];
    d_u32 = ctx_ps->state_au32[3];
    e_u32 = ctx_ps->state_au32[4];
    f_u32 = ctx_ps->state_au32[5];
    g_u32 = ctx_ps->state_au32[6];
    h_u32 = ctx_ps->state_au32[7];


    for( t = 0; t < 64; t++ )
    {
    	if( t < 16 )
    	{
     		temp_u32 = rba_BCL_Core_ENDIAN_B2H_U32( input_pau32[t] );
     		work_pau32[t] = temp_u32;
    	}
    	else
    	{
    		temp_u32 =  S1( work_pau32[(t-2) & 0xF])  + work_pau32[(t-7) & 0xF];
    		temp_u32 += S0( work_pau32[(t-15) & 0xF]) + work_pau32[(t-16) & 0xF];
    		work_pau32[(t) & 0xF] = temp_u32;
    	}

    	temp_u32 += h_u32 + S3( e_u32 ) + CH( e_u32, f_u32, g_u32 );
    	temp_u32 += rba_BCL_Hash_ShaTwo2xxv21_k_au32[t];
    	h_u32 = g_u32;
    	g_u32 = f_u32;
    	f_u32 = e_u32;
    	e_u32 = d_u32 + temp_u32;
    	d_u32 = c_u32;
    	c_u32 = b_u32;
    	b_u32 = a_u32;
    	a_u32 = temp_u32 + S2(b_u32) + MAJ( b_u32, c_u32, d_u32);
    }


    ctx_ps->state_au32[0] += a_u32;
    ctx_ps->state_au32[1] += b_u32;
    ctx_ps->state_au32[2] += c_u32;
    ctx_ps->state_au32[3] += d_u32;
    ctx_ps->state_au32[4] += e_u32;
    ctx_ps->state_au32[5] += f_u32;
    ctx_ps->state_au32[6] += g_u32;
    ctx_ps->state_au32[7] += h_u32;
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
 * AR40.3.0.0; 0     20.06.2013 SW84FE
 *   adapted file created with new rba_BCL generator 2.5.0 Pre3
 * 
 * AR40.2.1.0; 0     02.05.2013 SW84FE
 *   first source code versionof rba_BCL
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/