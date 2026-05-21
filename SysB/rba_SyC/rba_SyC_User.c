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
 * \rba_comp rba_SyC_User
 * \ingroup rba_SyC
 * \brief Implementation of system control's User Handling
 *  @{
 */


#include "Std_Types.h"

#include "rba_SyC_Prv.h"

#include "rba_SyC.h"
#include "rba_SyC_User.h"
#include "rba_SyC_Prv_User.h"
#include "rba_SyC_Cfg_SchM.h"

#include "rba_SyC_Cfg.h"
/* check configuration */
#ifndef RBA_SYC_DEVERRORDETECT
    #error rba_SyC: configuration of RBA_SYC_DEVERRORDETECT is not available
#endif

#if (RBA_SYC_DEVERRORDETECT == 1)
#include "Det.h"

// service id (for this static function)
#define RBA_SYC_USER_GETANYREQUEST_SERVICE_ID                  (0)

// error ids
#define RBA_SYC_USER_GETANYREQUEST_ERROR_INDEX_OVERFLOW        (0)           /// User-Handling: Index overflow
#define RBA_SYC_USER_GETANYREQUEST_ERROR_INVALID_REQUESTTYPE   (1)           /// User-Handling: Invalid request type
#define RBA_SYC_USER_GETANYREQUEST_ERROR_INVALID_SCOPE         (2)           /// User-Handling: Invalid scope

#endif


#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_WaitScope_Prolongers[RBA_SYC_STATES_WAIT_SCOPE_PROLONGERS_LENGTH];                        // Prolongers of Wait Scope
VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_PostDriveScope_Prolongers[RBA_SYC_STATES_POSTDRIVE_SCOPE_PROLONGERS_LENGTH];              // Prolongers of PostDrive Scope
VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_GlobalScope_Prolongers[RBA_SYC_STATES_GLOBAL_SCOPE_PROLONGERS_LENGTH];                    // Prolongers of Global Scope

VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_WaitScope_Delayers[RBA_SYC_STATES_WAIT_SCOPE_PROLONGERS_LENGTH];                          // Delayers of Wait Scope
VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_PostDriveScope_Delayers[RBA_SYC_STATES_POSTDRIVE_SCOPE_PROLONGERS_LENGTH];                // Delayers of PostDrive Scope
VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_PrepareShutdownScope_Delayers[RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH];          // Delayers of Global Scope


static VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_Temp_WaitScope_Prolongers[RBA_SYC_STATES_WAIT_SCOPE_PROLONGERS_LENGTH];              // Temporary variable to hold Wait Scope prolongers
static VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_Temp_PostDriveScope_Prolongers[RBA_SYC_STATES_POSTDRIVE_SCOPE_PROLONGERS_LENGTH];    // Temporary variable to hold PostDrive Scope prolongers
static VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_Temp_GlobalScope_Prolongers[RBA_SYC_STATES_GLOBAL_SCOPE_PROLONGERS_LENGTH];          // Temporary variable to hold Global Scope prolongers

static VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_Temp_WaitScope_Delayers[RBA_SYC_STATES_WAIT_SCOPE_PROLONGERS_LENGTH];                  // Temporary variable to hold Wait Scope delayers
static VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_Temp_PostDriveScope_Delayers[RBA_SYC_STATES_POSTDRIVE_SCOPE_PROLONGERS_LENGTH];        // Temporary variable to hold PostDrive Scope delayers
static VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_Temp_PrepareShutdownScope_Delayers[RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH];  // Temporary variable to hold Global Scope delayers
#endif
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Measurement Points
 ***************************************************************************************************
 */

#define RBA_SYC_START_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_WaitScope_Prolongers_MP[RBA_SYC_STATES_WAIT_SCOPE_PROLONGERS_LENGTH];                        //  Measurement point for Wait Scope Prolongers
VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_PostDriveScope_Prolongers_MP[RBA_SYC_STATES_POSTDRIVE_SCOPE_PROLONGERS_LENGTH];              //  Measurement point for PostDrive Scope Prolongers
VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_GlobalScope_Prolongers_MP[RBA_SYC_STATES_GLOBAL_SCOPE_PROLONGERS_LENGTH];                    //  Measurement point for Global Scope Prolongers

VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_WaitScope_Delayers_MP[RBA_SYC_STATES_WAIT_SCOPE_PROLONGERS_LENGTH];                          //  Measurement point for Wait Scope Delayers
VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_PostDriveScope_Delayers_MP[RBA_SYC_STATES_POSTDRIVE_SCOPE_PROLONGERS_LENGTH];                //  Measurement point for PostDrive Scope Delayers
VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_PrepareShutdownScope_Delayers_MP[RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH];          //  Measurement point for PrepareShutdown Delayers
#endif
#define RBA_SYC_STOP_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/* prototypes of internal functions */
static FUNC(boolean, rba_SyC_CODE) rba_SyC_User_Prv_GetAnyRequest(rba_SyC_Prv_User_RequestScope_ten scope, rba_SyC_Prv_User_RequestType_ten type);
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
static FUNC(void, AUTOMATIC) rba_SyC_User_Prv_UpdateProlongers(rba_SyC_User_Scope_Prolongers_ten Scope_u8);
#endif
static FUNC(void, AUTOMATIC) rba_SyC_User_Prv_UpdateMeasurementPoints(void);
static FUNC(boolean, AUTOMATIC) rba_SyC_User_Prv_HandleGlobalShortenRequest(void);
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
static FUNC(void, AUTOMATIC) rba_SyC_User_Prv_UpdateProlongers_PutBit(rba_SyC_User_Scope_Prolongers_t* dest_bitfield_ptr, uint8 BitfieldPos_u8, boolean request_b);
#endif

static FUNC(boolean, AUTOMATIC) rba_SyC_User_Prv_GetAnyRequest_PrepareShutdownScope(rba_SyC_Prv_User_RequestType_ten type);
static FUNC(boolean, AUTOMATIC) rba_SyC_User_Prv_GetAnyRequest_PostDriveScope(rba_SyC_Prv_User_RequestType_ten type);
static FUNC(boolean, AUTOMATIC) rba_SyC_User_Prv_GetAnyRequest_WaitScope(rba_SyC_Prv_User_RequestType_ten type);
static FUNC(boolean, AUTOMATIC) rba_SyC_User_Prv_GetAnyRequest_GlobalScope(rba_SyC_Prv_User_RequestType_ten type);



// Write data to measurement point
static void rba_SyC_User_Prv_UpdateMeasurementPoints(void)
{
    uint8 idxValue_u8 = 0;                                // iteration counter for total number of users

    /* Update of Measurement Points */
    for(idxValue_u8 = 0; idxValue_u8 < RBA_SYC_PROLONGERS_LENGTH; idxValue_u8++)
    {
        rba_SyC_User_WaitScope_Prolongers_MP[idxValue_u8] = rba_SyC_User_WaitScope_Prolongers[idxValue_u8];
        rba_SyC_User_PostDriveScope_Prolongers_MP[idxValue_u8] = rba_SyC_User_PostDriveScope_Prolongers[idxValue_u8];
        rba_SyC_User_GlobalScope_Prolongers_MP[idxValue_u8] = rba_SyC_User_GlobalScope_Prolongers[idxValue_u8];
    }
    for(idxValue_u8 = 0; idxValue_u8 < RBA_SYC_PROLONGERS_LENGTH; idxValue_u8++)
    {
        rba_SyC_User_WaitScope_Delayers_MP[idxValue_u8] = rba_SyC_User_WaitScope_Delayers[idxValue_u8] ;
        rba_SyC_User_PostDriveScope_Delayers_MP[idxValue_u8] = rba_SyC_User_PostDriveScope_Delayers[idxValue_u8];
        rba_SyC_User_PrepareShutdownScope_Delayers_MP[idxValue_u8] = rba_SyC_User_PrepareShutdownScope_Delayers[idxValue_u8];
    }
}

// Handle request for Global Shorten
static boolean rba_SyC_User_Prv_HandleGlobalShortenRequest(void)
{
    /* variables */
    boolean                                             request;

    VAR(rba_SyC_States_States_ten, AUTOMATIC)           state;
    VAR(rba_SyC_States_PostDrive_States_ten, AUTOMATIC) substate_postdrive;
    VAR(rba_SyC_States_Wait_States_ten, AUTOMATIC)      substate_wait;

    uint16  NumberOfShortenRequests_u16;
    uint16  NumberOfPrivilegedProlongRequests_u16;
    uint16  NumberOfPrivilegedShortenRequests_u16;
    uint16  NumberOfPrivilegedWaitProlongRequests_u16;
    uint16  NumberOfPrivilegedPostdriveProlongRequests_u16;
    uint16  NumberOfPrivilegedPostdriveDelayRequests_u16;
    uint16  NumberOfPrivilegedWaitDelayRequests_u16;
    uint16  NumberOfPrivilegedPrepareShutdownDelayRequests_u16;

    /* get internal data*/
    RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    {
          NumberOfShortenRequests_u16                       =   rba_SyC_User_NumberOfShortenRequests_u16;
          NumberOfPrivilegedProlongRequests_u16             =   rba_SyC_User_NumberOfPrivilegedProlongRequests_u16;
          NumberOfPrivilegedShortenRequests_u16             =   rba_SyC_User_NumberOfPrivilegedShortenRequests_u16;
          NumberOfPrivilegedWaitProlongRequests_u16         =   rba_SyC_User_NumberOfPrivilegedWaitProlongRequests_u16;
          NumberOfPrivilegedPostdriveProlongRequests_u16    =   rba_SyC_User_NumberOfPrivilegedPostdriveProlongRequests_u16;
          NumberOfPrivilegedPostdriveDelayRequests_u16      =   rba_SyC_User_NumberOfPrivilegedPostdriveDelayRequests_u16;
          NumberOfPrivilegedWaitDelayRequests_u16           =   rba_SyC_User_NumberOfPrivilegedWaitDelayRequests_u16;
          NumberOfPrivilegedPrepareShutdownDelayRequests_u16=   rba_SyC_User_NumberOfPrivilegedPrepareShutdownDelayRequests_u16;
    }
    RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);


    /* get external data */
    state = rba_SyC_States_GetCurrentState();

    /* default statements */
    request = FALSE;

    /* calculation */
    if(state == RBA_SYC_STATES_POSTDRIVE)
    {
        /* get external data */
        substate_postdrive = rba_SyC_States_PostDrive_GetState();

        if(substate_postdrive == RBA_SYC_STATES_POSTDRIVE_PROLONG)
        {
            if(   (    (NumberOfShortenRequests_u16                     > 0)
                    && (NumberOfPrivilegedProlongRequests_u16          == 0)
                    && (NumberOfPrivilegedPostdriveProlongRequests_u16 == 0)
                  )
                ||     (NumberOfPrivilegedShortenRequests_u16           > 0)
               )
            {
                request =   TRUE;
            }

        }
        /* substate_postdrive == RBA_SYC_STATES_POSTDRIVE_DELAY */
        else
        {
            if(   (    (NumberOfShortenRequests_u16                     > 0)
                    && (NumberOfPrivilegedProlongRequests_u16          == 0)
                    && (NumberOfPrivilegedPostdriveDelayRequests_u16   == 0)
                   )
                ||     (NumberOfPrivilegedShortenRequests_u16  > 0)
              )
            {
                request =   TRUE;
            }
        }

    }
    else if (state == RBA_SYC_STATES_WAIT)
    {
        /* get external data */
        substate_wait = rba_SyC_States_Wait_GetState();

        if(substate_wait == RBA_SYC_STATES_WAIT_PROLONG)
        {
            if(  (    (NumberOfShortenRequests_u16                > 0)
                   && (NumberOfPrivilegedProlongRequests_u16     == 0)
                   && (NumberOfPrivilegedWaitProlongRequests_u16 == 0)
                  )
               ||     (NumberOfPrivilegedShortenRequests_u16      > 0)
              )
            {
                request =   TRUE;
            }

        }
        /* substate_wait == RBA_SYC_STATES_WAIT_DELAY */
        else
        {
            if(  (     (NumberOfShortenRequests_u16            > 0)
                    && (NumberOfPrivilegedProlongRequests_u16 == 0)
                    && (NumberOfPrivilegedWaitDelayRequests_u16 == 0)
                  )
                ||     (NumberOfPrivilegedShortenRequests_u16  > 0)
               )
            {
                request =   TRUE;
            }
        }

    }
    /* state = RBA_SYC_STATES_PREPARESHUTDOWN */
    else
    {
        /* sub-state = RBA_SYC_STATES_PREPARESHUTDOWN_DELAY */
        if(    (    (NumberOfShortenRequests_u16                         > 0)
                 && (NumberOfPrivilegedProlongRequests_u16              == 0)
                 && (NumberOfPrivilegedPrepareShutdownDelayRequests_u16 == 0)
               )
            ||      (NumberOfPrivilegedShortenRequests_u16  > 0)
           )
        {
            request =   TRUE;
        }
    }

    return request;
}


