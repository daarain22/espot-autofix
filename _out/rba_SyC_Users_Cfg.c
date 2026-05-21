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

#include "Std_Types.h"

#include "rba_SyC_Prv_User.h"
#include "rba_SyC_States_Wait.h"
#include "rba_SyC_Cfg_SchM.h"
#include "rba_SyC_Environment_Cfg.h"

//Check configuration
#ifndef RBA_SYC_USER_API_VERSION
    #define RBA_SYC_USER_API_VERSION 2
#endif
#if (RBA_SYC_USER_API_VERSION == 1)
#elif (RBA_SYC_USER_API_VERSION == 2)
#else
    #error RBA_SYC_USER_API_VERSION unknown. Check rba_SyC_Environment.h
#endif


// Check rba_SyC version
#include "rba_SyC.h"
#if ( (!defined(RBA_SYC_SW_MAJOR_VERSION)) || (!defined(RBA_SYC_SW_MINOR_VERSION)) || (!defined(RBA_SYC_SW_PATCH_VERSION)) )
    #error "rba_SyC version information missing or incomplete"
#else
    #if ( (RBA_SYC_SW_MAJOR_VERSION != 7) || (RBA_SYC_SW_MINOR_VERSION != 0) || (RBA_SYC_SW_PATCH_VERSION < 0) )
        #error "rba_SyC version mismatch between component and configuration"
    #endif
#endif


/* user headers */
#include "rba_SyC_User_bks.h"
#include "rba_SyC_User_coeng_steng.h"
#include "rba_SyC_User_SysA.h"
#include "rba_SyC_User_t50_dd.h"
#include "rba_SyC_User_uego_eng.h"
#include "rba_SyC_User_SCtPmp2_stdactrvdmon.h"


/* private data */


/* number of users */
const uint16 rba_SyC_User_NumberOfUsers_u16 = 6;



static rba_SyC_Prv_User_tst rba_SyC_User_bks_st =
{
    1,          // User id (generated)
    0,          // Position on Prolongers/Delayers bitfields: Bit 7-3 ByteNumber (0) Bit 2-0: BitPosition (0)
    FALSE,          // TRUE = prolong_request
    FALSE,          // TRUE = shorten_request
    FALSE,          // TRUE = prolong_wait_request;
    FALSE,          // TRUE = prolong_postdrive_request;
    FALSE,          // TRUE = shorten_wait_request;
    FALSE,          // TRUE = shorten_postdrive_request;
    FALSE,          // TRUE = ignorenetwork_wait_request;
    FALSE,          // TRUE = ignorenetwork_postdrive_request;
    FALSE,          // TRUE = delay_wait_request
    FALSE,          // TRUE = delay_prepareshutdown_request
    FALSE           // TRUE = delay_postdrive_request
};

static rba_SyC_Prv_User_tst rba_SyC_User_coeng_steng_st =
{
    2,          // User id (generated)
    1,          // Position on Prolongers/Delayers bitfields: Bit 7-3 ByteNumber (0) Bit 2-0: BitPosition (1)
    FALSE,          // TRUE = prolong_request
    FALSE,          // TRUE = shorten_request
    FALSE,          // TRUE = prolong_wait_request;
    FALSE,          // TRUE = prolong_postdrive_request;
    FALSE,          // TRUE = shorten_wait_request;
    FALSE,          // TRUE = shorten_postdrive_request;
    FALSE,          // TRUE = ignorenetwork_wait_request;
    FALSE,          // TRUE = ignorenetwork_postdrive_request;
    FALSE,          // TRUE = delay_wait_request
    FALSE,          // TRUE = delay_prepareshutdown_request
    FALSE           // TRUE = delay_postdrive_request
};

static rba_SyC_Prv_User_tst rba_SyC_User_SysA_st =
{
    3,          // User id (generated)
    2,          // Position on Prolongers/Delayers bitfields: Bit 7-3 ByteNumber (0) Bit 2-0: BitPosition (2)
    FALSE,          // TRUE = prolong_request
    FALSE,          // TRUE = shorten_request
    FALSE,          // TRUE = prolong_wait_request;
    FALSE,          // TRUE = prolong_postdrive_request;
    FALSE,          // TRUE = shorten_wait_request;
    FALSE,          // TRUE = shorten_postdrive_request;
    FALSE,          // TRUE = ignorenetwork_wait_request;
    FALSE,          // TRUE = ignorenetwork_postdrive_request;
    FALSE,          // TRUE = delay_wait_request
    FALSE,          // TRUE = delay_prepareshutdown_request
    FALSE           // TRUE = delay_postdrive_request
};

