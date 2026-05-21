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


#ifndef RBA_SYC_BKS_H
#define RBA_SYC_BKS_H

#include "Std_Types.h"


/*
              User Id:  1 (generated)
		    User name:  bks
		  Port needed:  false
	  Privileged User:  false
		Allow prolong:  true
		Allow shorten:  true
  MEDC17 APIs enabled:  true
*/

/* MDG1 style APIs */
/* prolong */
extern FUNC(void,    AUTOMATIC) rba_SyC_User_bks_RequestProlong(void);
extern FUNC(void,    AUTOMATIC) rba_SyC_User_bks_ReleaseProlong(void);
extern FUNC(boolean, AUTOMATIC) rba_SyC_User_bks_GetProlongRequest(void);
/* shorten */
extern FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestShorten(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseShorten(void);
extern FUNC(boolean, AUTOMATIC) rba_SyC_User_bks_GetShortenRequest(void);


/* MEDC17 style (=individual APIs for each state) APIs */

/* prolong PROLONG sub-state in Wait and PostDrive */
extern FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestProlong_Wait(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseProlong_Wait(void);

extern FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestProlong_PostDrive(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseProlong_PostDrive(void);


/* shorten */
extern FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestShorten_Wait(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseShorten_Wait(void);

extern FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestShorten_PostDrive(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseShorten_PostDrive(void);

/* ignore NWM */
extern FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestIgnoreNetwork_Wait(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseIgnoreNetwork_Wait(void);

extern FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestIgnoreNetwork_PostDrive(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseIgnoreNetwork_PostDrive(void);


#endif