/**
 * \brief User-API to ask if at least one prolong request is active
 *
 * \rba_service_id 100
 * \rba_reentrant
 * \rba_sync
 *
 * \retval TRUE at least one request is active
 * \retval FALSE no request is active
 *
 * \par Description:
 * API to ask if at least one prolong request is active.
 */
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyProlong(void)
{
    return rba_SyC_User_Prv_GetAnyRequest(RBA_SYC_USER_REQUESTSCOPE_GLOBAL, RBA_SYC_USER_REQUESTTYPE_PROLONG);
}


/**
 * \brief User-API to ask if at least one shorten request is active
 *
 * \rba_service_id 101
 * \rba_reentrant
 * \rba_sync
 *
 * \retval TRUE at least one request is active
 * \retval FALSE no request is active
 *
 *  \par Description:
 *  API to ask if at least one shorten request is active
 */
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyShorten(void)
{
    return rba_SyC_User_Prv_GetAnyRequest(RBA_SYC_USER_REQUESTSCOPE_GLOBAL, RBA_SYC_USER_REQUESTTYPE_SHORTEN);
}


/* ------------ MEDC17 compatibility ------------ */

/**
 * \brief User-API to ask if at least one prolong request for state Wait is active
 *
 * \rba_service_id 102
 * \rba_reentrant
 * \rba_sync
 *
 * \retval TRUE at least one request is active
 * \retval FALSE no request is active
 *
 *  \par Description:
 *  API to ask if at least one prolong request for state Wait is active
 */
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyWaitProlong(void)
{
    return rba_SyC_User_Prv_GetAnyRequest(RBA_SYC_USER_REQUESTSCOPE_WAIT, RBA_SYC_USER_REQUESTTYPE_PROLONG);
}


