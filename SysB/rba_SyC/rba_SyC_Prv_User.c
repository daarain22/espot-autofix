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
 * \file rba_SyC_Prv_User.c
 * \addtogroup rba_SyC_User
 * \brief Internal source of system control.
 *
 * @{
 */
#include "Std_Types.h"
#include "rba_SyC_Prv_User.h"
#include "rba_SyC_Cfg.h"
#include "rba_SyC_Cfg_SchM.h"
#include "rba_SyC_Environment_Cfg.h"

#define RBA_SYC_START_SEC_VAR_CLEARED_16
#include "rba_SyC_Cfg_MemMap.h"
uint16  rba_SyC_User_NumberOfProlongRequests_u16;                         //Number of Prolong Requests
uint16  rba_SyC_User_NumberOfPrivilegedProlongRequests_u16;               //Number of Privileged Prolong Requests
uint16  rba_SyC_User_NumberOfShortenRequests_u16;                         //Number of Shorten Requests
uint16  rba_SyC_User_NumberOfPrivilegedShortenRequests_u16;               //Number of Privileged Shorten Requests
uint16  rba_SyC_User_NumberOfPostdriveProlongRequests_u16;                //Number of Postdrive Prolong Requests
uint16  rba_SyC_User_NumberOfPrivilegedPostdriveProlongRequests_u16;      //Number of Privileged Prolong Postdrive Requests
uint16  rba_SyC_User_NumberOfPostdriveShortenRequests_u16;                //Number of Postdrive Shorten Requests
uint16  rba_SyC_User_NumberOfPrivilegedPostdriveShortenRequests_u16;      //Number of Privileged Postdrive Shorten Requests
uint16  rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16;          //Number of Postdrive IgnoreNetwork Requests
uint16  rba_SyC_User_NumberOfWaitProlongRequests_u16;                     //Number of Wait Prolong Requests
uint16  rba_SyC_User_NumberOfPrivilegedWaitProlongRequests_u16;           //Number of Privileged Wait Prolong Requests
uint16  rba_SyC_User_NumberOfWaitShortenRequests_u16;                     //Number of Wait Shorten Requests
uint16  rba_SyC_User_NumberOfPrivilegedWaitShortenRequests_u16;           //Number of Privileged Wait Shorten Requests
uint16  rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16;               //Number of Wait IgnoreNetwork Requests

uint16  rba_SyC_User_NumberOfWaitDelayRequests_u16;                       //Number of DelayWait Requests
uint16  rba_SyC_User_NumberOfPrivilegedWaitDelayRequests_u16;             //Number of Privileged DelayWait Requests
uint16  rba_SyC_User_NumberOfPrepareShutdownDelayRequests_u16;            //Number of DelayPrepareShutdown Requests
uint16  rba_SyC_User_NumberOfPrivilegedPrepareShutdownDelayRequests_u16;  //Number of Privileged DelayPrepareShutdown Requests
uint16  rba_SyC_User_NumberOfPostdriveDelayRequests_u16;                  //Number of DelayPostdrive Requests
uint16  rba_SyC_User_NumberOfPrivilegedPostdriveDelayRequests_u16;        //Number of Privileged DelayPostdrive Requests
#define RBA_SYC_STOP_SEC_VAR_CLEARED_16
#include "rba_SyC_Cfg_MemMap.h"


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

#if(RBA_SYC_USER_API_VERSION == 2)
/*
 * global scope APIs
 */

/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_RequestProlong(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->prolong_request != TRUE)
    {
        user_cpst->prolong_request = TRUE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedProlongRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfProlongRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}

/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_ReleaseProlong(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->prolong_request == TRUE)
    {
        user_cpst->prolong_request = FALSE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedProlongRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfProlongRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}

/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_RequestShorten(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->shorten_request != TRUE)
    {
        user_cpst->shorten_request = TRUE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedShortenRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfShortenRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}

/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_ReleaseShorten(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->shorten_request == TRUE)
    {
        user_cpst->shorten_request = FALSE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedShortenRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfShortenRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}


/*
 * wait scope prolong APIs
 */
/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_RequestProlong_Wait(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->prolong_wait_request != TRUE)
    {
        user_cpst->prolong_wait_request = TRUE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedWaitProlongRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfWaitProlongRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}

/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_ReleaseProlong_Wait(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->prolong_wait_request == TRUE)
    {
        user_cpst->prolong_wait_request = FALSE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedWaitProlongRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfWaitProlongRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}


/*
 * postdrive scope prolong APIs
 */
/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_RequestProlong_PostDrive(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->prolong_postdrive_request != TRUE)
    {
        user_cpst->prolong_postdrive_request = TRUE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedPostdriveProlongRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPostdriveProlongRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}

/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_ReleaseProlong_PostDrive(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->prolong_postdrive_request == TRUE)
    {
        user_cpst->prolong_postdrive_request = FALSE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedPostdriveProlongRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPostdriveProlongRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}


/*
 * wait scope delay APIs
 */
/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_RequestDelay_Wait(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->delay_wait_request != TRUE)
    {
        user_cpst->delay_wait_request = TRUE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedWaitDelayRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfWaitDelayRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}

/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_ReleaseDelay_Wait(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->delay_wait_request == TRUE)
    {
        user_cpst->delay_wait_request = FALSE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedWaitDelayRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfWaitDelayRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}


/*
 * postdrive scope delay APIs
 */
/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_RequestDelay_PostDrive(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->delay_postdrive_request != TRUE)
    {
        user_cpst->delay_postdrive_request = TRUE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedPostdriveDelayRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPostdriveDelayRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}

/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_ReleaseDelay_PostDrive(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->delay_postdrive_request == TRUE)
    {
        user_cpst->delay_postdrive_request = FALSE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedPostdriveDelayRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPostdriveDelayRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}


/*
 * prepareshutdown scope delay APIs
 */
/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_RequestDelay_PrepareShutdown(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->delay_prepareshutdown_request != TRUE)
    {
        user_cpst->delay_prepareshutdown_request = TRUE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedPrepareShutdownDelayRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrepareShutdownDelayRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}

/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_ReleaseDelay_PrepareShutdown(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->delay_prepareshutdown_request == TRUE)
    {
        user_cpst->delay_prepareshutdown_request = FALSE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedPrepareShutdownDelayRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrepareShutdownDelayRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}


/*
 * wait scope shorten APIs
 */
/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_RequestShorten_Wait(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->shorten_wait_request != TRUE)
    {
        user_cpst->shorten_wait_request = TRUE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedWaitShortenRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfWaitShortenRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}

/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_ReleaseShorten_Wait(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->shorten_wait_request == TRUE)
    {
        user_cpst->shorten_wait_request = FALSE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedWaitShortenRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfWaitShortenRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}


/*
 * postdrive scope shorten APIs
 */
/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_RequestShorten_PostDrive(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->shorten_postdrive_request != TRUE)
    {
        user_cpst->shorten_postdrive_request = TRUE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedPostdriveShortenRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPostdriveShortenRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}

/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_ReleaseShorten_PostDrive(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->shorten_postdrive_request == TRUE)
    {
        user_cpst->shorten_postdrive_request = FALSE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPrivilegedPostdriveShortenRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPostdriveShortenRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}


/*
 * wait scope ignore nwm APIs
 */
/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_RequestIgnoreNetwork_Wait(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->ignorenetwork_wait_request != TRUE)
    {
        user_cpst->ignorenetwork_wait_request = TRUE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}

/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_ReleaseIgnoreNetwork_Wait(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->ignorenetwork_wait_request == TRUE)
    {
        user_cpst->ignorenetwork_wait_request = FALSE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}


/*
 * postdrive scope ignore nwm APIs
 */
/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_RequestIgnoreNetwork_PostDrive(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->ignorenetwork_postdrive_request != TRUE)
    {
        user_cpst->ignorenetwork_postdrive_request = TRUE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16++;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}

/**
 * Internal User-API to be called by generated User-APIs.
 * @param user_id_u16
 * @param privileged_b
 */
void rba_SyC_Prv_User_ReleaseIgnoreNetwork_PostDrive(uint16 user_id_u16, boolean privileged_b)
{
    rba_SyC_Prv_User_tst* const user_cpst = rba_SyC_User_AllUsers_acpst[user_id_u16];

    if(user_cpst->ignorenetwork_postdrive_request == TRUE)
    {
        user_cpst->ignorenetwork_postdrive_request = FALSE;
        if(privileged_b == TRUE)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
        else
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16--;
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        }
    }
}

#endif //#if(RBA_SYC_USER_API_VERSION == 2)

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
