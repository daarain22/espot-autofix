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


#ifndef RBA_SYC_COENG_STENG_H
#define RBA_SYC_COENG_STENG_H

#include "Std_Types.h"


/*
              User Id:  2 (generated)
		    User name:  coeng_steng
		  Port needed:  false
	  Privileged User:  false
		Allow prolong:  true
		Allow shorten:  false
  MEDC17 APIs enabled:  true
*/

/* MDG1 style APIs */
/* prolong */
extern FUNC(void,    AUTOMATIC) rba_SyC_User_coeng_steng_RequestProlong(void);
extern FUNC(void,    AUTOMATIC) rba_SyC_User_coeng_steng_ReleaseProlong(void);
extern FUNC(boolean, AUTOMATIC) rba_SyC_User_coeng_steng_GetProlongRequest(void);


/* MEDC17 style (=individual APIs for each state) APIs */

/* prolong PROLONG sub-state in Wait and PostDrive */
extern FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_RequestProlong_Wait(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_ReleaseProlong_Wait(void);

extern FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_RequestProlong_PostDrive(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_ReleaseProlong_PostDrive(void);




#endif

