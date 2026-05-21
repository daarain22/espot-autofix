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


#define _CLTH_VD_C      /* Used by own header to determine that it is included by its owner.     */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "clth_vd_inf.h"          /* Interface header for the Virtual Driver */
#include "clth_dd_inf.h"          /* Interface header for the Device Driver */
#include "clth_vd_var_inf.h"      /* Interface header for the Variant in the Virtual device driver*/
#include "clth_vdautostrt_dat.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */
/**************************************************************************************************/
/*                                                                                                */
/* LOCAL DEFINES THAT ARE USED ONLY IN THIS FILE:                                                 */
/*                                                                                                */
/**************************************************************************************************/

static uint8 stDSQ;
static uint8 stNPLTested;
static uint8 stClth;
static uint8 stTstPrfm;

Clth_DeclInt_VD_m /* Declarations of VD */

/**************************************************************************************************/
/* Function Name        : Clth_VD_Proc_Ini()                                                      */
/* Function description : This process performs the following actions                             */
/*                          -- Output the Clth Sensor value                                       */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                                                                                                */
/* Return value         : Name                 Description                                        */
/*                        Clth_st              Clth Sensor value                                  */
/**************************************************************************************************/

void Clth_VD_Proc_Ini(void)
{
    Clth_DDInit_st
    Clth_VDVarInit
	Clth_DD_Ini();
}

/**************************************************************************************************/
/* Function Name        : Clth_VD_Proc()                                                          */
/* Function description : This process performs the following actions                             */
/*                          -- Get the Debounced Clth Sensor value                                */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                                                                                                */
/* Return value         : Name                 Description                                        */
/*                        Clth_st              Clth Sensor value                                  */
/**************************************************************************************************/

void Clth_VD_Proc(void)
{

    /* Variant VD local declarions */
    Clth_DeclLocal_VD_m

    /* Get the Clth value from DD */
    stClth = Clth_DDGet_st(bDiaEna);

    stTstPrfm = Clth_VD_TstPrfm();

    /* Error Monitoring */
    Clth_VDErrMon

    /* Variant macro for updating message: clutch status */
    Clth_VDVar

    /* report the signal quality to DSM */
    DSM_RepSignalQuality(DSQ_Clth, stDSQ);
	
	Clth_flgGnrlErr = !DSM_GetDscPermission(FId_ClthGnrlErr);

}

/**************************************************************************************************/
/* Function Name        : Clth_VD_TstPrfm()                                                       */
/* Function description : This process a validity check                                           */
/*                          -- Clth_stTstPrfm is set                                              */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                                                                                                */
/* Return value         : Name                 Description                                        */
/*                        Clth_stTstPrfm       Validity check performed                           */
/**************************************************************************************************/

