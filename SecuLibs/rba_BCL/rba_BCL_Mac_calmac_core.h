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
 * $Name______:rba_BCL_Mac_calmac_core$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calmac_core.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief CAL MACs: core types.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 * 	   <robert.szerwinski@bosch.com>
 *
 * Header file containing the core types necessary for the
 * cryptography abstraction layer interfaces for message
 * authentication codes (MACs).
 * It contains everything that must be known from the underlying
 * primitives to construct a valid descriptor.
 *
 * If you want to use CAL, do not include this file directly.
 * Use mac/calmac.h instead.
 */
#ifndef RBA_BCL_MAC_CALMAC_CORE_H
#define RBA_BCL_MAC_CALMAC_CORE_H

#include "rba_BCL_Core_cal.h"


/************************************************************
 * Type definitions
 */


/* forward declaration - will be defined in mac/calmac.h */
union rba_BCL_Mac_Cal_Ctx_u;


typedef
rba_BCL_Ret_t (*rba_BCL_Mac_Cal_Init_pft)(
		union rba_BCL_Mac_Cal_Ctx_u *ctx_pu,
		const rba_BCL_Cal_Id_t id );

typedef
rba_BCL_Ret_t (*rba_BCL_Mac_Cal_SetupKey_pft)(
		union rba_BCL_Mac_Cal_Ctx_u *ctx_pu,
		const size_t keyLen_l,
		const uint8 key_pau8[] );

typedef
void (*rba_BCL_Mac_Cal_Start_pft)(
	    union rba_BCL_Mac_Cal_Ctx_u *ctx_pu,
	    const size_t totalInputLen_l );

typedef
void (*rba_BCL_Mac_Cal_Update_pft)(
	    union rba_BCL_Mac_Cal_Ctx_u *ctx_pu,
	    const size_t inputLen_l,
	    const uint8 input_pau8[] );

typedef
rba_BCL_Ret_t (*rba_BCL_Mac_Cal_Finish_pft)(
	    union rba_BCL_Mac_Cal_Ctx_u *ctx_pu,
	    const size_t tagLen_l,
	    uint8 tag_pau8[],
	    const boolean generateNotVerify_b );

typedef
size_t (*rba_BCL_Mac_Cal_GetTagLen_pft)(
	    const union rba_BCL_Mac_Cal_Ctx_u *ctx_pu );
typedef
size_t (*rba_BCL_Mac_Cal_GetBlockLen_pft)(
	    const union rba_BCL_Mac_Cal_Ctx_u *ctx_pu );
typedef
size_t (*rba_BCL_Mac_Cal_GetKeyLen_pft)(
	    const union rba_BCL_Mac_Cal_Ctx_u *ctx_pu );



/*!
 * \brief CAL interface descriptor type for MACs.
 *
 * Interface descriptor for cryptography abstraction layer
 * for MACs, i.e.,
 * the set of methods and attributes that are
 * the same for a given CAL MAC function class.
 *
 * It shall be constructed in a way such that a cast from
 * this type to rba_BCL_Cal_Descr_st is always valid.
 */
typedef struct rba_BCL_Mac_Cal_Descr_s
{
	const rba_BCL_Cal_Descr_st				genDescr_s;			/*!< Generic descriptor */
	const rba_BCL_Mac_Cal_Init_pft			Init_pf;			/*!< Pointer to Init function */
	const rba_BCL_Mac_Cal_SetupKey_pft		SetupKey_pf;		/*!< Pointer to SetupKey function */
	const rba_BCL_Mac_Cal_Start_pft			Start_pf;			/*!< Pointer to Start function */
	const rba_BCL_Mac_Cal_Update_pft		Update_pf;			/*!< Pointer to Update function */
	const rba_BCL_Mac_Cal_Finish_pft		Finish_pf;			/*!< Pointer to Finish function */
	const rba_BCL_Mac_Cal_GetTagLen_pft		GetTagLen_pf;
	const rba_BCL_Mac_Cal_GetBlockLen_pft	GetBlockLen_pf;
	const rba_BCL_Mac_Cal_GetKeyLen_pft		GetKeyLen_pf;
} rba_BCL_Mac_Cal_Descr_st;


/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Maximum tag length
 *
 * This definition can be used to get the maximum tag
 * length (in bytes) of all configured MACs.
 *
 * Important: The actual computation will be carried out
 *   through inclusion of all underlying header files in
 *   mac/calmac.h. Thus, you have to include mac/calmac.h
 *   instead of mac/calmac_core.h directly.
 */
#define rba_BCL_Mac_Cal_MAX_TAG_LEN	0


/*!
 * \brief Maximum block length
 *
 * This definition can be used to get the maximum block
 * length (in bytes) of all configured MACs.
 *
 * Important: The actual computation will be carried out
 *   through inclusion of all underlying header files in
 *   mac/calmac.h. Thus, you have to include mac/calmac.h
 *   instead of mac/calmac_core.h directly.
 */
#define rba_BCL_Mac_Cal_MAX_BLOCK_LEN	0


/*!
 * \brief Maximum key length
 *
 * This definition can be used to get the maximum key
 * length (in bytes) of all configured MACs.
 *
 * Important: The actual computation will be carried out
 *   through inclusion of all underlying header files in
 *   mac/calmac.h. Thus, you have to include mac/calmac.h
 *   instead of mac/calmac_core.h directly.
 */
#define rba_BCL_Mac_Cal_MAX_KEY_LEN	0


/************************************************************
 * Public declarations
 */


#endif /* RBA_BCL_MAC_CALMAC_CORE_H */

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
 * $
 **********************************************************************************************************************
</BASDKey>
*/
