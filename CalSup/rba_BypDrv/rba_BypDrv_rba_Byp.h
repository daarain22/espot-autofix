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

#ifndef RBA_BYPDRV_RBA_BYP_H
#define RBA_BYPDRV_RBA_BYP_H


//#include "rba_BypDrv_Cfg_rba_Byp.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#include "rba_Reset.h"

#define rba_BypDrv_SWResetRequest(x) rba_Reset_Request(RBA_RESET_RBA_BYP_E, RBA_RESET_RBA_BYP_FINISH_E, (uint32)(x))

#define RBA_BYPDRV_IS_INI  1uL
#define RBA_BYPDRV_NO_INI  0uL


/*
 ***************************************************************************************************
 * Types
 ***************************************************************************************************
 */
/* Used for stEnable_en */
typedef enum
{
    rba_BypDrv_Inactive_e,
    rba_BypDrv_Active_e,
    rba_BypDrv_Waiting_e
} rba_BypDrv_stEnable_ten;


/* Used for rba_BypEtk_Enable_C and rba_BypInt_Enable_C */
typedef enum
{
    rba_BypDrv_Disable_e,
    rba_BypDrv_EnableNow_e,
    rba_BypDrv_EnableAlways_e,
    rba_BypDrv_EnableAfterReset_e
} rba_BypDrv_Enable_ten;



/* Meaning of Bit Position in rba_Byp_stEcuGlobal */
typedef enum
{
    // Etk
    rba_BypDrv_stPosEtk_e         = 2,
    rba_BypDrv_stPosEtkActive_e   = rba_BypDrv_stPosEtk_e,
    rba_BypDrv_stPosEtkWaiting_e  = 3,

    // Int
    rba_BypDrv_stPosInt_e         = 4,
    rba_BypDrv_stPosIntActive_e   = rba_BypDrv_stPosInt_e,
    rba_BypDrv_stPosIntWaiting_e  = 5,

    // Xcp
    rba_BypDrv_stPosXcp_e         = 6,
    rba_BypDrv_stPosXcpActive_e   = rba_BypDrv_stPosXcp_e,
    rba_BypDrv_stPosXcpWaiting_e  = 7
} rba_BypDrv_stEcuGlobal_ten;




/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


/* Variables */

/* Functions */



/* RBA_BYPDRV_RBA_BYP_H */
#endif


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