static rba_SyC_Prv_User_tst rba_SyC_User_t50_dd_st =
{
    4,          // User id (generated)
    3,          // Position on Prolongers/Delayers bitfields: Bit 7-3 ByteNumber (0) Bit 2-0: BitPosition (3)
    FALSE,          // TRUE = prolong_request
    FALSE,          // TRUE = shorten_request
    FALSE,          // TRUE = prolong_wait_request;
    FALSE,          // TRUE = prolong_postdrive_request;
    FALSE,          // TRUE = shorten_wait_request;
    FALSE,          // TRUE = shorten_postdrive_request;
    FALSE,          // TRUE = ignorenetwork_wait_request;
    FALSE,          // TRUE = ignorenetwork_postdrive_request;
    FALSE,          // TRUE = delay_wait_request
    FALSE,          // TRUE = delay_prepareshutdown_request
    FALSE           // TRUE = delay_postdrive_request
};

static rba_SyC_Prv_User_tst rba_SyC_User_uego_eng_st =
{
    5,          // User id (generated)
    4,          // Position on Prolongers/Delayers bitfields: Bit 7-3 ByteNumber (0) Bit 2-0: BitPosition (4)
    FALSE,          // TRUE = prolong_request
    FALSE,          // TRUE = shorten_request
    FALSE,          // TRUE = prolong_wait_request;
    FALSE,          // TRUE = prolong_postdrive_request;
    FALSE,          // TRUE = shorten_wait_request;
    FALSE,          // TRUE = shorten_postdrive_request;
    FALSE,          // TRUE = ignorenetwork_wait_request;
    FALSE,          // TRUE = ignorenetwork_postdrive_request;
    FALSE,          // TRUE = delay_wait_request
    FALSE,          // TRUE = delay_prepareshutdown_request
    FALSE           // TRUE = delay_postdrive_request
};

static rba_SyC_Prv_User_tst rba_SyC_User_SCtPmp2_stdactrvdmon_st =
{
    6,          // User id (generated)
    5,          // Position on Prolongers/Delayers bitfields: Bit 7-3 ByteNumber (0) Bit 2-0: BitPosition (5)
    FALSE,          // TRUE = prolong_request
    FALSE,          // TRUE = shorten_request
    FALSE,          // TRUE = prolong_wait_request;
    FALSE,          // TRUE = prolong_postdrive_request;
    FALSE,          // TRUE = shorten_wait_request;
    FALSE,          // TRUE = shorten_postdrive_request;
    FALSE,          // TRUE = ignorenetwork_wait_request;
    FALSE,          // TRUE = ignorenetwork_postdrive_request;
    FALSE,          // TRUE = delay_wait_request
    FALSE,          // TRUE = delay_prepareshutdown_request
    FALSE           // TRUE = delay_postdrive_request
};




/* array of all users */
rba_SyC_Prv_User_tst* const rba_SyC_User_AllUsers_acpst[] =
{
        &rba_SyC_User_bks_st, //User ID=1, Index=0
        &rba_SyC_User_coeng_steng_st, //User ID=2, Index=1
        &rba_SyC_User_SysA_st, //User ID=3, Index=2
        &rba_SyC_User_t50_dd_st, //User ID=4, Index=3
        &rba_SyC_User_uego_eng_st, //User ID=5, Index=4
        &rba_SyC_User_SCtPmp2_stdactrvdmon_st, //User ID=6, Index=5
        NULL_PTR //End maker
};


/* implementation */


