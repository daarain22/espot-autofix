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







#ifndef _CLTH_DD_INL_H
#define _CLTH_DD_INL_H


/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */

#if (CLTH_DD_INLINE_ENABLE != 0)
  #define CLTH_DD_INLINE LOCAL_INLINE       /* inline implementation for comp<x> on   */
#else
  #define CLTH_DD_INLINE                         /* inline implementation for comp<x> off  */
#endif


/**********************************************************************************************/
/*                                                                                            */
/*                     Static Variables for MACRO                                             */
/*                                                                                            */
/**********************************************************************************************/
static SrvX_DebounceState_t Clth_DebState;      /* Debounce struct for digital Clth           */
static SrvB_SWTmrS16 tmrClthEPBSensErr;
static bool stClthEPB;                        /* status of clutch from EPB */
static bool stClthOPN;
static bool flgERTstPrfmDDOld;                /* old value of Clth_stTstPrfm for edge rising */
static bool flgFFClthEPBSensErr;              /* value of RSFF for DFC_ClthEPBSensErr */
static bool flgERT15DDOld;                    /* old value of T15_st */

/*Prototype Declaration                                                                       */
CLTH_DD_INLINE uint8 Clth_DDGet_st(bool bDiaEna);
CLTH_DD_INLINE void Clth_DD_Ini(void);

/*
****************************************************************************************************
* Implementation of Inline functions
****************************************************************************************************
*/

CLTH_DD_INLINE void Clth_DD_Ini(void)
{
    /* reset EdgeRising for T15_st */
	flgERT15DDOld = FALSE;
}

/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */

CLTH_DD_INLINE uint8 Clth_DDGet_st(bool bDiaEna)
{

    uint8 stIntVal     = 0;                     /* status of clutch */
    uint8 stClthDIO    = 0;                     /* status of clutch from DIO */
    static bool stEPBerror;                            /* EPB error status */
    bool flgTstPrfmER;                          /* TRUE: rising edge of Clth_stTstPrfm */
	static bool flgERT15=0;                   /* TRUE: rising edge of T15_st detected */
	static bool stEPBDebError = 0;                    
	
    switch(Clth_swtSig)
    {

        /* Signal is read from DIO HWE */
        case CONNECT_DIO:
        /* OR */
        /* Signal comes over EPB */
        case CONNECT_EPB:

        /* EPB specific part */
        if (Clth_swtSig == CONNECT_EPB)
        {

            /* Check whether there is any frame error before checking clutch information */
            if (DSM_GetDscPermission(FId_ClthEPBSensErr) != FALSE)
            {

             /* check Clth status and EPBSens error for CAN  V4 */
            #if COMVERS_SC == COMVERS_V4V5

                /* Clutch EPB status */
                stClthEPB = (bool)(Com_stClthModlRng == COM_STCLTHMODLRNG_IN);

                /* EPB Sens error status updation for V4 */
                stEPBerror = (bool)((Com_stClthModlRng == COM_STCLTHMODLRNG_INAC) ||(Com_stClthModlRng == COM_STCLTHMODLRNG_DEF));

            #else /* check Clutch status and EPBSense error for CAN V6 */

                /* status clutch as closed */
                stClthEPB = FALSE;

                /* EPB Sens error status updation for V4 */
                stEPBerror = (Com_rClthPos == MAXSINT16);

                /* EPB signal validity status */
                Clth_stEPBSigVld = !(stEPBerror || (Com_rClthPos == PRC_ZERO));

            #endif

                /* EPB Sense error status */
                stEPBerror = (  stEPBerror
                             && SrvB_GetBit(Clth_stDiag, CLTH_STDIAG_EPBERR_BP) );
							 
			    flgERT15 = SrvB_EdgeRising((bool)(T15_st != FALSE), &flgERT15DDOld);
							 
			    if(flgERT15 != FALSE)
                {
                    SrvB_StopSWTmrS16(&tmrClthEPBSensErr);
                }
                else
                {   /* do nothing */
                }
							 
				if ( SrvB_TestSWTmrS16(&tmrClthEPBSensErr) != FALSE )
                {
                    if ( stEPBerror != FALSE )
                    {
                        SrvB_StartSWTmrS16(&tmrClthEPBSensErr);
                    }
                    else
                    {   /* do nothing */
                    }
                }
                else
                {
                    if ( stEPBerror != FALSE )
                    {
                        if (SrvB_DiffSWTmrS16(&tmrClthEPBSensErr) >= Clth_tiClthEPBSensErr_C)
                        {
                            /* stop timer */
                            SrvB_StopSWTmrS16(&tmrClthEPBSensErr);
                            /* set marker for Test perform signal */
                            stEPBDebError = TRUE;
                        } 
                    }
                    else
                    {   
						/* stop timer */
                        SrvB_StopSWTmrS16(&tmrClthEPBSensErr);					
                    }
                }
                if ( stEPBerror == FALSE )
                {
				    stEPBDebError = FALSE;
                }				
          		if (bDiaEna != FALSE)
                {
                    /* check rising edge of Test_iO (Clth_stTstPrfm) */
                    flgTstPrfmER = SrvB_EdgeRising((bool)(Clth_stTstPrfm != FALSE),
                                       &flgERTstPrfmDDOld);
                    /* evaluate state of RSFF */
                    if(SrvB_RSFF((bool)(flgTstPrfmER),
                           (bool)(stEPBDebError),
                           &flgFFClthEPBSensErr) != FALSE)
                    {
                        (void)DSM_DebRepCheck( DFC_ClthEPBSensErr
                             ,DSM_CHECK_RESULT_DEF
                             ,0
                             ,(uint32)DT
                             );
                    }
                    else
                    {
                        (void)DSM_DebRepCheck( DFC_ClthEPBSensErr
                             ,DSM_CHECK_RESULT_OK
                             ,0
                             ,(uint32)DT
                             );
                    }
                }
                else
                {  
					/* Freeze the last status of DFC_ClthEPBSensErr    and  stop timer*/					 
                     SrvB_StopSWTmrS16(&tmrClthEPBSensErr);
                }
            }
            else
            {
                /* EPB signal set as not valid */
                Clth_stEPBSigVld = FALSE;                      
                /* Freeze the last status of DFC and clutch status   and stop debounce timer*/				
				SrvB_StopSWTmrS16(&tmrClthEPBSensErr);
            }

            /* Is clutch open ?? */
            if (stClthEPB != FALSE)
            {
                /* Set the Bit 5 of the status message Clth_st to indicate Status is from EPB     */
                SrvB_SetBit(stIntVal, CLTH_ST_EPB_BP);

                /* if there is no EPB error set bit 0  */
                if (DSM_GetDscPermission(FId_ClthEPB) != FALSE)
                {
                    stClthOPN = TRUE;  /* Freeze Bit 0 status  */
                }
                if (stClthOPN != FALSE)
                {
                    SrvB_SetBit(stIntVal, CLTH_ST_OPN_BP);
                }
            }

        }
        /*end EPB specific part */


        /* DIO and EPB common part */

        {    /* read Value from DIO */
            Clth_stRaw = Dio_Get(Clth_I_D);

            /* Debounce the Raw Value */
            stClthDIO = SrvX_Debounce(   Clth_stRaw
                                       ,&Clth_DebState
                                       ,&Clth_Deb
                                       ,DT
                                     );
			/* message for debounced signal of clutch state */						 
            Clth_flgStCluDeb = stClthDIO;
			
            /* Check if  - EPB Status is Clth pressed and     */
            /*             DIO is not pressed                 */
            /*           --> The value on the CAN will be set */
            if ( ( Clth_swtEPBChk_C     == FALSE                )  &&
                 ( (stClthDIO == FALSE) && (stClthEPB != FALSE) )
               )
            {
                stClthDIO = TRUE;
            }

            /* The DIO Value will be sended via CAN to the other ECU's */
            Clth_stIntDebVal = stClthDIO;

            /* If the Cluth is pressed */
            if (stClthDIO != FALSE)
            {
                /* Set Bit 6 of the status message Clth_st to indicate Status open/closed from DIO */
                /* Caution: Will also be set if                                                    */
                /*   EPB Status is Clth pressed and                                                */
                /*   DIO is not pressed                                                            */
                SrvB_SetBit(stIntVal, CLTH_ST_DIO_BP);

                /* Set Bit 0 of the status message Clth_st to indicate Status open/closed */

                if ( (  Clth_swtSig == CONNECT_DIO) ||
                     ( (Clth_swtSig == CONNECT_EPB) && (Clth_swtEPBChk_C != FALSE) )
                   )
                {
                    SrvB_SetBit(stIntVal, CLTH_ST_OPN_BP);
                }
            }
            break;
        }

        /* Signal comes over CAN - Gbx ECU*/
        case CONNECT_CAN:
        {
            stIntVal =  Com_stClth ;

            if (Clth_swtDetSlipOpn_C && (Com_stClth == 0x02))
            {
                SrvB_SetBit(stIntVal, CLTH_ST_OPN_BP);
            }

            /* Check for the frame errors and the battery voltage threshold for clutch diagnosis */
            if ((DSM_GetDscPermission(FId_ClthSigErr) != FALSE) && (bDiaEna != FALSE))
            {
                /* if Com_stClth.7 = 1,  then set SIG DFC */
                (void)DSM_DebRepCheck( DFC_ClthSig
                                     , (((SrvB_GetBit(Com_stClth, CLTH_ST_ERR_BP)) != FALSE) ?
                                             DSM_CHECK_RESULT_DEF  :
                                             DSM_CHECK_RESULT_OK )
                                     , 0
                                     , (uint32) DT );
            }
            else
            {
                /* Freeze the last status of DFC */
            }

            /* Check for the frame errors and the battery voltage threshold for clutch diagnosis */
            if ((DSM_GetDscPermission(FId_ClthErr) != FALSE) && (bDiaEna != FALSE))
            {
                /* if Com_stClthErr is SET, then set ComErr DFC */
                (void)DSM_DebRepCheck( DFC_ClthErr
                                     , ((Com_stClthErr != FALSE)  ?
                                             DSM_CHECK_RESULT_DEF  :
                                             DSM_CHECK_RESULT_OK )
                                     , 0
                                     , (uint32) DT );
            }
            else
            {
                /* Freeze the last status of DFC */
            }

            Clth_stIntDebVal = stIntVal;
            break;
        }

        /* Signal comes over Park / Neutral position from Gearbox */
        case CONNECT_PN:
        {
            /* Read the Clth value from P/N Position of gear module  */
            if ( Clth_swtPNEna_C && (Gbx_stPNPos)
               )
            {
                SrvB_SetBit(stIntVal, CLTH_ST_OPN_BP);
            }
            Clth_stIntDebVal = stIntVal;
            break;
        }

        default:
        {
           stIntVal = 0;
           Clth_stIntDebVal = stIntVal;
           break;
        }

    }
    return (stIntVal);
}

#endif
