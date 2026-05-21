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

#ifndef RBA_SYC_PRV_USER_H_
#define RBA_SYC_PRV_USER_H_

/**
 * \file rba_SyC_Prv_User.h
 * \addtogroup rba_SyC_User
 * \brief Internal header of system control.
 *
 * @{
 */

#include "Std_Types.h"
#include "rba_SyC_Cfg.h"
#include "rba_SyC_Environment_Cfg.h"


/* ids of critical sections */
#define RBA_SYC_USER_SECTION_1 1

typedef enum {
    RBA_SYC_USER_REQUESTTYPE_PROLONG        = 0,
    RBA_SYC_USER_REQUESTTYPE_SHORTEN        = 1,
    RBA_SYC_USER_REQUESTTYPE_IGNORENETWORK  = 2,
    RBA_SYC_USER_REQUESTTYPE_DELAY          = 3
} rba_SyC_Prv_User_RequestType_ten;

typedef enum {
    RBA_SYC_USER_REQUESTSCOPE_GLOBAL            = 0,
    RBA_SYC_USER_REQUESTSCOPE_WAIT              = 1,
    RBA_SYC_USER_REQUESTSCOPE_POSTDRIVE         = 2,
    RBA_SYC_USER_REQUESTSCOPE_PREPARESHUTDOWN   = 3
} rba_SyC_Prv_User_RequestScope_ten;



/**
 * \brief Datatype for User-Handling
 */
typedef struct
{
    const uint8 user_id;                         //!< User-Id      (generated)
    const uint8 BitfieldPos_u8;                  //!< Position on Prolongers/Delayers bitfields: Bit 0-2: BitPosition Bit 4-7 ByteNumber    (generated)
    boolean prolong_request;                     //!< TRUE = User requests global prolongation
    boolean shorten_request;                     //!< TRUE = User requests global shorten
    boolean prolong_wait_request;                //!< TRUE = User requests prolongation of Wait
    boolean prolong_postdrive_request;           //!< TRUE = User requests prolongation of PostDrive
    boolean shorten_wait_request;                //!< TRUE = User requests shorten of Wait
    boolean shorten_postdrive_request;           //!< TRUE = User requests shorten of PostDrive
    boolean ignorenetwork_wait_request;          //!< TRUE = User requests to ignore the network management in Wait
    boolean ignorenetwork_postdrive_request;     //!< TRUE = User requests to ignore the network management in PostDrive
    boolean delay_wait_request;                  //!< TRUE = User requests delay of Wait
    boolean delay_prepareshutdown_request;       //!< TRUE = User requests delay of PrepareShutdown
    boolean delay_postdrive_request;             //!< TRUE = User requests delay of PostDrive
} rba_SyC_Prv_User_tst;


/* configuration data */
extern rba_SyC_Prv_User_tst* const rba_SyC_User_AllUsers_acpst[];              // generated list of users
extern const uint16                  rba_SyC_User_NumberOfUsers_u16;              // generated number of users
extern  uint16  rba_SyC_User_NumberOfProlongRequests_u16;                         //Number of Prolong Requests
extern  uint16  rba_SyC_User_NumberOfPrivilegedProlongRequests_u16;               //Number of Privileged Prolong Requests
extern  uint16  rba_SyC_User_NumberOfShortenRequests_u16;                         //Number of Shorten Requests
extern  uint16  rba_SyC_User_NumberOfPrivilegedShortenRequests_u16;               //Number of Privileged Shorten Requests
extern  uint16  rba_SyC_User_NumberOfPostdriveProlongRequests_u16;                //Number of ProlongPostdrive Requests
extern  uint16  rba_SyC_User_NumberOfPrivilegedPostdriveProlongRequests_u16;      //Number of Privileged Prolong Postdrive Requests
extern  uint16  rba_SyC_User_NumberOfPostdriveShortenRequests_u16;                //Number of Postdrive Shorten Requests
extern  uint16  rba_SyC_User_NumberOfPrivilegedPostdriveShortenRequests_u16;      //Number of Privileged Postdrive Shorten Requests
extern  uint16  rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16;          //Number of Postdrive IgnoreNetwork Requests
extern  uint16  rba_SyC_User_NumberOfWaitProlongRequests_u16;                     //Number of ProlongWait Requests
extern  uint16  rba_SyC_User_NumberOfPrivilegedWaitProlongRequests_u16;           //Number of Privileged ProlongWait Requests
extern  uint16  rba_SyC_User_NumberOfWaitShortenRequests_u16;                     //Number of WaitShorten Requests
extern  uint16  rba_SyC_User_NumberOfPrivilegedWaitShortenRequests_u16;           //Number of Privileged waitShorten Requests
extern  uint16  rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16;               //Number of WaitIgnoreNetwork Requests

extern  uint16  rba_SyC_User_NumberOfWaitDelayRequests_u16;                       //Number of DelayWait Requests
extern  uint16  rba_SyC_User_NumberOfPrivilegedWaitDelayRequests_u16;             //Number of Privileged DelayWait Requests
extern  uint16  rba_SyC_User_NumberOfPrepareShutdownDelayRequests_u16;            //Number of DelayPrepareShutdown Requests
extern  uint16  rba_SyC_User_NumberOfPrivilegedPrepareShutdownDelayRequests_u16;  //Number of Privileged DelayPrepareShutdown Requests
extern  uint16  rba_SyC_User_NumberOfPostdriveDelayRequests_u16;                  //Number of DelayPostdrive Requests
extern  uint16  rba_SyC_User_NumberOfPrivilegedPostdriveDelayRequests_u16;        //Number of Privileged DelayPostdrive Requests


/* internal APIs for state-machine */
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyProlong(void);
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyShorten(void);

FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyWaitProlong(void);
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyWaitDelay(void);
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyWaitShorten(void);
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyWaitIgnoreNetwork(void);

FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyPostDriveProlong(void);
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyPostDriveDelay(void);
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyPostDriveShorten(void);
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyPostDriveIgnoreNetwork(void);

FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyPrepareShutdownDelay(void);

#if(RBA_SYC_USER_API_VERSION == 2)
/* internal User-APIs */
void rba_SyC_Prv_User_RequestProlong(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_ReleaseProlong(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_RequestShorten(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_ReleaseShorten(uint16 user_id_u16, boolean privileged_b);

void rba_SyC_Prv_User_RequestProlong_Wait(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_ReleaseProlong_Wait(uint16 user_id_u16, boolean privileged_b);

void rba_SyC_Prv_User_RequestProlong_PostDrive(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_ReleaseProlong_PostDrive(uint16 user_id_u16, boolean privileged_b);

void rba_SyC_Prv_User_RequestDelay_Wait(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_ReleaseDelay_Wait(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_RequestDelay_PrepareShutdown(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_ReleaseDelay_PrepareShutdown(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_RequestDelay_PostDrive(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_ReleaseDelay_PostDrive(uint16 user_id_u16, boolean privileged_b);

void rba_SyC_Prv_User_RequestShorten_Wait(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_ReleaseShorten_Wait(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_RequestShorten_PostDrive(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_ReleaseShorten_PostDrive(uint16 user_id_u16, boolean privileged_b);

void rba_SyC_Prv_User_RequestIgnoreNetwork_Wait(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_ReleaseIgnoreNetwork_Wait(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_RequestIgnoreNetwork_PostDrive(uint16 user_id_u16, boolean privileged_b);
void rba_SyC_Prv_User_ReleaseIgnoreNetwork_PostDrive(uint16 user_id_u16, boolean privileged_b);
#endif


/** @} */

#endif /* RBA_SYC_USER_H_ */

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
