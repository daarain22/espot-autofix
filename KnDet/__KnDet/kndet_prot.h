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

#ifndef KNDET_PROT_H                                 /* protect multiple includes              */
#define KNDET_PROT_H


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes (declaration of public functions)
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Interrupt handler hooked to compare event of a GTM at measure window start and end
 *
 * This function is to be used as an interrupt routine triggered at compare event of a GTM
 * at measure window start and end (== gate) to process knock sensor
 * data and control knock detection functionality.
 *
 ***************************************************************************************************
 */
extern void KnDet_MeasWin_ISR(void);

/**
 ***************************************************************************************************
 * Interrupt handler for evaluation adc data at "Teilblockende" and rest of measure window end branch.
 *
 * This function is to be used as an interrupt routine triggered at "Teilblockende" (that is
 * every x DMA transfers configured by element to evaluate the knock sensor data
 * that is preprocessed by for knock detection. Also this handlers is triggered by hand
 * within the measure window END branch of MFIntHandler to process the not so urgent tasks of
 * the measure window end event at a lower interrupt level.
 ***************************************************************************************************
 */
extern void KnDet_SubBlock_ISR(void);

#ifndef KnDetControl_ModId
extern void KnDetControl_mfe(void);
extern void KnDetControl_mfehigh(void);
#endif

extern uint32 KnDet_newFADCDataEndAddress;  /*the actual FADC data DMA destination address
                                                  shared with MW interrupt*/
extern boolean KnDet_ConMeasWinEnd;                  /*flag for distinguishing the reason of a DMA
													end of block service */
//extern uint8  KnDet_stRstUnTx;
extern boolean KnDet_bStOvl;            /*interrupt overflow*/
extern boolean KnDet_flgClrOvf;         /*clear cycle overflow*/
extern boolean KnDet_bStTxUnErr;	    			  /*request lost status*/
/* _COMP<x>_PROT_H                                                                                */
#endif
