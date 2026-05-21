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
</RBHead>*/

/*!
 * \rba_comp rba_CalWup
 *  @{
 */

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_CalWup.h"
#if (!defined(RBA_CALWUP_AR_RELEASE_MAJOR_VERSION) || \
	(RBA_CALWUP_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_CALWUP_AR_RELEASE_MINOR_VERSION) || \
	(RBA_CALWUP_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#if (RBA_CALWUP_ENABLE == STD_ON)

#include "WdgIf.h"
#if (!defined(WDGIF_TYPES_AR_RELEASE_MAJOR_VERSION) || \
	(WDGIF_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(WDGIF_TYPES_AR_RELEASE_MINOR_VERSION) || \
	(WDGIF_TYPES_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "rba_CalWup_Prv.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* #define is used to define if WDA line is high or low during wakeup mode       */
/* if the value is "3", WDA line is enabled, if it is "6" WDA line is disabled                    */
#if (RBA_CALWUP_WDAENABLE == STD_ON)
#define RBA_CALWUP_MAX_WD_ERROR_COUNTER  3u
#else
#define RBA_CALWUP_MAX_WD_ERROR_COUNTER  6u
#endif
/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#define  RBA_CALWUP_START_SEC_VAR_CLEARED_8
#include RBA_CALWUP_MEMMAP_H

uint8 rba_CalWup_stWDA_u8;

#define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_8
#include RBA_CALWUP_MEMMAP_H

#define  RBA_CALWUP_START_SEC_VAR_CLEARED_32
#include RBA_CALWUP_MEMMAP_H

uint32 rba_CalWup_tiRespTime_u32;

#define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_32
#include RBA_CALWUP_MEMMAP_H

# define  RBA_CALWUP_START_SEC_VAR_CLEARED_UNSPECIFIED
# include RBA_CALWUP_MEMMAP_H
rba_CalWup_ExtWdtComSt_ten rba_CalWup_stExtWdtCom_en;
WdgIf_RequestType_t    rba_CalWup_QueryResult_st;
# define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
# include RBA_CALWUP_MEMMAP_H

/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
*/
#define  RBA_CALWUP_START_SEC_CODE
#include RBA_CALWUP_MEMMAP_H

/**
 ***************************************************************************************************
 * rba_CalWup_ExtWdtCom_Init - Initialize watch dog communication for CALIBRATION WAKEUP OS Mode.
 *
 * This process strats watchdog communication with Cy320 in OS Mode Calibration Wakeup
 *
 * \param  none
 * \return none
 * \seealso
 * \usedresources
 ***************************************************************************************************

 ***************************************************************************************************
*/
void rba_CalWup_ExtWdtCom_Init (void)
{
    /* Calling Mm_SetRespTime() will activate the corresponding SPI sequence immediately.
       The sequence programs the response time and returns a generated query from the Cy320       */

    (void) WdgIf_Rb_SetResponseTime(RBA_CALWUP_WD_RESPONSE_TIME);
    /* initialize Calibration Wakeup Watchdog state machine                                       */
    rba_CalWup_stExtWdtCom_en =  RBA_CALWUP_GET_QUESTION_E;
}



/**
 ***************************************************************************************************
 * rba_CalWup_ExtWdtCom2ms_Proc - watch dog communication with CY327 for Calibration Wakeup
 *
 * This process holds the error counter of the CY327 between "5" and "6". Therefor the main relays
 * will be supplied but the WDA blocks the switch on of power stages.
 * In case of any error the communication or state machine the CY327 will switch of the main relays.
 *
 * \param  none
 * \return none
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_CalWup_ExtWdtCom2ms_Proc(void)
{
    uint32                 QueryResponse_u32;
    uint32                 tiSystemTimeDiff_u32;
    boolean                stWDA_b;
    /* Read state of WDA */
    (void) WdgIf_Rb_GetRegWda(&stWDA_b);
    rba_CalWup_stWDA_u8 = (uint8)stWDA_b;

    switch (rba_CalWup_stExtWdtCom_en)
    {
        case RBA_CALWUP_GET_QUESTION_E:
        {
            /* get the query and status of the external watchdog                                    */
            if (WdgIf_Rb_GetRequest(&rba_CalWup_QueryResult_st) != E_NOT_OK)
            {
                rba_CalWup_tiRespTime_u32 = MCU_RB_US_TO_TIM0TICKS(rba_CalWup_QueryResult_st.rb_responseTime +
                                                                    RBA_CALWUP_ANSWER_SCHEDULE_TIME);

                if( rba_CalWup_QueryResult_st.rb_errorCounter >= RBA_CALWUP_MAX_WD_ERROR_COUNTER)
                {   /* The error counter is greater than 5 (3) therefore a correct answer have to be
                    given to CY320 question to prevent that CY327 releases the Main Relays         */
                    QueryResponse_u32 = rba_CalWup_PerformCorrAnsw(rba_CalWup_QueryResult_st.rb_currentRequestMm);
                    /* write response to SPI Sequence                                                 */
                    (void)WdgIf_Rb_SetResponse(QueryResponse_u32);
                }
                else
                {   /* give wrong anser to increment error counter                                    */
                    (void)WdgIf_Rb_SetResponse(0);
                }
                /* set next schedule time for that process                                            */
                rba_CalWup_stExtWdtCom_en = RBA_CALWUP_TRANSMIT_ANSWER_E;
            }
        }
        break;

        case RBA_CALWUP_TRANSMIT_ANSWER_E:
        {

            /* calculate elapsed time since last transmission                                     */
            tiSystemTimeDiff_u32 = (Mcu_Rb_GetSysTicks()) - rba_CalWup_QueryResult_st.rb_timeStampLastTrans;

            /* check if the response time has already elapsed                                     */
            if (tiSystemTimeDiff_u32 > rba_CalWup_tiRespTime_u32)
            {

                /* transmit answer to CY327                                                           */
                if(WdgIf_Rb_Transmit() != E_NOT_OK)
                {
                    /* set next schedule time for that process                                            */
                    rba_CalWup_stExtWdtCom_en  = RBA_CALWUP_GET_QUESTION_E;
                }
            }
        }
        break;

        default:
        {
            /* do nothing, wait for CY327 reset, you should never come to this place              */

        }
        break;
    }
}

#define  RBA_CALWUP_STOP_SEC_CODE
#include RBA_CALWUP_MEMMAP_H

/* (RBA_CALWUP_ENABLE == STD_ON) */
#endif
/*! @} */
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
