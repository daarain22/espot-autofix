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


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "ats_inf.h"
#include "ats_priv.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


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



/**
 ***************************************************************************************************
 * ATS_SetDfltVal - Set actuator to its default value
 *
 * The function writes the corresponding default value into the ATS intervention value array in
 * case the status is not FALSE (!= 0).
 * In any case the given status is written into the ATS status array
 *
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 * \retval  uint8                   : status of the function
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
uint8 ATS_SetDfltVal (uint8 numActrID)
{
    const  ATS_CfgDataSINT16TimerHeal_s *ATS_CfgData_p;                      /* structure pointer */
    sint16 DfltVal_s16;                                                 /* temp for default value */
    uint8  LimitMask;                                                  /*Limit mask from structure*/
    uint8  returnStatus = ATS_SETINTV_INACT;                           /* returnStatus */
    bool   stInLimit_b;

    if ((numActrID <= ATS_Max_Tst_Num) && (numActrID > 0))   /* the test ID is in the valid range */
    {
        ATS_CfgData_p = ATS_GetConfigByID(numActrID);
	    DfltVal_s16 = ATS_CfgData_p->DfltVal_C; 
        stInLimit_b = FALSE;                                                      /* check limits */

#if ATS_U16_SUPPORT > 0
        #if ATS_SPCTMR_SUPPORT > 0
		if(((numActrID >= ATS_borderU16NoHeal)&&(numActrID < ATS_borderSensorHeal))||
			    ((numActrID >= ATS_borderU16Heal)&&(numActrID < ATS_borderSensorGen))||
				  (numActrID >= ATS_borderU16Gen))
		#else
		if(numActrID >= ATS_borderU16Gen)
        #endif			    
		{
			if (((uint16)DfltVal_s16 >= (uint16)(ATS_CfgData_p->LowLim_C))
                &&
                ((uint16)DfltVal_s16 <= (uint16)(ATS_CfgData_p->UpLim_C)))
            {
                stInLimit_b = TRUE;
            }
        }
        else                                                         /*support only sint16 values */
        {
#endif          
            if ((DfltVal_s16 >= ATS_CfgData_p->LowLim_C)
                &&
                (DfltVal_s16 <= ATS_CfgData_p->UpLim_C))
            {
                stInLimit_b = TRUE;
            }
#if ATS_U16_SUPPORT > 0
        }
#endif
        if (stInLimit_b != FALSE)                                /* OK, value is inside the limit */
        {           
                                                           /* set ATS_stDem or SpcTmrFlag_u8 flag */
			LimitMask =  ATS_CfgData_p->LimitTypeMsk_C;
#if ATS_SPCTMR_SUPPORT > 0
				/* check ID is before Generic timer elements starts. ie., specific timer elements */
			if(numActrID < ATS_borderSensorGen)
			{                                                     /* other monitoring except time */
                if(((FALSE==((ATS_stMon & ATS_IGNORE_TIMEMON) & LimitMask))&&    
					(FALSE==(TimeMonSpc[numActrID] & LimitMask)))&&            /* time monitoring */
					  (ATS_tmpTstStatus[numActrID]!= FALSE))               /* callback monitoring */
                {                                                  /* set flag as demand occurred */
                    SpcTmrFlag_u8[numActrID] = ATS_TST_DEM_ACT; 
					ATS_IntvVal[numActrID] = DfltVal_s16;
                    ATS_IntvVal_mp         = ATS_IntvVal[numActrID];
                                     
                    ATS_TstStatus[numActrID] = ATS_SETINTV_ACT;     
                    ATS_TstStatus_mp         = ATS_TstStatus[numActrID];

                    returnStatus = ATS_SETINTV_ACT;
                }
                else
                {  
     				if(ATS_tmpTstStatus[numActrID] == FALSE)        /* callback monitoring failed */
					{
#if ATS_RCCACT_SC > 0
						ATS_TstStatus[numActrID] = ATS_SETINTV_INACT_CBK;
						returnStatus             = ATS_SETINTV_INACT_CBK;
#else
						ATS_TstStatus[numActrID] = ATS_SETINTV_INACT_MON;
						returnStatus             = ATS_SETINTV_INACT_MON;
#endif
						ATS_TstStatus_mp         = ATS_TstStatus[numActrID];	
					}											  /* other monitoring except time */
					if((FALSE!=((ATS_stMon & ATS_IGNORE_TIMEMON) & LimitMask))||    
					   (FALSE!=(TimeMonSpc[numActrID] & LimitMask)))     /* ATS monitoring failed */
					{
						/* Test inhibited by test monitoring module */
						ATS_TstStatus[numActrID] = ATS_SETINTV_INACT_MON;
						ATS_TstStatus_mp         = ATS_TstStatus[numActrID];
			   
						returnStatus = ATS_SETINTV_INACT_MON;
					}	
                }						   
		    }                   
			else                                                        /* generic timer elements */
			{
#endif				
                                                                       /* check monitoring status */
				if((FALSE==(ATS_stMon & LimitMask))&&(ATS_tmpTstStatus[numActrID]!= FALSE))
                {
                    ATS_stDemCntr ++;            /* increment demand counter as there is a demand */				
                    ATS_stDem |= ATS_TST_DEM_ACT;
				    if(ATS_TstStatus[numActrID] != ATS_SETINTV_ACT)              /* demand is new */
                    {
                        ATS_stDem |= ATS_TST_DEM_NEW;         /* set flag that new demand occured */
                    }
				    ATS_IntvVal[numActrID] = DfltVal_s16;
                    ATS_IntvVal_mp         = ATS_IntvVal[numActrID];
                                     
                    ATS_TstStatus[numActrID] = ATS_SETINTV_ACT;     
                    ATS_TstStatus_mp         = ATS_TstStatus[numActrID];

                    returnStatus = ATS_SETINTV_ACT;
				}
				else
				{
				     if(ATS_tmpTstStatus[numActrID] == FALSE)       /* callback monitoring failed */
					{
#if ATS_RCCACT_SC > 0
						ATS_TstStatus[numActrID] = ATS_SETINTV_INACT_CBK;
						returnStatus             = ATS_SETINTV_INACT_CBK;
#else
						ATS_TstStatus[numActrID] = ATS_SETINTV_INACT_MON;
						returnStatus             = ATS_SETINTV_INACT_MON;
#endif
						ATS_TstStatus_mp         = ATS_TstStatus[numActrID];	
					}											
					if(FALSE!=(ATS_stMon & LimitMask))                   /* ATS monitoring failed */
					{
						/* Test inhibited by test monitoring module */
						ATS_TstStatus[numActrID] = ATS_SETINTV_INACT_MON;
						ATS_TstStatus_mp         = ATS_TstStatus[numActrID];
			   
						returnStatus = ATS_SETINTV_INACT_MON;
					}
				}
				
#if ATS_SPCTMR_SUPPORT > 0
            }
#endif
        }
    
        else                                                     /* value is not inside the limit */
        {
            ATS_TstStatus[numActrID] = ATS_SETINTV_INACT_LIM;
            returnStatus = ATS_SETINTV_INACT_LIM;
        }
    }
    else                                                 /* the test ID is not in the valid range */
    {      
        ATS_TstStatus_mp         = ATS_SETINTV_INACT_RNG;
        returnStatus             = ATS_SETINTV_INACT_RNG;
    }
    return (returnStatus);
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END