uint8 Clth_VD_TstPrfm(void)
{

    uint8  stAutoStrtCond;
	uint8  stAutoStrtEnaCond;
    uint8  stVal;
    bool   bFIdSt;                          /* state of interlock related FIds          */
    static SrvB_SWTmrS16 tmrTotPres;        /* timer to detect both signals pressed     */
    static SrvB_SWTmrS16 tmrTotNoPres;      /* timer to detect both signals not pressed */
    static bool stPresOK;                   /* Pressed Status is OK                     */
    static bool stNoPresOK;                 /* Not Pressed Status is OK                 */
    static bool stClthTotPres;              /* Status of Clutch, EPB and Interlock;     */
                                            /* TRUE if all signals are pressed          */
    static bool stClthTotNoPres;            /* Status of Clutch, EPB and Interlock      */
                                            /* TRUE if all signals are not pressed      */
    /* used for calculating Clth_stTstPrfm */
    bool flgERT15TstPrfmRst;
    bool flgERTstPrfmRst;
	bool stExtStrt;
	bool stDeActvStrt;


    if(Clth_swtSig == CONNECT_EPB || Clth_swtSig == CONNECT_DIO)
    {
        /* The value from the clutch pedal sensor is used (Clth_st) */
        stVal = Clth_flgStCluDeb;
        
        stExtStrt = (SrvB_GetBit(StrtCtl_stStA,1));
         
        stDeActvStrt = (SrvB_GetBit(StrtCtl_stStA,3));	 
		
		if(!((stExtStrt) || (stDeActvStrt)))
		{
		   stAutoStrtCond = Clth_bAutoStrtEnaCond;
        }
        else
        {		
            stAutoStrtCond = TRUE;
        }
		
		if(!((stExtStrt) || (stDeActvStrt)))
		{
		   stAutoStrtEnaCond = Clth_bAutoStrtEnaCond;
        }
        else
        {		
            stAutoStrtEnaCond = FALSE;
        }
		

        /****************** Error Monitoring for Interlock Signal ***********************/
        if (stClthTotPres == FALSE)
        {
            /* ststClthTotPresClthTotPres is TRUE when the four signals state pressed */
            stClthTotPres = (bool)( stVal
                                    && stAutoStrtCond
                                    && ( (!(SrvB_GetBit(Clth_stDiag, CLTH_STDIAG_EPB_BP)))
                                         ||  (Com_rClthPos > Clth_rEPBThresClth_C) ) );
        }

        if (stClthTotNoPres == FALSE)
        {
            /* stClthTotNoPres is TRUE when the four signals state not pressed */
            stClthTotNoPres = (bool)( (!(stVal || stAutoStrtEnaCond))
                                        && ( (!(SrvB_GetBit(Clth_stDiag, CLTH_STDIAG_EPB_BP)))
                                             ||  (Com_rClthPos < Clth_rEPBThresNoPrsd_C) ) );
        }

        if ( SrvB_TestSWTmrS16(&tmrTotPres) )
        {
            if ( stClthTotPres != FALSE )
            {
                SrvB_StartSWTmrS16(&tmrTotPres);
            }
        }
        else
        {
            if ( stClthTotPres != FALSE )
            {
                if (SrvB_DiffSWTmrS16(&tmrTotPres) >= Clth_tiTestSig_C)
                {
                    /* stop timer */
                    SrvB_StopSWTmrS16(&tmrTotPres);

                    /* set marker for Test perform signal */
                    stPresOK = TRUE;
                }
            }
			else
			{
					/* stop timer */
                    SrvB_StopSWTmrS16(&tmrTotPres);
			}
        }

        if ( SrvB_TestSWTmrS16(&tmrTotNoPres) )
        {
            if ( stClthTotNoPres != FALSE )
            {
                SrvB_StartSWTmrS16(&tmrTotNoPres);
            }
        }
        else
        {
            if ( stClthTotNoPres != FALSE )
            {
                if (SrvB_DiffSWTmrS16(&tmrTotNoPres) >= Clth_tiTestSig_C)
                {
                    /* stop timer */
                    SrvB_StopSWTmrS16(&tmrTotNoPres);

                    /* set marker for Test perform signal */
                    stNoPresOK = TRUE;
                }
            }
			else
			{
					/* stop timer */
                    SrvB_StopSWTmrS16(&tmrTotNoPres);
			}
        }

        /* Conditions to set the test perform status */
        if ( (stPresOK != FALSE) && (stNoPresOK != FALSE) )
        {
            /* Test perform not possible */
            Clth_stTstPrfm = TRUE;
        }
                
        bFIdSt = (DSM_GetDscPermission(FId_ClthRstTstPrfm) == FALSE);        

        flgERT15TstPrfmRst = SrvB_EdgeRising((bool)(T15_st > 0), &flgERT15TstPrfmRstOld);
        flgERTstPrfmRst = SrvB_EdgeRising((bool)(bFIdSt), &flgERTstPrfmRstOld);

        SrvB_RSFF((bool)(flgERT15TstPrfmRst != FALSE),
                  (bool)(flgERTstPrfmRst != FALSE),
                  &flgFFTstPrfmRst);

        /* Conditions to reset the test perform status */
        if ( (flgFFTstPrfmRst != FALSE) || (flgERT15TstPrfmRst != FALSE) )
        {
            /* Test perform not possible */
            Clth_stTstPrfm = FALSE;
            stPresOK = FALSE;
            stNoPresOK = FALSE;
        }
        if(flgERT15TstPrfmRst != FALSE)
        {
            stClthTotPres = FALSE;
            stClthTotNoPres = FALSE;
        }
    }
    return (Clth_stTstPrfm);
}
