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
 * ATS_SetIntvVal - Activates or deactivates an actuator test
 *
 * The function writes the given intervention value into the ATS intervention value array in case
 * the status is not FALSE (!= 0).
 * In any case the given status is written into the ATS status array
 *
 * \param   sint16    IntvVal       - Intervention value which should be set
 * \param   uint8     stTstDem      - actuator test status which should be set
 *                                    a status of 0 means to deactivate the test
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 * \retval  uint8                   : status of the function
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
uint8 ATS_SetIntvVal (sint16 IntvVal, uint8 stTstDem, uint8 numActrID)
{
    return (ATS_SetIntvValEx (IntvVal, stTstDem, numActrID, TRUE));
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END

#if ATS_U16_SUPPORT > 0
/**
 ***************************************************************************************************
 * ATS_SetIntvValu16 - Activates or deactivates an actuator test (uint16 support)
 *
 * The function writes the given intervention value into the ATS intervention value array in case
 * the status is not FALSE (!= 0).
 * In any case the given status is written into the ATS status array
 *
 * \param   uint16    IntvVal       - Intervention value which should be set
 * \param   uint8     stTstDem      - actuator test status which should be set
 *                                    a status of 0 means to deactivate the test
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 * \retval  uint8                   : status of the function
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
uint8 ATS_SetIntvValu16 (uint16 IntvVal, uint8 stTstDem, uint8 numActrID)
{
    return (ATS_SetIntvValEx ((sint16)IntvVal, stTstDem, numActrID, TRUE));
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END
#endif
/**
 ***************************************************************************************************
 * ATS_SetIntvValEx - Activates or deactivates an actuator test
 *
 * The function writes the given intervention value into the ATS intervention value array in case
 * the status is not FALSE (!= 0).
 * In any case the given status is written into the ATS status array
 *
 * \param   sint16    IntvVal       - Intervention value which should be set
 * \param   uint8     stTstDem      - actuator test status which should be set
 *                                    a status of 0 means to deactivate the test
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 * \param   bool      stUseConv     - TRUE: Use the conversion, FALSE: Use no conversion
 * \retval  uint8                   : status of the function
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
uint8 ATS_SetIntvValEx (sint16 IntvVal, uint8 stTstDem, uint8 numActrID, bool stUseConv)
{
    const  ATS_CfgDataSINT16TimerHeal_s *ATS_CfgData_p;                      /* structure pointer */
    sint32 Fac;
    sint16 Ofs;
    sint16 LowLim;
    sint16 UpLim;
    sint16 IntvVal_internalScaling;
    uint8  LimitMask;
    uint8  Norm;
    uint8  returnStatus = ATS_SETINTV_INACT;
    bool   stScaling_b;
    bool   stInLimit_b;

    if ((numActrID <= ATS_Max_Tst_Num) && (numActrID > 0))   /* the test ID is in the valid range */
    {
        ATS_CfgData_p = ATS_GetConfigByID(numActrID);        /* get address of calibrations label */

        if (stUseConv != FALSE)                  /* convert the given value into internal scaling */
        {
            Fac     = ATS_CfgData_p->CnvFac_C;
            Ofs     = ATS_CfgData_p->CnvOfs_C;
            Norm    = ATS_CfgData_p->CnvNorm_C;

            stScaling_b = ATS_CnvToInt(IntvVal, Fac, Ofs, Norm, &IntvVal_internalScaling);
            if (stScaling_b == FALSE)
            {
                returnStatus = ATS_SETINTV_INACT_CNV;       /* something went wrong with the conversion */
            }
        }
        else
        {
            IntvVal_internalScaling = IntvVal;
        }

		if(returnStatus != ATS_SETINTV_INACT_CNV)
		{
			if (stTstDem != FALSE)                                       /* process the tester demand */
			{
				LowLim = ATS_CfgData_p->LowLim_C;
				UpLim  = ATS_CfgData_p->UpLim_C;
				stInLimit_b = FALSE;                                                  /* check limits */
#if ATS_U16_SUPPORT > 0
#if ATS_SPCTMR_SUPPORT > 0                                     /* support of sint16 and uint16 values */
			if(((numActrID >= ATS_borderU16NoHeal)&&(numActrID < ATS_borderSensorHeal))||
					((numActrID >= ATS_borderU16Heal)&&(numActrID < ATS_borderSensorGen))||
					  (numActrID >= ATS_borderU16Gen))
#else
				if(numActrID >= ATS_borderU16Gen)
#endif
				{
					if (((uint16)IntvVal_internalScaling >= (uint16)LowLim)
						&&
						((uint16)IntvVal_internalScaling <= (uint16)UpLim))
					{
						stInLimit_b = TRUE;
					}
				}
				else                                                     /*support only sint16 values */
				{
#endif
					if ((IntvVal_internalScaling >= LowLim)
						&&
					   (IntvVal_internalScaling <= UpLim))
					{
						stInLimit_b = TRUE;
					}
#if ATS_U16_SUPPORT > 0
				}
#endif
				if (stInLimit_b != FALSE)                            /* OK, value is inside the limit */
				{
					LimitMask = ATS_CfgData_p->LimitTypeMsk_C; /* set ATS_stDem or SpcTmrFlag_u8 flag */
#if ATS_SPCTMR_SUPPORT > 0
					/* check ID is before Generic timer elements starts. ie., specific timer elements */
					if(numActrID < ATS_borderSensorGen)
					{                                                      /* monitoring except time */
						if(((FALSE==((ATS_stMon & ATS_IGNORE_TIMEMON)& LimitMask))&&      
							(FALSE==(TimeMonSpc[numActrID] & LimitMask)))&&        /* time monitoring */
							  (ATS_tmpTstStatus[numActrID] != FALSE))          /* callback monitoring */
						{                                              /* set flag as demand occurred */
							SpcTmrFlag_u8[numActrID] = ATS_TST_DEM_ACT;
							ATS_IntvVal[numActrID]   = IntvVal_internalScaling;      /* activate test */
							ATS_IntvVal_mp           = ATS_IntvVal[numActrID];

							ATS_TstStatus[numActrID] = ATS_SETINTV_ACT;
							ATS_TstStatus_mp         = ATS_TstStatus[numActrID];

							returnStatus             = ATS_SETINTV_ACT;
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
					else                                                    /* generic timer elements */
					{                                /* flag for monitoring, that tester is activated */
#endif
																		   /* check monitoring status */
						if((FALSE==(ATS_stMon & LimitMask))&&(ATS_tmpTstStatus[numActrID]!= FALSE))
						{
							ATS_stDemCntr ++;        /* increment demand counter as there is a demand */
							ATS_stDem |= ATS_TST_DEM_ACT;
							if(ATS_TstStatus[numActrID] != ATS_SETINTV_ACT)			 /* demand is new */
							{
								ATS_stDem |= ATS_TST_DEM_NEW;     /* set flag that new demand occured */
							}
							ATS_IntvVal[numActrID]   = IntvVal_internalScaling;      /* activate test */
							ATS_IntvVal_mp           = ATS_IntvVal[numActrID];

							ATS_TstStatus[numActrID] = ATS_SETINTV_ACT;
							ATS_TstStatus_mp         = ATS_TstStatus[numActrID];

							returnStatus             = ATS_SETINTV_ACT;
						}
						else                                 /* tester demand monitoring switched off */
						{                                 
							if(ATS_tmpTstStatus[numActrID] == FALSE)  /* callback monitoring failed */
							{
								/* Update test status to callback monitoring failed */
#if ATS_RCCACT_SC > 0
								ATS_TstStatus[numActrID] = ATS_SETINTV_INACT_CBK;
								returnStatus             = ATS_SETINTV_INACT_CBK;
#else
								ATS_TstStatus[numActrID] = ATS_SETINTV_INACT_MON;
								returnStatus             = ATS_SETINTV_INACT_MON;
#endif
								ATS_TstStatus_mp         = ATS_TstStatus[numActrID];						
							}					
							if(FALSE!=(ATS_stMon & LimitMask))  /* ATS monitoring failed */
							{
								/* Test inhibited by test monitoring module */
								ATS_TstStatus[numActrID] = ATS_SETINTV_INACT_MON;
								ATS_TstStatus_mp         = ATS_TstStatus[numActrID];

								returnStatus             = ATS_SETINTV_INACT_MON;
							}	
						}
#if ATS_SPCTMR_SUPPORT > 0
					}
#endif
				}
				else                                                 /* value is not inside the limit */
				{
					ATS_TstStatus[numActrID] = ATS_SETINTV_INACT_LIM;
					ATS_TstStatus_mp         = ATS_TstStatus[numActrID];
					returnStatus             = ATS_SETINTV_INACT_LIM;
				}
			}
			else
			{
				ATS_TstStatus[numActrID] = ATS_SETINTV_INACT_DEM;                  /* deactivate test */
				ATS_TstStatus_mp         = ATS_TstStatus[numActrID];
				returnStatus             = ATS_SETINTV_INACT_DEM;
			}

		}

    }
    else                                                 /* the test ID is not in the valid range */
    {
        ATS_TstStatus_mp         = ATS_SETINTV_INACT_RNG;
        returnStatus             = ATS_SETINTV_INACT_RNG;
    }
    return (returnStatus);                                           /*  MISRA RULE 82 VIOLATION: */
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END

/**
 ***************************************************************************************************
 * ATS_SetStatus - Set status of an actuator test
 *
 * The function writes the given status into the ATS status array
 *
 * \param   uint8     stTstDem      - Status of the actuator test
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
void ATS_SetStatus  (uint8 stTstDem, uint8 numActrID)
{
    ATS_TstStatus[numActrID] = stTstDem;
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END
