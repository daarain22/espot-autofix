/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

/**
 * @file rba_MRly_Diag.h
 * @brief Header for main relay diagnosis
 * @note  This header shall not be included directly! Include rba_MRly.h instead!
 */

#ifndef RBA_MRLY_DIAG_H_
#define RBA_MRLY_DIAG_H_

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */


#include "Std_Types.h"

#include "rba_MRly_Cfg.h"


/**
 * @brief State of main relay sticky diagnosis
 */
typedef enum
{
    rba_MRly_Diag_NotFinished_e = 0,//!< Main relay diagnosis not finished
    rba_MRly_Diag_Finished_e = 1    //!< Main relay diagnosis not finished

} rba_MRly_Diag_StickyDiagStatus_ten;

/* service ids */
#define RBA_MRLY_DIAG_PROC_SERVICE_ID                                  (20)
#define RBA_MRLY_FAULTHANDLER_SERVICE_ID                               (21)
#define RBA_MRLY_DIAG_STK_SHUTDOWNPREPARTION_SERVICE_ID                (22)
#define RBA_MRLY_DIAG_STK_SHUTDOWN_SERVICE_ID                          (23)

#define RBA_MRLY_START_SEC_CODE
#include RBA_MRLY_MEMMAP_H

/*
 ***********************************************************************************************************************
 * Processes
 ***********************************************************************************************************************
 */

FUNC(void, AUTOMATIC) rba_MRly_Diag_Ini(void);
FUNC(void, AUTOMATIC) rba_MRly_Diag_Proc_10ms(void);


/*
 ***********************************************************************************************************************
 * APIs
 ***********************************************************************************************************************
 */

FUNC(rba_MRly_Diag_StickyDiagStatus_ten, AUTOMATIC) rba_MRly_Diag_GetDiagStatus(void);
FUNC(void, AUTOMATIC) rba_MRly_Diag_Stk_ShutDownPreparation(void);
FUNC(void, AUTOMATIC) rba_MRly_Diag_Stk_ShutDown(void);

#define RBA_MRLY_STOP_SEC_CODE
#include RBA_MRLY_MEMMAP_H


#endif /* RBA_MRLY_DIAG_H_ */


/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/