/**
 * \brief User-API to ask if at least one delay request for state Wait is active
 *
 * \rba_service_id 113
 * \rba_reentrant
 * \rba_sync
 *
 * \retval TRUE at least one request is active
 * \retval FALSE no request is active
 *
 *  \par Description:
 *  API to ask if at least one delay request for state Wait is active
 */
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyWaitDelay(void)
{
    return rba_SyC_User_Prv_GetAnyRequest(RBA_SYC_USER_REQUESTSCOPE_WAIT, RBA_SYC_USER_REQUESTTYPE_DELAY);
}


/**
 * \brief User-API to ask if at least one shorten request for state Wait is active
 *
 * \rba_service_id 103
 * \rba_reentrant
 * \rba_sync
 *
 * \retval TRUE at least one request is active
 * \retval FALSE no request is active
 *
 *  \par Description:
 *  API to ask if at least one shorten request for state Wait is active
 */
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyWaitShorten(void)
{
    return rba_SyC_User_Prv_GetAnyRequest(RBA_SYC_USER_REQUESTSCOPE_WAIT, RBA_SYC_USER_REQUESTTYPE_SHORTEN);
}


/**
 * \brief User-API to ask if at least one ignore network request for state Wait is active
 *
 * \rba_service_id 104
 * \rba_reentrant
 * \rba_sync
 *
 * \retval TRUE at least one request is active
 * \retval FALSE no request is active
 *
 *  \par Description:
 *  API to ask if at least one ignore network request for state Wait is active
 */
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyWaitIgnoreNetwork(void)
{
    return rba_SyC_User_Prv_GetAnyRequest(RBA_SYC_USER_REQUESTSCOPE_WAIT, RBA_SYC_USER_REQUESTTYPE_IGNORENETWORK);
}


/**
 * \brief User-API to ask if at least one prolong request for state PostDrive is active
 *
 * \rba_service_id 105
 * \rba_reentrant
 * \rba_sync
 *
 * \retval TRUE at least one request is active
 * \retval FALSE no request is active
 *
 *  \par Description:
 *  API to ask if at least one prolong request for state PostDrive is active
 */
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyPostDriveProlong(void)
{
    return rba_SyC_User_Prv_GetAnyRequest(RBA_SYC_USER_REQUESTSCOPE_POSTDRIVE, RBA_SYC_USER_REQUESTTYPE_PROLONG);
}


/**
 * \brief User-API to ask if at least one delay request for state PostDrive is active
 *
 * \rba_service_id 114
 * \rba_reentrant
 * \rba_sync
 *
 * \retval TRUE at least one request is active
 * \retval FALSE no request is active
 *
 *  \par Description:
 *  API to ask if at least one delay request for state PostDrive is active
 */
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyPostDriveDelay(void)
{
    return rba_SyC_User_Prv_GetAnyRequest(RBA_SYC_USER_REQUESTSCOPE_POSTDRIVE, RBA_SYC_USER_REQUESTTYPE_DELAY);
}


