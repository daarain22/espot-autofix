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

#ifndef KNDET_PUBCONF_H                             /* protect multiple includes              */
#define KNDET_PUBCONF_H


/***************************************************************************************************/
                                      /*  Assignment AdcDS Channel to knocksensor */
/***************************************************************************************************/


#define KNDET_NUMDSCHNTOKNKSENS1 0 /*asignment of AdcDs Channel to knock sensor 1 = number in KnDet_AdcDs_Chnx x-1*/
//#define KNDET_NUMDSCHNTOKNKSENS2 1 /*asignment of AdcDs Channel to knock sensor 2 = number in KnDet_AdcDs_Chnx x-1*/
//#define KNDET_NUMDSCHNTOKNKSENS3 2 /*asignment of AdcDs Channel to knock sensor 3 = number in KnDet_AdcDs_Chnx x-1*/
//#define KNDET_NUMDSCHNTOKNKSENS4 0 /*asignment of AdcDs Channel to knock sensor 4 = number in KnDet_AdcDs_Chnx x-1*/

/***************************************************************************************************/
                                      /*  JDP Assignment of SW-ISR */
/***************************************************************************************************/
//#define KNDET_JDP_SW_ISR 28 /*Number of used SW interrupt, if not used please comment*/

extern sint16 KnDet_SigEvalMem[];
/***************************************************************************************************/
									  /*  Workaround IFX Dev3 A-Step*/
/***************************************************************************************************/
#define KNDET_TWO_ISR  /* If defined, an IR will be raised at the beginning and the end of the gate measurement window. - If not defined, IR will only raised at the end */
#define KNDET_IFXDEV3A_WO /*Gate Workaround for IFX Dev3 A-Step*/

/***************************************************************************************************/
									  /*  Workaround JDP */
/***************************************************************************************************/
//#define KNDET_WA_JDP_RAM /*Usage of systemram for DMA transfer*/
//#define KNDET_WA_JDP_GATE /*Usage of DMA Workaround for gate*/
//#define KNDET_WA_JDP_GTM14 /*Usage of GTM 1.4*/


#endif










