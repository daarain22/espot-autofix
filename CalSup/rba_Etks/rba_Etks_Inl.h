/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/


#ifndef _RBA_ETKS_INL_H
#define _RBA_ETKS_INL_H

/*!
 * \rba_comp rba_Etks
 *  @{
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define RBA_ETKS_ST_ETKS                   0x01u /* rba_Etks_Prv_stActive_u8 Bit 0: 0 ETK-S not detected, 1 ETK-S detected */
#define RBA_ETKS_ST_LFAST                  0x02u /* rba_Etks_Prv_stActive_u8 Bit 1: 0 LFAST not requested by ETK-S, LFAST is requested by ETK-S  */
#define RBA_ETKS_ST_LFAST_POS              0x01u /* Position of RBA_ETKS_ST_LFAST in rba_Etks_Prv_stActive_u8 */

/*
 ***************************************************************************************************
 * Extern declarations (no official interface, only for macros/inline)
 ***************************************************************************************************
 */

/* Variables */
/* rba_Etks_Init.c */
#define RBA_ETKS_START_SEC_PROTRAM_8
#include "rba_Etks_MemMap.h"
extern uint8 rba_Etks_Prv_stActive_u8;
#define RBA_ETKS_STOP_SEC_PROTRAM_8
#include "rba_Etks_MemMap.h"

/* rba_Etks_Datafreeze.c */
#define RBA_ETKS_START_SEC_VAR_CLEARED_32
#include "rba_Etks_MemMap.h"
extern uint32 (*rba_Etks_CheckSafetyFunc_pf)(void);
#define RBA_ETKS_STOP_SEC_VAR_CLEARED_32
#include "rba_Etks_MemMap.h"
/*
 ***************************************************************************************************
 * Inline function definitions
 ***************************************************************************************************
 */

/**
 \api
 ***************************************************************************************************
 * rba_Etks_stLfast - Get current ETK-S Lfast request state.
 *
 * Function returns state of the LFAST request from ETK-S.
 * During handshake the ETK-S communicate via handshake pattern whether is switch to LFAST or not.
 * This state will be stored in non public status variable rba_Etks_Prv_stActive_u8 Bit1 and
 * provided via inline function rba_Etks_stLfast().
 * A calculated value will only return if the uC family JDP is configured.
 * In case of uC IFX the return value is always 0.
 *
 * \param   no parameters used (void)
 * \return  LFAST state (only 8 bit used)
 * \retval  0:    LFAST is not requested
 * \retval  else: LFAST is requested
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE uint32 rba_Etks_stLfast(void);
LOCAL_INLINE uint32 rba_Etks_stLfast(void)
{
	uint8 retval_u8 = 0;
	#ifdef RBA_ETKS_ENABLE
	# if ((RBA_ETKS_LFASTSUPPORT == STD_ON) && (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1))
    retval_u8 = ((rba_Etks_Prv_stActive_u8 & RBA_ETKS_ST_LFAST) >> RBA_ETKS_ST_LFAST_POS);
	# endif
	#endif
	return (retval_u8);
}

/**
 \api
 ***************************************************************************************************
 * rba_Etks_IsActive - Get current ETK-S detection state.
 *
 * Ask if ETK-S is active.
 *
 * \param   no parameters used (void)
 * \return  ETK-S state (only 8 bit used)
 * \retval  0:    no ETK
 * \retval  else: ETK active
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE uint32 rba_Etks_IsActive(void);
LOCAL_INLINE uint32 rba_Etks_IsActive(void)
{
    #ifdef RBA_ETKS_ENABLE
    return (rba_Etks_Prv_stActive_u8 & RBA_ETKS_ST_ETKS);
    #else
    return 0ul;
    #endif
}

/**
 ***************************************************************************************************
 * rba_EtkS_DataFreezeReq_Init - function initializies function pointer of callback function.
 *
 * function initializies function pointer of callback function. This callback function checks is used to
 * to check safety states before start of Data Freeze.
 *
 * \param   (uint32 (*ptr)(void)) - pointer to callback function
 * \return  void
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_EtkS_DataFreezeReq_Init (uint32 (*ptr)(void));
LOCAL_INLINE void rba_EtkS_DataFreezeReq_Init (uint32 (*ptr)(void))
{
    /* set callback function */
    rba_Etks_CheckSafetyFunc_pf = ptr;
}

/*! @} */

/* _RBA_ETKS_INL_H */
#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