/**
 * \brief User-API to ask if at least one shorten request for state PostDrive is active
 *
 * \rba_service_id 106
 * \rba_reentrant
 * \rba_sync
 *
 * \retval TRUE at least one request is active
 * \retval FALSE no request is active
 *
 *  \par Description:
 *  API to ask if at least one shorten request for state PostDrive is active
 */
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyPostDriveShorten(void)
{
    return rba_SyC_User_Prv_GetAnyRequest(RBA_SYC_USER_REQUESTSCOPE_POSTDRIVE, RBA_SYC_USER_REQUESTTYPE_SHORTEN);
}


/**
 * \brief User-API to ask if at least one ignore network request for state PostDrive is active
 *
 * \rba_service_id 107
 * \rba_reentrant
 * \rba_sync
 *
 * \retval TRUE at least one request is active
 * \retval FALSE no request is active
 *
 *  \par Description:
 *  API to ask if at least one ignore network request for state PostDrive is active
 */
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyPostDriveIgnoreNetwork(void)
{
    return rba_SyC_User_Prv_GetAnyRequest(RBA_SYC_USER_REQUESTSCOPE_POSTDRIVE, RBA_SYC_USER_REQUESTTYPE_IGNORENETWORK);
}


/**
 * \brief User-API to ask if at least one delay request for state PrepareShutdown is active
 *
 * \rba_service_id 115
 * \rba_reentrant
 * \rba_sync
 *
 * \retval TRUE at least one request is active
 * \retval FALSE no request is active
 *
 *  \par Description:
 *  API to ask if at least one delay request for state PrepareShutdown is active
 */
FUNC(boolean, rba_SyC_CODE) rba_SyC_Prv_User_GetAnyPrepareShutdownDelay(void)
{
    return rba_SyC_User_Prv_GetAnyRequest(RBA_SYC_USER_REQUESTSCOPE_PREPARESHUTDOWN, RBA_SYC_USER_REQUESTTYPE_DELAY);
}


/**
 * \brief Process User module cyclically.
 *
 * \rba_service_id 108
 * \rba_notreentrant
 * \rba_async
 *
 * \par Description:
 * Main processing of the User Handling.
 * \internal Must be scheduled every 10 miliseconds.
 */

FUNC (void, AUTOMATIC) rba_SyC_User_MainFunction(void)
{
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
    // Update Wait Scope Prolongers
    rba_SyC_User_Prv_UpdateProlongers(RBA_SYC_USER_SCOPE_WAITSCOPE_PROLONGERS);

     // Update PostDrive Scope Prolongers
    rba_SyC_User_Prv_UpdateProlongers(RBA_SYC_USER_SCOPE_POSTDRIVESCOPE_PROLONGERS);

    // Update Global Scope Prolongers
    rba_SyC_User_Prv_UpdateProlongers(RBA_SYC_USER_SCOPE_GLOBALSCOPE_PROLONGERS);

    // Update Wait Scope Prolongers
    rba_SyC_User_Prv_UpdateProlongers(RBA_SYC_USER_SCOPE_WAITSCOPE_DELAYERS);

    // Update PostDrive Scope Prolongers
    rba_SyC_User_Prv_UpdateProlongers(RBA_SYC_USER_SCOPE_POSTDRIVESCOPE_DELAYERS);

    // Update Global Scope Prolongers
    rba_SyC_User_Prv_UpdateProlongers(RBA_SYC_USER_SCOPE_PREPARESHUTDOWNSCOPE_DELAYERS);
#endif
}


/* ------------ internal APIs ---------------*/

/**
 * \brief Internal API to ask if at least one request is active
 *
 * \rba_service_id 109
 * \rba_reentrant
 * \rba_sync
 *
 * \retval TRUE at least one request is active
 * \retval FALSE no request is active
 *
 *  \par Description:
 *  Internal API to ask if at least one request is active
 */
static FUNC(boolean, rba_SyC_CODE) rba_SyC_User_Prv_GetAnyRequest(rba_SyC_Prv_User_RequestScope_ten scope, rba_SyC_Prv_User_RequestType_ten type)
{
    /* variables */
    boolean request;

    /* default statements */
    request = FALSE;

        /* extract the request */
        switch(scope)
        {
            /* global scope for new MDG1 APIs */
            case RBA_SYC_USER_REQUESTSCOPE_GLOBAL:
            {
                request = rba_SyC_User_Prv_GetAnyRequest_GlobalScope(type);
            }
            break;

            /* state scope for MEDC17 compatibility APIs */
            case RBA_SYC_USER_REQUESTSCOPE_WAIT:
            {
                request = rba_SyC_User_Prv_GetAnyRequest_WaitScope(type);
            }
            break;

            /* state scope for MEDC17 compatibility APIs */
            case RBA_SYC_USER_REQUESTSCOPE_POSTDRIVE:
            {
                request = rba_SyC_User_Prv_GetAnyRequest_PostDriveScope(type);
            }
            break;

            case RBA_SYC_USER_REQUESTSCOPE_PREPARESHUTDOWN:
            {
                request = rba_SyC_User_Prv_GetAnyRequest_PrepareShutdownScope(type);
            }
            break;

            default:
            {
                // should never happen
                #if (RBA_SYC_DEVERRORDETECT == 1)
                // Error: Invalid request type
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_USER_GETANYREQUEST_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_USER_GETANYREQUEST_ERROR_INVALID_SCOPE);
                #endif
            }
            break;

        } // end switch

    return request;
}


/**
 * Internal function
 *
 */
