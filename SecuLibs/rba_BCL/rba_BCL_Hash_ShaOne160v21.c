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
 * $Name______:rba_BCL_Hash_ShaOne160v21$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/





































































































































/****************************************************************
 * $Id: 68b806a6b425efed562829d916d26e1a7b946508 $
 * This file is auto-generated. DO NOT EDIT!
 */
/*!
 * \file
 * \brief SHA1 hash function, variant 21.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 * 		   <robert.szerwinski@de.bosch.com>
 *
 * NIST's Secure Hash Algorithm 1 (SHA1) implementation
 * with 160 bit digest length, according to FIPS 180-3.
 *
 * This variant is optimised for code segment usage.

 * Furthermore, it saves RAM by holding a 16 words temporary
 * buffer only.

 */



















































#include "rba_BCL_Hash_ShaOne160v21.h"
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
 * \brief ShaOne160v21: Compress input into state.
 * 	\param[in,out] ctx_ps		Pointer to context.
 * 	\param[in] input_pau32		Block to compress.
 *
 * Internal ShaOne160v21 compression function, processing
 * the block at \a input_pau32 and mixing it into the
 * hash state contained at the context at \a ctx_ps.
 * The input shall be in big endian byte order.
 *
 * \a input_pau32 may be an alias to &ctx_ps->msgBuf_au32[0].
 */
static
void rba_BCL_Hash_ShaOne160v21_Compress(
		rba_BCL_Hash_ShaOne160v21_Ctx_st *ctx_ps,
		const uint32 input_pau32[rba_BCL_Hash_ShaOne160v21_BLOCK_LEN /4U] );

#define rba_BCL_Hash_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

#define rba_BCL_Hash_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"   		
		
/*!
 * \brief Internal B512L64 descriptor for ShaOne160v21.
 *
 * This struct encapsulates all information needed
 * to call the generic B512L64 functions to be used
 * by ShaOne160v21.
 */
static const
rba_BCL_Hash_B512L64_Descr_st rba_BCL_Hash_ShaOne160v21_descrB512L64_s;

#define rba_BCL_Hash_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"  

/************************************************************
 * Public implementation
 */
 
#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"   

void rba_BCL_Hash_ShaOne160v21_Update(
	/*@unique@*/ rba_BCL_Hash_ShaOne160v21_Ctx_st *ctx_ps,
	const size_t inputLen_l,
	const uint8 input_pau8[] )
{
	rba_BCL_Hash_B512L64_Update(
				/* MISRA RULE 11.4 VIOLATION: cast necessary for B512L64 abstraction */
				(rba_BCL_Hash_B512L64_AbstractCtx_st *)ctx_ps,
				inputLen_l,
				input_pau8,
				&rba_BCL_Hash_ShaOne160v21_descrB512L64_s );
}

rba_BCL_Ret_t rba_BCL_Hash_ShaOne160v21_Finish(
		/*@unique@*/ rba_BCL_Hash_ShaOne160v21_Ctx_st *ctx_ps,
		const size_t digestLen_l,
		/*@out@*/ uint8 digest_pau8[] )
{
	return rba_BCL_Hash_B512L64_Finish(
				/* MISRA RULE 11.4 VIOLATION: cast necessary for B512L64 abstraction */
				(rba_BCL_Hash_B512L64_AbstractCtx_st *)ctx_ps,
				digestLen_l,
				digest_pau8,
				&rba_BCL_Hash_ShaOne160v21_descrB512L64_s,
				&ctx_ps->state_au32[0] );
}

#define rba_BCL_Hash_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"   

#define rba_BCL_Hash_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"   

#if (rba_BCL_CONFIG_Hash_WITH_CAL == 1)

const
rba_BCL_Hash_Cal_Descr_st rba_BCL_Hash_ShaOne160v21_calDescr_s =
{
	rba_BCL_Cal_MAKE_CAL_DESCR_S( (uint8)0x21U, sizeof(rba_BCL_Hash_ShaOne160v21_Ctx_st), "ShaOne160[21]" ),
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Hash_Cal_Start_pft)&rba_BCL_Hash_ShaOne160v21_Start,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Hash_Cal_Finish_pft)&rba_BCL_Hash_ShaOne160v21_Finish,
	&rba_BCL_Hash_ShaOne160v21_descrB512L64_s
};