/* MDG1 style APIs */

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestProlong(void)
{
    
    rba_SyC_Prv_User_RequestProlong(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestProlong(void)
{
    if(rba_SyC_User_bks_st.prolong_request != TRUE)
    {
        rba_SyC_User_bks_st.prolong_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseProlong(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseProlong(void)
{
    if(rba_SyC_User_bks_st.prolong_request == TRUE)
    {
        rba_SyC_User_bks_st.prolong_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

FUNC(boolean, AUTOMATIC) rba_SyC_User_bks_GetProlongRequest(void)
{
	return rba_SyC_User_bks_st.prolong_request;
}

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestShorten(void)
{
    
    rba_SyC_Prv_User_RequestShorten(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestShorten(void)
{
    if(rba_SyC_User_bks_st.shorten_request != TRUE)
    {
        rba_SyC_User_bks_st.shorten_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
           rba_SyC_User_NumberOfShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseShorten(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseShorten(void)
{
    if(rba_SyC_User_bks_st.shorten_request == TRUE)
    {
        rba_SyC_User_bks_st.shorten_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
           rba_SyC_User_NumberOfShortenRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


FUNC(boolean, AUTOMATIC) rba_SyC_User_bks_GetShortenRequest(void)
{
	return rba_SyC_User_bks_st.shorten_request;
}



/* MEDC17 style APIs */

/* prolong */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestProlong_Wait(void)
{
    
    rba_SyC_Prv_User_RequestProlong_Wait(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestProlong_Wait(void)
{
    if(rba_SyC_User_bks_st.prolong_wait_request != TRUE)
    {
        rba_SyC_User_bks_st.prolong_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestProlong_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestProlong_PostDrive(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestProlong_PostDrive(void)
{
    if(rba_SyC_User_bks_st.prolong_postdrive_request != TRUE)
    {
        rba_SyC_User_bks_st.prolong_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseProlong_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong_Wait(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseProlong_Wait(void)
{
    if(rba_SyC_User_bks_st.prolong_wait_request == TRUE)
    {
        rba_SyC_User_bks_st.prolong_wait_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseProlong_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong_PostDrive(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseProlong_PostDrive(void)
{
    if(rba_SyC_User_bks_st.prolong_postdrive_request == TRUE)
    {
        rba_SyC_User_bks_st.prolong_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif



/* shorten */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestShorten_Wait(void)
{
    
    rba_SyC_Prv_User_RequestShorten_Wait(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestShorten_Wait(void)
{
    if(rba_SyC_User_bks_st.shorten_wait_request != TRUE)
    {
        rba_SyC_User_bks_st.shorten_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestShorten_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestShorten_PostDrive(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestShorten_PostDrive(void)
{
    if(rba_SyC_User_bks_st.shorten_postdrive_request != TRUE)
    {
    rba_SyC_User_bks_st.shorten_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseShorten_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten_Wait(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseShorten_Wait(void)
{
    if(rba_SyC_User_bks_st.shorten_wait_request == TRUE)
    {
    rba_SyC_User_bks_st.shorten_wait_request = FALSE;
		RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitShortenRequests_u16--;
        }
		RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
	}
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseShorten_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten_PostDrive(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseShorten_PostDrive(void)
{
	if(rba_SyC_User_bks_st.shorten_postdrive_request == TRUE)
    {
        rba_SyC_User_bks_st.shorten_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveShortenRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


/* ignore network */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestIgnoreNetwork_Wait(void)
{
    
    rba_SyC_Prv_User_RequestIgnoreNetwork_Wait(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestIgnoreNetwork_Wait(void)
{
    if(rba_SyC_User_bks_st.ignorenetwork_wait_request != TRUE)
    {
        rba_SyC_User_bks_st.ignorenetwork_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestIgnoreNetwork_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestIgnoreNetwork_PostDrive(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_RequestIgnoreNetwork_PostDrive(void)
{
    if(rba_SyC_User_bks_st.ignorenetwork_postdrive_request != TRUE)
    {
        rba_SyC_User_bks_st.ignorenetwork_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseIgnoreNetwork_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseIgnoreNetwork_Wait(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseIgnoreNetwork_Wait(void)
{
    if(rba_SyC_User_bks_st.ignorenetwork_wait_request == TRUE)
    {
        rba_SyC_User_bks_st.ignorenetwork_wait_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseIgnoreNetwork_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseIgnoreNetwork_PostDrive(0, FALSE); //User ID=1
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_bks_ReleaseIgnoreNetwork_PostDrive(void)
{
    if(rba_SyC_User_bks_st.ignorenetwork_postdrive_request == TRUE)
    {
        rba_SyC_User_bks_st.ignorenetwork_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif






/* MDG1 style APIs */

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_RequestProlong(void)
{
    
    rba_SyC_Prv_User_RequestProlong(1, FALSE); //User ID=2
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_RequestProlong(void)
{
    if(rba_SyC_User_coeng_steng_st.prolong_request != TRUE)
    {
        rba_SyC_User_coeng_steng_st.prolong_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_ReleaseProlong(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong(1, FALSE); //User ID=2
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_ReleaseProlong(void)
{
    if(rba_SyC_User_coeng_steng_st.prolong_request == TRUE)
    {
        rba_SyC_User_coeng_steng_st.prolong_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

FUNC(boolean, AUTOMATIC) rba_SyC_User_coeng_steng_GetProlongRequest(void)
{
	return rba_SyC_User_coeng_steng_st.prolong_request;
}




/* MEDC17 style APIs */

/* prolong */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_RequestProlong_Wait(void)
{
    
    rba_SyC_Prv_User_RequestProlong_Wait(1, FALSE); //User ID=2
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_RequestProlong_Wait(void)
{
    if(rba_SyC_User_coeng_steng_st.prolong_wait_request != TRUE)
    {
        rba_SyC_User_coeng_steng_st.prolong_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_RequestProlong_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestProlong_PostDrive(1, FALSE); //User ID=2
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_RequestProlong_PostDrive(void)
{
    if(rba_SyC_User_coeng_steng_st.prolong_postdrive_request != TRUE)
    {
        rba_SyC_User_coeng_steng_st.prolong_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_ReleaseProlong_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong_Wait(1, FALSE); //User ID=2
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_ReleaseProlong_Wait(void)
{
    if(rba_SyC_User_coeng_steng_st.prolong_wait_request == TRUE)
    {
        rba_SyC_User_coeng_steng_st.prolong_wait_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_ReleaseProlong_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong_PostDrive(1, FALSE); //User ID=2
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_coeng_steng_ReleaseProlong_PostDrive(void)
{
    if(rba_SyC_User_coeng_steng_st.prolong_postdrive_request == TRUE)
    {
        rba_SyC_User_coeng_steng_st.prolong_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif









/* MDG1 style APIs */

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestProlong(void)
{
    
    rba_SyC_Prv_User_RequestProlong(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestProlong(void)
{
    if(rba_SyC_User_SysA_st.prolong_request != TRUE)
    {
        rba_SyC_User_SysA_st.prolong_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseProlong(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseProlong(void)
{
    if(rba_SyC_User_SysA_st.prolong_request == TRUE)
    {
        rba_SyC_User_SysA_st.prolong_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

FUNC(boolean, AUTOMATIC) rba_SyC_User_SysA_GetProlongRequest(void)
{
	return rba_SyC_User_SysA_st.prolong_request;
}

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestShorten(void)
{
    
    rba_SyC_Prv_User_RequestShorten(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestShorten(void)
{
    if(rba_SyC_User_SysA_st.shorten_request != TRUE)
    {
        rba_SyC_User_SysA_st.shorten_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
           rba_SyC_User_NumberOfShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseShorten(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseShorten(void)
{
    if(rba_SyC_User_SysA_st.shorten_request == TRUE)
    {
        rba_SyC_User_SysA_st.shorten_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
           rba_SyC_User_NumberOfShortenRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


FUNC(boolean, AUTOMATIC) rba_SyC_User_SysA_GetShortenRequest(void)
{
	return rba_SyC_User_SysA_st.shorten_request;
}



/* MEDC17 style APIs */

/* prolong */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestProlong_Wait(void)
{
    
    rba_SyC_Prv_User_RequestProlong_Wait(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestProlong_Wait(void)
{
    if(rba_SyC_User_SysA_st.prolong_wait_request != TRUE)
    {
        rba_SyC_User_SysA_st.prolong_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestProlong_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestProlong_PostDrive(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestProlong_PostDrive(void)
{
    if(rba_SyC_User_SysA_st.prolong_postdrive_request != TRUE)
    {
        rba_SyC_User_SysA_st.prolong_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseProlong_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong_Wait(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseProlong_Wait(void)
{
    if(rba_SyC_User_SysA_st.prolong_wait_request == TRUE)
    {
        rba_SyC_User_SysA_st.prolong_wait_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseProlong_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong_PostDrive(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseProlong_PostDrive(void)
{
    if(rba_SyC_User_SysA_st.prolong_postdrive_request == TRUE)
    {
        rba_SyC_User_SysA_st.prolong_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif



/* shorten */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestShorten_Wait(void)
{
    
    rba_SyC_Prv_User_RequestShorten_Wait(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestShorten_Wait(void)
{
    if(rba_SyC_User_SysA_st.shorten_wait_request != TRUE)
    {
        rba_SyC_User_SysA_st.shorten_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestShorten_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestShorten_PostDrive(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestShorten_PostDrive(void)
{
    if(rba_SyC_User_SysA_st.shorten_postdrive_request != TRUE)
    {
    rba_SyC_User_SysA_st.shorten_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseShorten_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten_Wait(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseShorten_Wait(void)
{
    if(rba_SyC_User_SysA_st.shorten_wait_request == TRUE)
    {
    rba_SyC_User_SysA_st.shorten_wait_request = FALSE;
		RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitShortenRequests_u16--;
        }
		RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
	}
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseShorten_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten_PostDrive(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseShorten_PostDrive(void)
{
	if(rba_SyC_User_SysA_st.shorten_postdrive_request == TRUE)
    {
        rba_SyC_User_SysA_st.shorten_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveShortenRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


/* ignore network */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestIgnoreNetwork_Wait(void)
{
    
    rba_SyC_Prv_User_RequestIgnoreNetwork_Wait(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestIgnoreNetwork_Wait(void)
{
    if(rba_SyC_User_SysA_st.ignorenetwork_wait_request != TRUE)
    {
        rba_SyC_User_SysA_st.ignorenetwork_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestIgnoreNetwork_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestIgnoreNetwork_PostDrive(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_RequestIgnoreNetwork_PostDrive(void)
{
    if(rba_SyC_User_SysA_st.ignorenetwork_postdrive_request != TRUE)
    {
        rba_SyC_User_SysA_st.ignorenetwork_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseIgnoreNetwork_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseIgnoreNetwork_Wait(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseIgnoreNetwork_Wait(void)
{
    if(rba_SyC_User_SysA_st.ignorenetwork_wait_request == TRUE)
    {
        rba_SyC_User_SysA_st.ignorenetwork_wait_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseIgnoreNetwork_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseIgnoreNetwork_PostDrive(2, FALSE); //User ID=3
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SysA_ReleaseIgnoreNetwork_PostDrive(void)
{
    if(rba_SyC_User_SysA_st.ignorenetwork_postdrive_request == TRUE)
    {
        rba_SyC_User_SysA_st.ignorenetwork_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif






/* MDG1 style APIs */

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestProlong(void)
{
    
    rba_SyC_Prv_User_RequestProlong(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestProlong(void)
{
    if(rba_SyC_User_t50_dd_st.prolong_request != TRUE)
    {
        rba_SyC_User_t50_dd_st.prolong_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseProlong(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseProlong(void)
{
    if(rba_SyC_User_t50_dd_st.prolong_request == TRUE)
    {
        rba_SyC_User_t50_dd_st.prolong_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

FUNC(boolean, AUTOMATIC) rba_SyC_User_t50_dd_GetProlongRequest(void)
{
	return rba_SyC_User_t50_dd_st.prolong_request;
}

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestShorten(void)
{
    
    rba_SyC_Prv_User_RequestShorten(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestShorten(void)
{
    if(rba_SyC_User_t50_dd_st.shorten_request != TRUE)
    {
        rba_SyC_User_t50_dd_st.shorten_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
           rba_SyC_User_NumberOfShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseShorten(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseShorten(void)
{
    if(rba_SyC_User_t50_dd_st.shorten_request == TRUE)
    {
        rba_SyC_User_t50_dd_st.shorten_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
           rba_SyC_User_NumberOfShortenRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


FUNC(boolean, AUTOMATIC) rba_SyC_User_t50_dd_GetShortenRequest(void)
{
	return rba_SyC_User_t50_dd_st.shorten_request;
}



/* MEDC17 style APIs */

/* prolong */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestProlong_Wait(void)
{
    
    rba_SyC_Prv_User_RequestProlong_Wait(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestProlong_Wait(void)
{
    if(rba_SyC_User_t50_dd_st.prolong_wait_request != TRUE)
    {
        rba_SyC_User_t50_dd_st.prolong_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestProlong_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestProlong_PostDrive(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestProlong_PostDrive(void)
{
    if(rba_SyC_User_t50_dd_st.prolong_postdrive_request != TRUE)
    {
        rba_SyC_User_t50_dd_st.prolong_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseProlong_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong_Wait(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseProlong_Wait(void)
{
    if(rba_SyC_User_t50_dd_st.prolong_wait_request == TRUE)
    {
        rba_SyC_User_t50_dd_st.prolong_wait_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseProlong_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong_PostDrive(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseProlong_PostDrive(void)
{
    if(rba_SyC_User_t50_dd_st.prolong_postdrive_request == TRUE)
    {
        rba_SyC_User_t50_dd_st.prolong_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif



/* shorten */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestShorten_Wait(void)
{
    
    rba_SyC_Prv_User_RequestShorten_Wait(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestShorten_Wait(void)
{
    if(rba_SyC_User_t50_dd_st.shorten_wait_request != TRUE)
    {
        rba_SyC_User_t50_dd_st.shorten_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestShorten_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestShorten_PostDrive(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestShorten_PostDrive(void)
{
    if(rba_SyC_User_t50_dd_st.shorten_postdrive_request != TRUE)
    {
    rba_SyC_User_t50_dd_st.shorten_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseShorten_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten_Wait(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseShorten_Wait(void)
{
    if(rba_SyC_User_t50_dd_st.shorten_wait_request == TRUE)
    {
    rba_SyC_User_t50_dd_st.shorten_wait_request = FALSE;
		RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitShortenRequests_u16--;
        }
		RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
	}
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseShorten_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten_PostDrive(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseShorten_PostDrive(void)
{
	if(rba_SyC_User_t50_dd_st.shorten_postdrive_request == TRUE)
    {
        rba_SyC_User_t50_dd_st.shorten_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveShortenRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


/* ignore network */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestIgnoreNetwork_Wait(void)
{
    
    rba_SyC_Prv_User_RequestIgnoreNetwork_Wait(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestIgnoreNetwork_Wait(void)
{
    if(rba_SyC_User_t50_dd_st.ignorenetwork_wait_request != TRUE)
    {
        rba_SyC_User_t50_dd_st.ignorenetwork_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestIgnoreNetwork_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestIgnoreNetwork_PostDrive(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_RequestIgnoreNetwork_PostDrive(void)
{
    if(rba_SyC_User_t50_dd_st.ignorenetwork_postdrive_request != TRUE)
    {
        rba_SyC_User_t50_dd_st.ignorenetwork_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseIgnoreNetwork_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseIgnoreNetwork_Wait(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseIgnoreNetwork_Wait(void)
{
    if(rba_SyC_User_t50_dd_st.ignorenetwork_wait_request == TRUE)
    {
        rba_SyC_User_t50_dd_st.ignorenetwork_wait_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseIgnoreNetwork_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseIgnoreNetwork_PostDrive(3, FALSE); //User ID=4
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_t50_dd_ReleaseIgnoreNetwork_PostDrive(void)
{
    if(rba_SyC_User_t50_dd_st.ignorenetwork_postdrive_request == TRUE)
    {
        rba_SyC_User_t50_dd_st.ignorenetwork_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif






/* MDG1 style APIs */

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestProlong(void)
{
    
    rba_SyC_Prv_User_RequestProlong(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestProlong(void)
{
    if(rba_SyC_User_uego_eng_st.prolong_request != TRUE)
    {
        rba_SyC_User_uego_eng_st.prolong_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseProlong(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseProlong(void)
{
    if(rba_SyC_User_uego_eng_st.prolong_request == TRUE)
    {
        rba_SyC_User_uego_eng_st.prolong_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

FUNC(boolean, AUTOMATIC) rba_SyC_User_uego_eng_GetProlongRequest(void)
{
	return rba_SyC_User_uego_eng_st.prolong_request;
}

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestShorten(void)
{
    
    rba_SyC_Prv_User_RequestShorten(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestShorten(void)
{
    if(rba_SyC_User_uego_eng_st.shorten_request != TRUE)
    {
        rba_SyC_User_uego_eng_st.shorten_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
           rba_SyC_User_NumberOfShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseShorten(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseShorten(void)
{
    if(rba_SyC_User_uego_eng_st.shorten_request == TRUE)
    {
        rba_SyC_User_uego_eng_st.shorten_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
           rba_SyC_User_NumberOfShortenRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


FUNC(boolean, AUTOMATIC) rba_SyC_User_uego_eng_GetShortenRequest(void)
{
	return rba_SyC_User_uego_eng_st.shorten_request;
}



/* MEDC17 style APIs */

/* prolong */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestProlong_Wait(void)
{
    
    rba_SyC_Prv_User_RequestProlong_Wait(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestProlong_Wait(void)
{
    if(rba_SyC_User_uego_eng_st.prolong_wait_request != TRUE)
    {
        rba_SyC_User_uego_eng_st.prolong_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestProlong_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestProlong_PostDrive(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestProlong_PostDrive(void)
{
    if(rba_SyC_User_uego_eng_st.prolong_postdrive_request != TRUE)
    {
        rba_SyC_User_uego_eng_st.prolong_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseProlong_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong_Wait(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseProlong_Wait(void)
{
    if(rba_SyC_User_uego_eng_st.prolong_wait_request == TRUE)
    {
        rba_SyC_User_uego_eng_st.prolong_wait_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseProlong_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong_PostDrive(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseProlong_PostDrive(void)
{
    if(rba_SyC_User_uego_eng_st.prolong_postdrive_request == TRUE)
    {
        rba_SyC_User_uego_eng_st.prolong_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif



/* shorten */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestShorten_Wait(void)
{
    
    rba_SyC_Prv_User_RequestShorten_Wait(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestShorten_Wait(void)
{
    if(rba_SyC_User_uego_eng_st.shorten_wait_request != TRUE)
    {
        rba_SyC_User_uego_eng_st.shorten_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestShorten_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestShorten_PostDrive(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestShorten_PostDrive(void)
{
    if(rba_SyC_User_uego_eng_st.shorten_postdrive_request != TRUE)
    {
    rba_SyC_User_uego_eng_st.shorten_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseShorten_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten_Wait(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseShorten_Wait(void)
{
    if(rba_SyC_User_uego_eng_st.shorten_wait_request == TRUE)
    {
    rba_SyC_User_uego_eng_st.shorten_wait_request = FALSE;
		RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitShortenRequests_u16--;
        }
		RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
	}
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseShorten_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten_PostDrive(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseShorten_PostDrive(void)
{
	if(rba_SyC_User_uego_eng_st.shorten_postdrive_request == TRUE)
    {
        rba_SyC_User_uego_eng_st.shorten_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveShortenRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


/* ignore network */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestIgnoreNetwork_Wait(void)
{
    
    rba_SyC_Prv_User_RequestIgnoreNetwork_Wait(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestIgnoreNetwork_Wait(void)
{
    if(rba_SyC_User_uego_eng_st.ignorenetwork_wait_request != TRUE)
    {
        rba_SyC_User_uego_eng_st.ignorenetwork_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestIgnoreNetwork_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestIgnoreNetwork_PostDrive(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_RequestIgnoreNetwork_PostDrive(void)
{
    if(rba_SyC_User_uego_eng_st.ignorenetwork_postdrive_request != TRUE)
    {
        rba_SyC_User_uego_eng_st.ignorenetwork_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseIgnoreNetwork_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseIgnoreNetwork_Wait(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseIgnoreNetwork_Wait(void)
{
    if(rba_SyC_User_uego_eng_st.ignorenetwork_wait_request == TRUE)
    {
        rba_SyC_User_uego_eng_st.ignorenetwork_wait_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseIgnoreNetwork_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseIgnoreNetwork_PostDrive(4, FALSE); //User ID=5
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_uego_eng_ReleaseIgnoreNetwork_PostDrive(void)
{
    if(rba_SyC_User_uego_eng_st.ignorenetwork_postdrive_request == TRUE)
    {
        rba_SyC_User_uego_eng_st.ignorenetwork_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif






/* MDG1 style APIs */

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestProlong(void)
{
    
    rba_SyC_Prv_User_RequestProlong(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestProlong(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.prolong_request != TRUE)
    {
        rba_SyC_User_SCtPmp2_stdactrvdmon_st.prolong_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseProlong(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseProlong(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.prolong_request == TRUE)
    {
        rba_SyC_User_SCtPmp2_stdactrvdmon_st.prolong_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

FUNC(boolean, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_GetProlongRequest(void)
{
	return rba_SyC_User_SCtPmp2_stdactrvdmon_st.prolong_request;
}

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestShorten(void)
{
    
    rba_SyC_Prv_User_RequestShorten(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestShorten(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.shorten_request != TRUE)
    {
        rba_SyC_User_SCtPmp2_stdactrvdmon_st.shorten_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
           rba_SyC_User_NumberOfShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseShorten(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseShorten(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.shorten_request == TRUE)
    {
        rba_SyC_User_SCtPmp2_stdactrvdmon_st.shorten_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
           rba_SyC_User_NumberOfShortenRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


FUNC(boolean, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_GetShortenRequest(void)
{
	return rba_SyC_User_SCtPmp2_stdactrvdmon_st.shorten_request;
}



/* MEDC17 style APIs */

/* prolong */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestProlong_Wait(void)
{
    
    rba_SyC_Prv_User_RequestProlong_Wait(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestProlong_Wait(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.prolong_wait_request != TRUE)
    {
        rba_SyC_User_SCtPmp2_stdactrvdmon_st.prolong_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestProlong_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestProlong_PostDrive(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestProlong_PostDrive(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.prolong_postdrive_request != TRUE)
    {
        rba_SyC_User_SCtPmp2_stdactrvdmon_st.prolong_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveProlongRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseProlong_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong_Wait(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseProlong_Wait(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.prolong_wait_request == TRUE)
    {
        rba_SyC_User_SCtPmp2_stdactrvdmon_st.prolong_wait_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseProlong_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseProlong_PostDrive(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseProlong_PostDrive(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.prolong_postdrive_request == TRUE)
    {
        rba_SyC_User_SCtPmp2_stdactrvdmon_st.prolong_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveProlongRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif



/* shorten */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestShorten_Wait(void)
{
    
    rba_SyC_Prv_User_RequestShorten_Wait(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestShorten_Wait(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.shorten_wait_request != TRUE)
    {
        rba_SyC_User_SCtPmp2_stdactrvdmon_st.shorten_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestShorten_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestShorten_PostDrive(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestShorten_PostDrive(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.shorten_postdrive_request != TRUE)
    {
    rba_SyC_User_SCtPmp2_stdactrvdmon_st.shorten_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveShortenRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseShorten_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten_Wait(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseShorten_Wait(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.shorten_wait_request == TRUE)
    {
    rba_SyC_User_SCtPmp2_stdactrvdmon_st.shorten_wait_request = FALSE;
		RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitShortenRequests_u16--;
        }
		RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
	}
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseShorten_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseShorten_PostDrive(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseShorten_PostDrive(void)
{
	if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.shorten_postdrive_request == TRUE)
    {
        rba_SyC_User_SCtPmp2_stdactrvdmon_st.shorten_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveShortenRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif


/* ignore network */
#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestIgnoreNetwork_Wait(void)
{
    
    rba_SyC_Prv_User_RequestIgnoreNetwork_Wait(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestIgnoreNetwork_Wait(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.ignorenetwork_wait_request != TRUE)
    {
        rba_SyC_User_SCtPmp2_stdactrvdmon_st.ignorenetwork_wait_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestIgnoreNetwork_PostDrive(void)
{
    
    rba_SyC_Prv_User_RequestIgnoreNetwork_PostDrive(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_RequestIgnoreNetwork_PostDrive(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.ignorenetwork_postdrive_request != TRUE)
    {
        rba_SyC_User_SCtPmp2_stdactrvdmon_st.ignorenetwork_postdrive_request = TRUE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16++;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseIgnoreNetwork_Wait(void)
{
    
    rba_SyC_Prv_User_ReleaseIgnoreNetwork_Wait(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseIgnoreNetwork_Wait(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.ignorenetwork_wait_request == TRUE)
    {
        rba_SyC_User_SCtPmp2_stdactrvdmon_st.ignorenetwork_wait_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfWaitIgnoreNetworkRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif

#if (RBA_SYC_USER_API_VERSION == 2)
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseIgnoreNetwork_PostDrive(void)
{
    
    rba_SyC_Prv_User_ReleaseIgnoreNetwork_PostDrive(5, FALSE); //User ID=6
}
#else
FUNC(void, AUTOMATIC) rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseIgnoreNetwork_PostDrive(void)
{
    if(rba_SyC_User_SCtPmp2_stdactrvdmon_st.ignorenetwork_postdrive_request == TRUE)
    {
        rba_SyC_User_SCtPmp2_stdactrvdmon_st.ignorenetwork_postdrive_request = FALSE;
        RBA_SYC_USER_ENTER_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
        {
            rba_SyC_User_NumberOfPostdriveIgnoreNetworkRequests_u16--;
        }
        RBA_SYC_USER_LEAVE_CRITICAL_SECTION(RBA_SYC_USER_SECTION_1);
    }
}
#endif




