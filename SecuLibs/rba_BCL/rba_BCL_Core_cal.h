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
 * $Name______:rba_BCL_Core_cal$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: cal.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief CAL: core functionality.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This header file encapsulates functionality that is
 * common for a number of modules and may be used for
 * all different CAL layers.
 */
#ifndef RBA_BCL_CORE_CAL_H
#define RBA_BCL_CORE_CAL_H

#include "rba_BCL_Core_core.h"
#include "rba_BCL_Core_cal_id.h"


/************************************************************
 * Type definitions
 */

/*!
 * \brief CAL descriptor
 *
 * This struct encapsulates a generic CAL descriptor.
 * All other CAL descriptors shall be derived from it,
 * such that a cast from a more special descriptor to
 * this type is always valid.
 *
 * To support further changes in this data structure,
 * all assignments shall only be done through the
 * rba_BCL_Cal_MAKE_CAL_DESCR_S() macro.
 */
typedef struct rba_BCL_Cal_Descr_s
{
	const size_t	ctxLen_l;		/*!< Size of context in bytes */
	const char		*label_pac;		/*!< Human-readable label (string) */
	const uint8		variant_u8;		/*!< Variant */
						/* likely three more bytes available here */
} rba_BCL_Cal_Descr_st;


/*!
 * \brief CAL descriptor table entry.
 *
 * This struct encapsulates one entry in the common
 * descriptor table, connecting a given CAL descriptor
 * with the supported CAL identifier. This way, one
 * descriptor can support multiple different CAL identifiers
 * by registering them in the descriptor table.
 *
 * All descriptor tables shall be terminated by setting the
 * \a descr_p component to #NULL_PTR.
 */
typedef struct rba_BCL_Cal_DescrTabEntry_s
{
	const rba_BCL_Cal_Id_t		id;			/*!< CAL identifier */
	const rba_BCL_Cal_Descr_st	*descr_p;	/*!< Pointer to CAL descriptor */
} rba_BCL_Cal_DescrTabEntry_st;


/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Create constant struct of type #rba_BCL_Cal_Descr_st.
 * 	\param[in] variant_u8	Variant
 * 	\param[in] ctxLen_l		Size of context in bytes
 * 	\param[in] label_pac	Human-readable label (string)
 *
 * Use this macro to create a constant struct of type
 * #rba_BCL_Cal_Descr_st from constant field values. Each
 * parameter shall match the corresponding field in
 * #rba_BCL_Cal_Descr_st.
 */
#define rba_BCL_Cal_MAKE_CAL_DESCR_S( variant_u8, ctxLen_l, label_pac )	\
				{												\
					(ctxLen_l), (label_pac), (variant_u8)		\
				}


/************************************************************
 * Public declarations
 */

#define rba_BCL_Core_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

/*!
 * \internal
 * \brief CAL: Find next descriptor table entry by ID.
 *  \param[in] id				CAL identifier.
 *  \param[in] mask				CAL identifier mask.
 *  \param[in] startEntry_ps	Pointer to starting table entry.
 *  \return						Pointer to resulting table entry.
 *
 * Find the first entry in the descriptor table, starting with
 * \a startEntry_ps, where the bits defined by \a mask of
 * the identifier match the given identifier \a id.
 *
 * If successful, a pointer to the wanted descriptor table
 * entry will be returned.
 * If no match can be found, #NULL_PTR will be returned.
 *
 * Typical use cases:
 *	- For exact matches, set \a id to the wanted identifier
 *	  and \a mask to #rba_BCL_Cal_ID_MASK_EXACT.
 *	- To find all entries that match a particular scheme,
 *	  set \a id to the (sub-)identifier to be searched for
 *	  and \a mask to the mask having 1-bits at each position
 *	  that shall match. For example, \a id = #rba_BCL_Cal_ID_NAE_Ecb
 *	  and \a mask = #rba_BCL_Cal_ID_MASK_NAE will find all instances
 *	  of the ECB mode of operation, regardless of the underlying
 *	  cipher.
 *	- To find any entry, set \a id to #rba_BCL_Cal_ID_ANY and
 *	  \a mask to #rba_BCL_Cal_ID_MASK_ANY.
 */
extern
const rba_BCL_Cal_DescrTabEntry_st * rba_BCL_Cal_FindDescrTabEntry(
		const rba_BCL_Cal_Id_t id,
		const rba_BCL_Cal_Id_t mask,
		const rba_BCL_Cal_DescrTabEntry_st *startEntry_ps );

#define rba_BCL_Core_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"


#endif /* RBA_BCL_CORE_CAL_H */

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
 *   Source Code version
 * 
 * AR40.1.0.0; 0     21.06.2012 SW84FE
 *   Export Header to make the cryptographic libraries from COMP rba_BCL 
 *   accesible
 *   version AR40.1.0.0
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/