#endif /* (rba_BCL_CONFIG_Hash_WITH_CAL == 1) */


/************************************************************
 * Private implementation
 */

static const
rba_BCL_Hash_B512L64_Descr_st rba_BCL_Hash_ShaOne160v21_descrB512L64_s =
{
	/* MISRA RULE 11.1 VIOLATION: cast necessary for B512L64 abstraction */
	(rba_BCL_Hash_B512L64_Compress_pft)&rba_BCL_Hash_ShaOne160v21_Compress,

	FALSE,

	(uint8)rba_BCL_Hash_ShaOne160v21_DIGEST_LEN,
	(uint8)rba_BCL_Hash_ShaOne160v21_STATE_LEN
};

#define rba_BCL_Hash_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"  



/************************************************************
 * C preprocessor definitions
 */

/* short cut to BCL rotation function */
#define ROTL(x_u32,n)	rba_BCL_Core_BitOps_Rol((x_u32),(n))


/* SHA1 functions, from sect. 4.1.1 */
#define F00(x,y,z)	((z) ^ ((x) & ((y) ^ (z))))
#define F20(x,y,z)	((x) ^ (y) ^ (z))
#define F40(x,y,z)	(((x) & (y)) | ((z) & ((x) | (y))))
#define F60(x,y,z)	((x) ^ (y) ^ (z))


/* SHA1 constants, from sect. 4.2.1 */
#define K00		((uint32)0x5a827999U)
#define K20		((uint32)0x6ed9eba1U)
#define K40		((uint32)0x8f1bbcdcU)
#define K60		((uint32)0xca62c1d6U)







/************************************************************
 * Public implementation
 */

#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 
 
void rba_BCL_Hash_ShaOne160v21_Start(
		/*@out@*/ rba_BCL_Hash_ShaOne160v21_Ctx_st *ctx_ps )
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

#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

static
void rba_BCL_Hash_ShaOne160v21_Compress(
		rba_BCL_Hash_ShaOne160v21_Ctx_st *ctx_ps,
		const uint32 input_pau32[16] )
{
	uint32 *work_pau32 = &ctx_ps->msgBuf_au32[0];	/* shortcut */
    uint32 a_u32, b_u32, c_u32, d_u32, e_u32;
    uint32 temp_u32;
    int t;


    a_u32 = ctx_ps->state_au32[0];
    b_u32 = ctx_ps->state_au32[1];
    c_u32 = ctx_ps->state_au32[2];
    d_u32 = ctx_ps->state_au32[3];
    e_u32 = ctx_ps->state_au32[4];


    for( t = 0; t < 80; t++ )
    {
    	if( t < 16 )
    	{
    		temp_u32 = rba_BCL_Core_ENDIAN_B2H_U32( input_pau32[t] );
    		work_pau32[t] = temp_u32;
    	}
    	else
    	{
    		temp_u32 = ROTL( work_pau32[(t-3) & 0xF]  ^ work_pau32[(t-8) & 0xF]
    						^ work_pau32[(t-14) & 0xF] ^ work_pau32[(t-16) & 0xF], 1 );
    		work_pau32[(t) & 0xF] = temp_u32;
    	}

    	if( t < 20 )
    	{
    		temp_u32 += F00(b_u32, c_u32, d_u32) + K00;
    	}
    	else if (t < 40)
    	{
    		temp_u32 += F20(b_u32, c_u32, d_u32) + K20;
    	}
    	else if (t < 60)
    	{
    		temp_u32 += F40(b_u32, c_u32, d_u32) + K40;
    	}
    	else
    	{
    		temp_u32 += F60(b_u32, c_u32, d_u32) + K60;
    	}


    	temp_u32 += ROTL(a_u32,5) + e_u32;
    	e_u32 = d_u32;
    	d_u32 = c_u32;
    	c_u32 = ROTL(b_u32,30);
    	b_u32 = a_u32;
    	a_u32 = temp_u32;
    }


    ctx_ps->state_au32[0] += a_u32;
    ctx_ps->state_au32[1] += b_u32;
    ctx_ps->state_au32[2] += c_u32;
    ctx_ps->state_au32[3] += d_u32;
    ctx_ps->state_au32[4] += e_u32;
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