static FUNC(boolean, AUTOMATIC) rba_SyC_User_Prv_GetAnyRequest_PrepareShutdownScope(rba_SyC_Prv_User_RequestType_ten type)
{
    /* variables */
    boolean request_b;

    uint16  NumberOfPrepareShutdownDelayRequests_u16;
    uint16  NumberOfPrivilegedPrepareShutdownDelayRequests_u16;

    /* get internal data*/
    RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    {
          NumberOfPrepareShutdownDelayRequests_u16           =   rba_SyC_User_NumberOfPrepareShutdownDelayRequests_u16;
          NumberOfPrivilegedPrepareShutdownDelayRequests_u16 =   rba_SyC_User_NumberOfPrivilegedPrepareShutdownDelayRequests_u16;
    }
    RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);

    /* default statements */
    request_b = FALSE;

    switch(type)
    {
        case RBA_SYC_USER_REQUESTTYPE_DELAY:
        {
            if(
                   (     (NumberOfPrepareShutdownDelayRequests_u16  > 0)
//                                 &&  (NumberOfShortenRequests_u16              == 0)
//                                 &&  (NumberOfPrivilegedShortenRequests_u16    == 0)
                   )
                 ||
                   (     (NumberOfPrivilegedPrepareShutdownDelayRequests_u16  > 0)
//                                 &&  (NumberOfPrivilegedShortenRequests_u16              == 0)
                   )
               )
            {
                request_b =   TRUE;
            }
        }
        break;
        default:
        {
            // should never happen
            #if (RBA_SYC_DEVERRORDETECT == 1)
            // Error: Invalid request type
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_USER_GETANYREQUEST_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_USER_GETANYREQUEST_ERROR_INVALID_REQUESTTYPE);
            #endif
        }
        break;
    } // end switch type

    return request_b;
}


/**
 * Internal function
 *
 */
static FUNC(boolean, AUTOMATIC) rba_SyC_User_Prv_GetAnyRequest_PostDriveScope(rba_SyC_Prv_User_RequestType_ten type)
{
    /* variables */
    boolean request_b;

    uint16  NumberOfPrivilegedProlongRequests_u16;
    uint16  NumberOfPostdriveProlongRequests_u16;
    uint16  NumberOfPostdriveShortenRequests_u16;
    uint16  NumberOfPostdriveIgnoreNetworkRequests_u16;
    uint16  NumberOfPrivilegedPostdriveProlongRequests_u16;
    uint16  NumberOfPrivilegedPostdriveShortenRequests_u16;

    uint16  NumberOfPostdriveDelayRequests_u16;
    uint16  NumberOfPrivilegedPostdriveDelayRequests_u16;

    /* get internal data*/
    RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    {
          NumberOfPrivilegedProlongRequests_u16             =   rba_SyC_User_NumberOfPrivilegedProlongRequests_u16;
          NumberOfPostdriveProlongRequests_u16              =   rba_SyC_User_NumberOfPostdriveProlongRequests_u16;
          NumberOfPostdriveShortenRequests_u16              =   rba_SyC_User_NumberOfPostdriveShortenRequests_u16;
          NumberOfPostdriveIgnoreNetworkRequests_u16        =   rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16;
          NumberOfPrivilegedPostdriveProlongRequests_u16    =   rba_SyC_User_NumberOfPrivilegedPostdriveProlongRequests_u16;
          NumberOfPrivilegedPostdriveShortenRequests_u16    =   rba_SyC_User_NumberOfPrivilegedPostdriveShortenRequests_u16;

          NumberOfPostdriveDelayRequests_u16                 =   rba_SyC_User_NumberOfPostdriveDelayRequests_u16;
          NumberOfPrivilegedPostdriveDelayRequests_u16       =   rba_SyC_User_NumberOfPrivilegedPostdriveDelayRequests_u16;

    }
    RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);

    /* default statements */
    request_b = FALSE;

    switch(type)
    {
        case RBA_SYC_USER_REQUESTTYPE_PROLONG:
        {
            if(((NumberOfPostdriveProlongRequests_u16 > 0) &&  (NumberOfPostdriveShortenRequests_u16 == 0) && (NumberOfPrivilegedPostdriveShortenRequests_u16 == 0)) || ((NumberOfPrivilegedPostdriveShortenRequests_u16 == 0) && (NumberOfPrivilegedPostdriveProlongRequests_u16 > 0)))
            {
                request_b =   TRUE;
            }
        }
        break;
        case RBA_SYC_USER_REQUESTTYPE_DELAY:
        {
            if(((NumberOfPostdriveDelayRequests_u16 > 0) &&  (NumberOfPostdriveShortenRequests_u16 == 0) && (NumberOfPrivilegedPostdriveShortenRequests_u16 == 0)) || ((NumberOfPrivilegedPostdriveShortenRequests_u16 == 0) && (NumberOfPrivilegedPostdriveDelayRequests_u16 > 0)))
            {
                request_b =   TRUE;
            }
        }
        break;
        case RBA_SYC_USER_REQUESTTYPE_SHORTEN:
        {
            if(((NumberOfPostdriveShortenRequests_u16 > 0) && (NumberOfPrivilegedPostdriveProlongRequests_u16 == 0) && (NumberOfPrivilegedProlongRequests_u16 == 0)) || (NumberOfPrivilegedPostdriveShortenRequests_u16 > 0) )
            {
                request_b =   TRUE;
            }
        }
        break;
        case RBA_SYC_USER_REQUESTTYPE_IGNORENETWORK:
        {
            if(NumberOfPostdriveIgnoreNetworkRequests_u16 > 0)
            {
                request_b =   TRUE;
            }
        }
        break;
        default:
        {
            // should never happen
            #if (RBA_SYC_DEVERRORDETECT == 1)
            // Error: Invalid request type
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_USER_GETANYREQUEST_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_USER_GETANYREQUEST_ERROR_INVALID_REQUESTTYPE);
            #endif
        }
        break;
    } // end switch type

    return request_b;
}


/**
 * Internal function
 *
 */
