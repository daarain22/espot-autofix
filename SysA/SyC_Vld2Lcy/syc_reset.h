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
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef SYC_RESET_H_
#define SYC_RESET_H_

/*Mapping of reset IDs*/
#define SWRESET_POWERON_KL15_E              RBA_SYC_RESET_T15
#define SWRESET_POSTDRIVE_E                 RBA_SYC_RESET_RESTART
#define SWRESET_T15RSTSHUTDOWN_E            RBA_SYC_RESET_T15
#define SWRESET_SOFTRESET_SHUTDOWN_E        RBA_SYC_RESET_RESTART
#define SWRESET_SOFTRESET_5VUNDERVOLTAGE_E  RBA_SYC_POWERUNDERVOLTAGE_RSTID_UV_DETECTED
#define SWRESET_UNDERVOLTAGE_E              RBA_SYC_POWERUNDERVOLTAGE_RSTID_RECOVERY_FAILED
#define SWRESET_SOFTRESET_WAKEUP_E          RBA_SYC_RESET_RESTART


#endif /* SYC_RESET_H_ */
