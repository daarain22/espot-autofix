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


/**
 ***************************************************************************************************
 * \moduledescription
 * Interrupt handler activated at subblock end
 *
 * This file contains the interrupt handler function that is to be processed at the end of a
 * Teilblock (the length of which is configured within the config&ini strcut variable).
 *
 * \scope  INTERN
 ***************************************************************************************************
 */


 /* History for reference - module name changed from KnDet_TB2ndMFIntHandler
 *
 * 1.30; 0     04.06.2004 GES2KOR
 *   S: Macros from CORE used and comments updated
 *
 * 1.20; 0     17.03.2004 GES2KOR
 *    S: Referrence to PZM data removed and
 *         KnDetLTest_mfe() added
 *
 * 1.11; 3     16.02.2004 MNG2SI
 *   header included, non used variables and NESTOR header inserted
 *
 * 1.11; 2     11.02.2004 MNG2SI
 *   error correction subblock
 *
 * 1.11; 1     27.11.2003 MNG2SI
 *   copy PZM datas for DMA (temporary solution)
 *
 * 1.11; 0     03.11.2003 K3EED6_HT
 *   changes from Mn to adapt to his SW
 */

/*
 ***************************************************************************************************
 * change description:
 * MDG1
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 * Includes (import needed interfaces)
 ***************************************************************************************************
 */


#include "common.h"

#include "Std_Types.h"  /*include Standard Types for BSW*/
#include "KnDet_prot.h"  //confirm that implementation fits advertised user interface (API)
#include "rba_AdcDs.h"  /*include BSW-header for DS-converter*/
#include "rba_Dma.h"  /*include BSW-header for DMA*/
#include "rba_Reg.h"
#include "Mcu.h" /*include machine types*/

#ifdef KNDET_JDP_SW_ISR
#include RBA_REG_INTC_H
#endif

#include "kndet_pubconf.h" /*project specific configuration*/
#include "KnDetSigEval.h"   /* modul specific header file */
#include "kndet_fadcctl.h" /*Ds-Configuration*/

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

boolean KnDet_bStOvl ;         /*status : Teilblock interrupt ovelap*/
boolean KnDet_flgClrOvf;       /*state: cycle overflow is not cleared*/


/*
 ***************************************************************************************************
 * Variables: define globals
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables: declare/import public variables
 ***************************************************************************************************
 */




/*
 ***************************************************************************************************
 * Function declarations - static (hidden)
 ***************************************************************************************************
 */
 static uint8 KnDet_ISRSbBlkRunning;
 static uint32 KnDet_cntISRSbBlkBreak;
 static uint32 KnDet_newFADCDataEndAddressTmp;


/*
 ***************************************************************************************************
 * Function definitions - global
 ***************************************************************************************************
 */
 /* IGNORE RULE 2834: Second return path necessary as workaround for os-problem (break of ISR by ISR on same priority)*/
