/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/


#ifndef RBA_SYC_CFG_H_
#define RBA_SYC_CFG_H_

#include "Std_Types.h"


/* ==========================
 * General Configuration
 * ==========================
 */
#define RBA_SYC_DEVERRORDETECT 1
#define RBA_SYC_VERSIONINFOAPI 0


/* ==========================
 * ECU Off Time Configuration
 * ==========================
 */
#define RBA_SYC_ECUOFFTIME_MODE_DISABLED 0
#define RBA_SYC_ECUOFFTIME_MODE_ACTIVE   1

#define RBA_SYC_ECUOFFTIME_MODE          RBA_SYC_ECUOFFTIME_MODE_DISABLED



/* ==========================
 * Restart real-time clock
 * ==========================
 */
#define RBA_SYC_RESTART_RTC 0
    



/* ==========================
 * Wakeup Timer Configuration
 * ==========================
 */
#define RBA_SYC_WAKEUPTIMER_MODE_DISABLED 0
#define RBA_SYC_WAKEUPTIMER_MODE_ENABLED  1

#define RBA_SYC_WAKEUPTIMER_MODE          RBA_SYC_WAKEUPTIMER_MODE_DISABLED



/* ================================
 * 5V Undervoltage Configuration
 * ================================
 */



/* ================================
 * Wakeup-Pins Information
 * ================================
 */
// define how many WAK pins of the Stabi shall be used by the example configuration and in the TestCd; CY327 = 3, CJ721 = 1, L9779 = 0
#define RBA_SYC_NUM_WAK_PINS              (3)


/* ================================
 * Prolonger-User Configuration
 * ================================
 */

/* number_of_prolongers= 6
 * number_of_delayers=0
 * number_users_for_bitfields=6 (Prolonger and Delayers can be the same user)
 */
#define RBA_SYC_PROLONGERS_LENGTH   1

#define RBA_SYC_STATES_WAIT_PROLONGERS_LENGTH              RBA_SYC_PROLONGERS_LENGTH
#define RBA_SYC_STATES_POSTDRIVE_PROLONGERS_LENGTH         RBA_SYC_PROLONGERS_LENGTH
#define RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH   RBA_SYC_PROLONGERS_LENGTH

#define RBA_SYC_STATES_WAIT_SCOPE_PROLONGERS_LENGTH        RBA_SYC_PROLONGERS_LENGTH
#define RBA_SYC_STATES_POSTDRIVE_SCOPE_PROLONGERS_LENGTH   RBA_SYC_PROLONGERS_LENGTH
#define RBA_SYC_STATES_GLOBAL_SCOPE_PROLONGERS_LENGTH      RBA_SYC_PROLONGERS_LENGTH


#endif /* RBA_SYC_CFG_H_ */

