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


#ifndef RBA_SYC_SCTPMP2_STDACTRVDMON_H
#define RBA_SYC_SCTPMP2_STDACTRVDMON_H

#include "Std_Types.h"


/*
              User Id:  6 (generated)
		    User name:  SCtPmp2_stdactrvdmon
		  Port needed:  false
	  Privileged User:  false
		Allow prolong:  true
		Allow shorten:  true
  MEDC17 APIs enabled:  true
*/

/* MDG1 style APIs */
/* prolong */
extern FUNC(void,    AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestProlong(void);
extern FUNC(void,    AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseProlong(void);
extern FUNC(boolean, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_GetProlongRequest(void);
/* shorten */
extern FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestShorten(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseShorten(void);
extern FUNC(boolean, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_GetShortenRequest(void);


/* MEDC17 style (=individual APIs for each state) APIs */

/* prolong PROLONG sub-state in Wait and PostDrive */
extern FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestProlong_Wait(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseProlong_Wait(void);

extern FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestProlong_PostDrive(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseProlong_PostDrive(void);


/* shorten */
extern FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestShorten_Wait(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseShorten_Wait(void);

extern FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestShorten_PostDrive(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseShorten_PostDrive(void);

/* ignore NWM */
extern FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestIgnoreNetwork_Wait(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseIgnoreNetwork_Wait(void);

extern FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestIgnoreNetwork_PostDrive(void);
extern FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseIgnoreNetwork_PostDrive(void);


#endif