static FUNC(boolean, AUTOMATIC) rba_SyC_User_Prv_GetAnyRequest_WaitScope(rba_SyC_Prv_User_RequestType_ten type)
{
    /* variables */
    boolean request_b;

    uint16  NumberOfPrivilegedProlongRequests_u16;
    uint16  NumberOfWaitProlongRequests_u16;
    uint16  NumberOfWaitShortenRequests_u16;
    uint16  NumberOfWaitIgnoreNetworkRequests_u16;
    uint16  NumberOfPrivilegedWaitProlongRequests_u16;
    uint16  NumberOfPrivilegedWaitShortenRequests_u16;

    uint16  NumberOfWaitDelayRequests_u16;
    uint16  NumberOfPrivilegedWaitDelayRequests_u16;

    /* get internal data*/
    RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    {
          NumberOfPrivilegedProlongRequests_u16             =   rba_SyC_User_NumberOfPrivilegedProlongRequests_u16;
          NumberOfWaitProlongRequests_u16                   =   rba_SyC_User_NumberOfWaitProlongRequests_u16;
          NumberOfWaitShortenRequests_u16                   =   rba_SyC_User_NumberOfWaitShortenRequests_u16;
          NumberOfWaitIgnoreNetworkRequests_u16             =   rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16;
          NumberOfPrivilegedWaitProlongRequests_u16         =   rba_SyC_User_NumberOfPrivilegedWaitProlongRequests_u16;
          NumberOfPrivilegedWaitShortenRequests_u16         =   rba_SyC_User_NumberOfPrivilegedWaitShortenRequests_u16;

          NumberOfWaitDelayRequests_u16                      =   rba_SyC_User_NumberOfWaitDelayRequests_u16;
          NumberOfPrivilegedWaitDelayRequests_u16            =   rba_SyC_User_NumberOfPrivilegedWaitDelayRequests_u16;
    }
    RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);

    /* default statements */
    request_b = FALSE;

    /* calculation */
    switch(type)
    {
        case RBA_SYC_USER_REQUESTTYPE_PROLONG:
        {
            if(((NumberOfWaitProlongRequests_u16 > 0) &&  (NumberOfWaitShortenRequests_u16 == 0) && (NumberOfPrivilegedWaitShortenRequests_u16 == 0)) || ((NumberOfPrivilegedWaitShortenRequests_u16 == 0) && (NumberOfPrivilegedWaitProlongRequests_u16 > 0)))
            {
                request_b =   TRUE;
            }
        }
        break;
        case RBA_SYC_USER_REQUESTTYPE_DELAY:
        {
            if(((NumberOfWaitDelayRequests_u16 > 0) &&  (NumberOfWaitShortenRequests_u16 == 0) && (NumberOfPrivilegedWaitShortenRequests_u16 == 0)) || ((NumberOfPrivilegedWaitShortenRequests_u16 == 0) && (NumberOfPrivilegedWaitDelayRequests_u16 > 0)))
            {
                request_b =   TRUE;
            }
        }
        break;
        case RBA_SYC_USER_REQUESTTYPE_SHORTEN:
        {
            if(((NumberOfWaitShortenRequests_u16 > 0) && (NumberOfPrivilegedWaitProlongRequests_u16 == 0) && (NumberOfPrivilegedProlongRequests_u16 == 0)) || (NumberOfPrivilegedWaitShortenRequests_u16 > 0) )
            {
                request_b =   TRUE;
            }
        }
        break;
        case RBA_SYC_USER_REQUESTTYPE_IGNORENETWORK:
        {
            if(NumberOfWaitIgnoreNetworkRequests_u16 > 0)
            {
                request_b =   TRUE;
            }
        }
        break;
        default:
        {
            // should never happen
            #if (RBA_SYC_DEVERRORDETECT == 1)
            // Error: Invalid request type
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_USER_GETANYREQUEST_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_USER_GETANYREQUEST_ERROR_INVALID_REQUESTTYPE);
            #endif
        }
        break;
    } // end switch type

    return request_b;
}


/**
 * Internal function
 *
 */
static FUNC(boolean, AUTOMATIC) rba_SyC_User_Prv_GetAnyRequest_GlobalScope(rba_SyC_Prv_User_RequestType_ten type)
{
    /* variables */
    boolean request_b;

    uint16  NumberOfProlongRequests_u16;
    uint16  NumberOfShortenRequests_u16;
    uint16  NumberOfPrivilegedProlongRequests_u16;
    uint16  NumberOfPrivilegedShortenRequests_u16;

    /* get internal data*/
    RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    {
          NumberOfProlongRequests_u16                       =   rba_SyC_User_NumberOfProlongRequests_u16;
          NumberOfShortenRequests_u16                       =   rba_SyC_User_NumberOfShortenRequests_u16;
          NumberOfPrivilegedProlongRequests_u16             =   rba_SyC_User_NumberOfPrivilegedProlongRequests_u16;
          NumberOfPrivilegedShortenRequests_u16             =   rba_SyC_User_NumberOfPrivilegedShortenRequests_u16;
    }
    RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);

    /* default statements */
    request_b = FALSE;

    /* calculation */
    switch(type)
    {
        case RBA_SYC_USER_REQUESTTYPE_PROLONG:
        {
            if(   (    (NumberOfProlongRequests_u16  > 0)
                    && (NumberOfShortenRequests_u16 == 0)
                    && (NumberOfPrivilegedShortenRequests_u16 == 0)
                   )
                || (
                        (NumberOfPrivilegedProlongRequests_u16  > 0)
                     && (NumberOfPrivilegedShortenRequests_u16 == 0)
                    )
               )
            {
                request_b =   TRUE;
            }
        }
        break;
        case RBA_SYC_USER_REQUESTTYPE_SHORTEN:
        {
            request_b = rba_SyC_User_Prv_HandleGlobalShortenRequest();
        }
        break;
        case RBA_SYC_USER_REQUESTTYPE_IGNORENETWORK:
        {

            // this type is not supported for MDG1, only for MEDC17 compatiblity with other scope
            #if (RBA_SYC_DEVERRORDETECT == 1)
            // Error: Invalid request type
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_USER_GETANYREQUEST_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_USER_GETANYREQUEST_ERROR_INVALID_REQUESTTYPE);
            #endif
        }
        break;
        default:
        {
            // should never happen
            #if (RBA_SYC_DEVERRORDETECT == 1)
            // Error: Invalid request type
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_USER_GETANYREQUEST_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_USER_GETANYREQUEST_ERROR_INVALID_REQUESTTYPE);
            #endif
        }
        break;
    } // end switch type

    return request_b;
}


