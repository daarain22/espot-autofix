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

/*!
 * \rba_comp rba_Etks
 *  @{
 */
/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "rba_Etks.h"
#include "rba_Etks_Prv.h"

/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define RBA_ETKS_START_SEC_CODE
#include "rba_Etks_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief rba_Etks_SetErrorCode - Service function to set an ErrorCode, which is visible in INCA
 * Each error code must also be exported by rba_etks_export.xml to a2l-file
 *
 * \param[in]       ErrorCode_u32: A #define for each ErrorCode could be provided by rba_Etks_cfg.h
 * \return          no return (void)
 ***************************************************************************************************
 */
#ifdef RBA_ETKS_ENABLE
void rba_Etks_SetErrorCode(uint32 ErrorCode_u32)
{
    if (rba_Etks_IsActive() != 0uL)
    {
        rba_Etks_Mailbox_st.ErrorCode_u32 = ErrorCode_u32;
    }
    /* RBA_ETKS_ENABLE */
    return;
}
#endif

#define RBA_ETKS_STOP_SEC_CODE
#include "rba_Etks_MemMap.h"

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
