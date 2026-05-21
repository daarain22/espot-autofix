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
 * @file rba_MRly_Prv.h
 * @brief Header for privat main relay stuff
 */

#ifndef RBA_MRLY_PRV_H_
#define RBA_MRLY_PRV_H_

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */


#include "Std_Types.h"

#include "rba_MRly_Prv_Ctrl.h"
#include "rba_MRly_Prv_Sens_Measd.h"
#include "rba_MRly_Prv_Sens_Simd.h"
#include "rba_MRly_Prv_Diag.h"
#include "rba_MRly_Types.h"
#include "rba_BswSrv.h" /*rba_BswSrv_uint64*/

#include "rba_MRly_Cfg.h"


/*
 ***********************************************************************************************************************
 * Typedefs
 ***********************************************************************************************************************
 */

#define rba_MRly_Deb_Direction_OkError_e rba_MRly_Deb_DirectionHiLo_e
#define rba_MRly_Deb_Direction_ErrorOk_e rba_MRly_Deb_DirectionLoHi_e

/*
 * @brief Indicating active debounce direction
 */
typedef enum
{
    rba_MRly_Deb_DirectionHiLo_e = 0, //!< Debounce direction high => low  / rba_MRly_Deb_Direction_OkError_e
    rba_MRly_Deb_DirectionLoHi_e = 1  //!< Debounce direction low  => high / rba_MRly_Deb_Direction_ErrorOk_e

}rba_MRly_Deb_Direction_ten;

/*
 * @brief Structure for debounce service
 */
typedef struct
{
    rba_BswSrv_uint64  Val_u64;                //!< Timer [Cpu ticks]
    rba_BswSrv_uint64  DebHiLo_u64;            //!< Debounce time high => low  or ok => error [Cpu ticks]
    rba_BswSrv_uint64  DebLoHi_u64;            //!< Debounce time low  => high or error => ok [Cpu ticks]
    rba_MRly_Deb_Direction_ten DebDirection_e;  //!< Active debounce direction

}rba_MRly_Deb_tst;


/*
***************************************************************************************************
* Debounce features
***************************************************************************************************
*/


#define RBA_MRLY_START_SEC_CODE
#include RBA_MRLY_MEMMAP_H

FUNC(void, AUTOMATIC) rba_MRly_DebStart(rba_MRly_Deb_tst *deb_pst, rba_MRly_Deb_Direction_ten direction_e);
FUNC(boolean, AUTOMATIC) rba_MRly_DebElapsed(const rba_MRly_Deb_tst *const deb_cpcst);
FUNC(void, AUTOMATIC) rba_MRly_DebSetTimes(rba_MRly_Deb_tst *deb_pst, uint32 hiLo_u32, uint32 loHi_u32);

/* Prototype for PostBuild initialization routine */
extern FUNC(void, AUTOMATIC) rba_MRly_PBcfg_Init(const rba_MRly_ConfigType *const PbConfig_cpcst);
/* Prototypes for getting valid configuration */
extern FUNC(rba_MRly_Diag_Cfg_StkBehaviour_ten, AUTOMATIC) rba_MRly_Pbcfg_Get_Diag_StkBehaviour(void);
extern FUNC(rba_MRly_Sens_Cfg_DetecBehaviour_ten, AUTOMATIC) rba_MRly_Pbcfg_Get_Sens_DetectBehaviour(void);
extern FUNC(rba_MRly_Ctrl_Cfg_SwitchBehaviour_ten, AUTOMATIC) rba_MRly_Pbcfg_Get_Ctrl_SwitchBehaviour(void);

#define RBA_MRLY_STOP_SEC_CODE
#include RBA_MRLY_MEMMAP_H

#endif /* RBA_MRLY_PRV_H_ */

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


