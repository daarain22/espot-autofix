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

#ifndef RBA_SYC_PRV_MEASUREMENTPOINTS_H_
#define RBA_SYC_PRV_MEASUREMENTPOINTS_H_
/**
 * \file rba_SyC_Prv_MeasurementPoints.h
 * \ingroup SysB
 * \brief Measurement Points declaration.
 *
 * @{
 */

#include "Std_Types.h"

#define RBA_SYC_START_SEC_MEASUREMENT_32
#include "rba_SyC_Cfg_MemMap.h"
extern VAR(uint32, AUTOMATIC) rba_SyC_tiBoot_us_MP;                   /// Measurement point to store the time elapsed for BOOT State
extern VAR(uint32, AUTOMATIC) rba_SyC_tiInit_us_MP;                   /// Measurement point to store the time elapsed for INIT State
extern VAR(uint32, AUTOMATIC) rba_SyC_tiWait_10ms_MP;                 /// Measurement point to store the time elapsed for WAIT State
extern VAR(uint32, AUTOMATIC) rba_SyC_tiPrepareDrive_10ms_MP;         /// Measurement point to store the time elapsed for PREPARE DRIVE State
extern VAR(uint32, AUTOMATIC) rba_SyC_tiDrive_10ms_MP;                /// Measurement point to store the time elapsed for DRIVE State
extern VAR(uint32, AUTOMATIC) rba_SyC_tiPostDrive_10ms_MP;            /// Measurement point to store the time elapsed for POST DRIVE State
extern VAR(uint32, AUTOMATIC) rba_SyC_tiPrepareShutdown_10ms_MP;      /// Measurement point to store the time elapsed for PREPARE SHUTDOWN State
extern VAR(uint32, AUTOMATIC) rba_SyC_tiLastShutdown_us_MP;               /// Measurement point to store the time elapsed for Last SHUTDOWN State
#define RBA_SYC_STOP_SEC_MEASUREMENT_32
#include "rba_SyC_Cfg_MemMap.h"

/** @} */

#endif /* RBA_SYC_PRV_MEASUREMENTPOINTS_H_ */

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