/**
 * \brief Internal API to update bit positions of <Scope> Prolongers
 *
 *<Scope> ---> Wait , PostDrive , Global
 *
 * \rba_service_id 110
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] Scope_u8   enum variable <scope>_prolonger
 *
 * \retval
 *
 *  \par Description:
 *  Internal API to update bit positions for scope prolongers
 */
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
static FUNC(void, AUTOMATIC) rba_SyC_User_Prv_UpdateProlongers(rba_SyC_User_Scope_Prolongers_ten Scope_u8)
{
    uint8 idxValue_u8 = 0;                                // iteration counter for total number of users
    uint8 BitfieldPos_u8 = 0;                             // bitfield position (packed)

    /* Bit by bit update of temporary prolongers variables*/
    for(idxValue_u8 = 0; idxValue_u8 < rba_SyC_User_NumberOfUsers_u16; idxValue_u8++)
    {
        rba_SyC_User_Scope_Prolongers_t* dest_bitfield_ptr = NULL_PTR;
        boolean request_b = FALSE;

        BitfieldPos_u8 = rba_SyC_User_AllUsers_acpst[idxValue_u8]->BitfieldPos_u8;

        // 255 means not configured for prolong/delay
        if(BitfieldPos_u8 != 0xFF)
        {
            switch(Scope_u8)
            {
                case RBA_SYC_USER_SCOPE_WAITSCOPE_PROLONGERS:
                {
                    dest_bitfield_ptr = rba_SyC_User_Temp_WaitScope_Prolongers;
                    request_b = rba_SyC_User_AllUsers_acpst[idxValue_u8]->prolong_wait_request;
                }
                break;
                case RBA_SYC_USER_SCOPE_POSTDRIVESCOPE_PROLONGERS:
                {
                    dest_bitfield_ptr = rba_SyC_User_Temp_PostDriveScope_Prolongers;
                    request_b = rba_SyC_User_AllUsers_acpst[idxValue_u8]->prolong_postdrive_request;
                }
                break;
                case RBA_SYC_USER_SCOPE_GLOBALSCOPE_PROLONGERS:
                {
                    dest_bitfield_ptr = rba_SyC_User_Temp_GlobalScope_Prolongers;
                    request_b = rba_SyC_User_AllUsers_acpst[idxValue_u8]->prolong_request;
                }
                break;
                case RBA_SYC_USER_SCOPE_WAITSCOPE_DELAYERS:
                {
                    dest_bitfield_ptr = rba_SyC_User_Temp_WaitScope_Delayers;
                    request_b = rba_SyC_User_AllUsers_acpst[idxValue_u8]->delay_wait_request;
                }
                break;
                case RBA_SYC_USER_SCOPE_POSTDRIVESCOPE_DELAYERS:
                {
                    dest_bitfield_ptr = rba_SyC_User_Temp_PostDriveScope_Delayers;
                    request_b = rba_SyC_User_AllUsers_acpst[idxValue_u8]->delay_postdrive_request;
                }
                break;
                case RBA_SYC_USER_SCOPE_PREPARESHUTDOWNSCOPE_DELAYERS:
                {
                    dest_bitfield_ptr = rba_SyC_User_Temp_PrepareShutdownScope_Delayers;
                    request_b = rba_SyC_User_AllUsers_acpst[idxValue_u8]->delay_prepareshutdown_request;
                }
                break;
                default:
                {
                    //do nothing
                }
                break;
            } // end switch

            rba_SyC_User_Prv_UpdateProlongers_PutBit(dest_bitfield_ptr,BitfieldPos_u8,request_b);

        } // end if not 255
    } //end for

    /* Copying of Temporary prolonger variables to Original Prolonger variables*/
    RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    {
        for(idxValue_u8 = 0; idxValue_u8 < RBA_SYC_PROLONGERS_LENGTH; idxValue_u8++)
        {
            rba_SyC_User_WaitScope_Prolongers[idxValue_u8] = rba_SyC_User_Temp_WaitScope_Prolongers[idxValue_u8] ;
            rba_SyC_User_PostDriveScope_Prolongers[idxValue_u8] = rba_SyC_User_Temp_PostDriveScope_Prolongers[idxValue_u8];
            rba_SyC_User_GlobalScope_Prolongers[idxValue_u8] = rba_SyC_User_Temp_GlobalScope_Prolongers[idxValue_u8];

            rba_SyC_User_WaitScope_Delayers[idxValue_u8] = rba_SyC_User_Temp_WaitScope_Delayers[idxValue_u8] ;
            rba_SyC_User_PostDriveScope_Delayers[idxValue_u8] = rba_SyC_User_Temp_PostDriveScope_Delayers[idxValue_u8];
            rba_SyC_User_PrepareShutdownScope_Delayers[idxValue_u8] = rba_SyC_User_Temp_PrepareShutdownScope_Delayers[idxValue_u8];
        }
    }
    RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);


    rba_SyC_User_Prv_UpdateMeasurementPoints();

}
#endif