void KnDet_SubBlock_ISR(void)
{
    /* define local variables: */
    boolean KnDet_ConMeasWinEndtmp; /*saved status of KnDet_ConMeasWinEnd */

    /*Check if Routine is called twice*/
      if (KnDet_ISRSbBlkRunning>0)
      {
          KnDet_cntISRSbBlkBreak=KnDet_cntISRSbBlkBreak+1; /*counter for Events*/
#ifdef KNDET_JDP_SW_ISR /*acknowledge SW interrupt in case of JDP, requested at measurement window end*/
          if (KnDet_ConMeasWinEnd == TRUE)
          {

              INTC.SSCIR[KNDET_JDP_SW_ISR]=1;
          }
#endif
          return;
      }
      else
      {
          KnDet_ISRSbBlkRunning=1; /*set infomration that routine is running*/
      }

    /*  processing of this service handler may have two triggers:
        a real end of DMA fadc data transport ("Teilblock", "Subblock") or a SW request within the
        MFIntHandler to perform the rest to be done at measurement window end ("MFE"): */
    KnDet_ConMeasWinEndtmp = KnDet_ConMeasWinEnd;  /*get and store status*/

/*
    now decision is taken how to proceed:
    if tmp condition is false, this is a normal TBE interrupt. Even if MF(E) interrupts the
    further processing of THIS interrupt, we don't care. It will lead to another request
    of this interrupt and thus it will be processed a second time.
    If tmp condition is true, this is a re-use of TBE interrupt to process the fadc data that
    came up inbetween end of last TBE and MFE and additionally to do all to be done after the
    signal evaluation, which is: knock detection and regulation.
    Now there exists one special situation: it could be that THIS interrupt was first requested
    by DMA (as normal TB interrupt) but before the above status saving took place, MFE interrupted
    and set a request for THIS interrupt. Another TB interrupt would follow THIS one, although
    the paths within THIS one were already taken conform to MFE. So SW would interpret the second
    processing as if it were the first TB interrupt of the next MF. That's why we have to suppress
    this second processing. Suppressing is done by clearing the service request flag .
*/

    if (KnDet_ConMeasWinEndtmp == TRUE)
    {
        /*request reset of possibly set service request, only requests DMA interrupts
         * SW interrupt in case of JDP will ackknowledge at end*/
        KnDet_flgClrOvf = !rba_AdcDs_ClearCycleCounterOverflow(KNDET_DSCHN_SELECTION_EVAL);
    }

    /*Don't touch original flag KnDet_ConMeasWinEnd until the ackknowledge of the TRUE-status within
    the epilog (see below).*/


    if (KnDet_ConMeasWinEndtmp == FALSE)
    {  /*following action only for normal TBE interrupt (else: was already done if this is MFE follower):
        get ACTUAL end address. Might have changed since request of this TBE inter-
        rupt; thus number of data is not exactly the configured TB length!*/

        /* MISRA RULE 10.1 VIOLATION: Implicit conversion: unsigned long to unsigned int  KluWue:   */
        KnDet_newFADCDataEndAddressTmp = rba_AdcDs_GetWritePointerOffset(KNDET_DSCHN_SELECTION_EVAL);
    }
    else
    {
        KnDet_newFADCDataEndAddressTmp = KnDet_newFADCDataEndAddress;
    }


    /*general part of subblock interrupt:
    -----------------------------*/

    /* start here data processing something like this*/
    KnDetSigEval(KnDet_newFADCDataEndAddressTmp, KnDet_ConMeasWinEndtmp);

    /*MDG1 noch zu klaeren: Wie kann die Abfrage erfolgen*/
    if(rba_AdcDs_IsCycleCounterOverflow(KNDET_DSCHN_SELECTION_EVAL))
	{
 	    if(!( (KnDet_ConMeasWinEndtmp == FALSE) && (KnDet_ConMeasWinEnd == TRUE) ) )

                /*overlap flag should not be set for the last but one teilblock. The Teilblock triggered
                by Measurment window end ISR (software trigger) can overlap the previous one and this leads to setting
                of the KnDet_bStOvl flag always.

                MFE triggered  TB can overlap the previous TB in two ways:
                Case 1 : at the beginning of the TB ISR ,before 	KnDet_ConMeasWinEndtmp is calculated
                         In this case the Interrupt request is anyway cleared . hence it doesn't
                        affect the KnDet_bstOvl calculation.
                Case 2:  MFE triggers TB after the KnDet_ConMeasWinEndtmp of the previous TB is calculated
                         In this case the KnDet_bStOvl is not computed
                */
    		{
		       KnDet_bStOvl = TRUE;
		    }
	}

    if (KnDet_ConMeasWinEndtmp == TRUE)
    {
        /*special part of subblock interrupt: things only to be done at measurement window end*/

        KnDet_ConMeasWinEnd = FALSE;  /*acknowledge the flag set by measurement window end*/
#ifdef KNDET_JDP_SW_ISR /*acknowledge SW interrupt*/
        INTC.SSCIR[KNDET_JDP_SW_ISR]=1;
#endif

        KnDetControl_mfe();
        KnDet_bStOvl = FALSE;
        KnDet_flgClrOvf = FALSE;
#if NRADCKNKSIG_SC > 1
        KnDet_SetDsChnEval();
        KnDet_SetDmaChnEval();
#endif
     }
    KnDet_ISRSbBlkRunning=0; /*reset runnning flag*/
}





/*
 ***************************************************************************************************
 * Function definitions - static (hidden)
 ***************************************************************************************************
 */