/**
 * set/clear bit on bitfield
 *
 */
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
static FUNC(void, AUTOMATIC) rba_SyC_User_Prv_UpdateProlongers_PutBit(rba_SyC_User_Scope_Prolongers_t* dest_bitfield_ptr, uint8 BitfieldPos_u8, boolean request_b)
{
    uint8 idxByte_u8 = BitfieldPos_u8 >> (uint8)3;           // byte position to be updated
    uint8 idxBit_u8 = BitfieldPos_u8 & (uint8)0x07;          // bit position to be updated

    if((dest_bitfield_ptr != NULL_PTR) && (request_b == TRUE))
    {
        dest_bitfield_ptr[idxByte_u8] |= (uint8)((uint8)1 << idxBit_u8); //set bit
    }
    else
    {
        dest_bitfield_ptr[idxByte_u8] &= (uint8)(~(uint8)((uint8)1 << idxBit_u8)); //clear bit
    }
}
#endif


/**
 * \brief Internal API to Copy the user scope prologers to the desired memory pointer location
 *
 * \rba_service_id 111
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] Length_u8  Number of bytes
 * \param[in] Scope_u8   enum variable <scope>_prolonger
 * \param[out] MemPtr_pau8  the pointer location to be modified
 *
 *
 * \retval E_OK Copying of prolongers done successfully
 * \retval E_NOT_OK Copying of prolongers not done
 *
 * \par Description:
 * Special API for SysA to Copy the user scope prologers to the desired memory pointer location
 * This Function will return E_OK, when no users are configured to prolong.
 */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_User_CopyProlongers(rba_SyC_User_Scope_Prolongers_t *MemPtr_pau8, uint8 Length_u8, rba_SyC_User_Scope_Prolongers_ten Scope_u8)
{
    Std_ReturnType RetVal_u8 = E_NOT_OK;
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
    uint8  TempLength_u8 = 0;

    if(    (Length_u8 <= 0) || (Length_u8 > 99) || (MemPtr_pau8 == NULL_PTR)
        || (   (Scope_u8 != RBA_SYC_USER_SCOPE_WAITSCOPE_PROLONGERS)
            && (Scope_u8 != RBA_SYC_USER_SCOPE_POSTDRIVESCOPE_PROLONGERS)
            && (Scope_u8 != RBA_SYC_USER_SCOPE_GLOBALSCOPE_PROLONGERS)
            && (Scope_u8 != RBA_SYC_USER_SCOPE_WAITSCOPE_DELAYERS)
            && (Scope_u8 != RBA_SYC_USER_SCOPE_POSTDRIVESCOPE_DELAYERS)
            && (Scope_u8 != RBA_SYC_USER_SCOPE_PREPARESHUTDOWNSCOPE_DELAYERS)
           )
       )
    {
        RetVal_u8  = E_NOT_OK;
    }
    else
    {
        const rba_SyC_User_Scope_Prolongers_t* src_bitfield_ptr = NULL_PTR;

        switch (Scope_u8)
        {
            case RBA_SYC_USER_SCOPE_WAITSCOPE_PROLONGERS:
            {
                src_bitfield_ptr = rba_SyC_User_WaitScope_Prolongers;
            }
            break;
            case RBA_SYC_USER_SCOPE_POSTDRIVESCOPE_PROLONGERS :
            {
                src_bitfield_ptr = rba_SyC_User_PostDriveScope_Prolongers;
            }
            break;
            case RBA_SYC_USER_SCOPE_GLOBALSCOPE_PROLONGERS :
            {
                src_bitfield_ptr = rba_SyC_User_GlobalScope_Prolongers;
            }
            break;
            case RBA_SYC_USER_SCOPE_WAITSCOPE_DELAYERS :
            {
                src_bitfield_ptr = rba_SyC_User_WaitScope_Delayers;
            }
            break;
            case RBA_SYC_USER_SCOPE_POSTDRIVESCOPE_DELAYERS :
            {
                src_bitfield_ptr = rba_SyC_User_PostDriveScope_Delayers;
            }
            break;
            case RBA_SYC_USER_SCOPE_PREPARESHUTDOWNSCOPE_DELAYERS :
            {
                src_bitfield_ptr = rba_SyC_User_PrepareShutdownScope_Delayers;
            }
            break;

            default:
            {
                //do nothing
            }
            break;

        }

        if(src_bitfield_ptr != NULL_PTR)
        {
            for (TempLength_u8 = 0; TempLength_u8 < Length_u8 ; TempLength_u8++)
            {
                RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
                {
                    *MemPtr_pau8 = (*MemPtr_pau8) | src_bitfield_ptr[TempLength_u8];
                }
                RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);

                MemPtr_pau8++;
            }

            RetVal_u8 =  E_OK;
        }
        else
        {
            RetVal_u8 =  E_NOT_OK;
        }
    }
    return RetVal_u8;
#else
    RetVal_u8 = E_OK;
    return RetVal_u8;
#endif
}
/**
 * \brief Internal API to Clear the scope prologers from the desired memory pointer location
 *
 * \rba_service_id 112
 * \rba_reentrant
 * \rba_sync
 *
 *
 * \param[in] Length_u8  Number of bytes
 * \param[out] MemPtr_pau8  the pointer location to be cleared
 *
 * \retval
 *
 *  \par Description:
 *  Special API for SysA to Clear the scope prologers from the desired memory pointer location
 */

FUNC(void, AUTOMATIC) rba_SyC_User_ClearProlongers(rba_SyC_User_Scope_Prolongers_t *MemPtr_pau8, uint8 Length_u8)
{
    uint8 TempLength_u8;

    if((Length_u8 <= 0) || (Length_u8 > 99) || (MemPtr_pau8 == NULL_PTR))
    {
       // do nothing
    }
    else
    {
        for (TempLength_u8 = 0; TempLength_u8 < Length_u8 ; TempLength_u8++)
        {
            RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
            {
                *MemPtr_pau8 = 0;
            }
            RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);

            MemPtr_pau8++;
        }

    }
  return;
}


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
