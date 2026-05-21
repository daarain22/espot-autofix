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

#ifndef _CLTH_VD_PUB_H                                  /* protect multiple includes             */
#define _CLTH_VD_PUB_H

/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */
    /* defines for message Clth_st */
    #define CLTH_ST_OPN_BP        0          /* clutch is open                                    */
    #define CLTH_ST_SLIP_BP       1          /* clutch is slipping                                */
    #define CLTH_ST_SLIPOPN_BP    2          /* clutch is slipping open                           */
    #define CLTH_ST_SLIPCLSD_BP   3          /* clutch is slipping closed                         */
    #define CLTH_ST_AUTOSTRT_BP   4          /* clutch Automatic Start Signal                     */
    #define CLTH_ST_EPB_BP        5          /* clutch status from EPB                            */
    #define CLTH_ST_DIO_BP        6          /* clutch status from DIO                            */
    #define CLTH_ST_ERR_BP        7          /* error in clutch signal or signal invalid          */

    #define CLTH_ST_CLSD_MSK      0x00       /* Bit mask for clutch is open                       */
    #define CLTH_ST_OPN_MSK       0x01       /* Bit mask for clutch is open                       */
    #define CLTH_ST_SLIP_MSK      0x02       /* Bit mask for clutch is slipping                   */
    #define CLTH_ST_SLIPOPN_MSK   0x04       /* Bit mask for clutch is slipping open              */
    #define CLTH_ST_SLIPCLSD_MSK  0x08       /* Bit mask for clutch is slipping closed            */

    /* defines of ConvCD_stClth (clutch state) */
    #define CONVCD_STCLTH_OPN_BP        0             /* clutch is open                           */
    #define CONVCD_STCLTH_SLIP_BP       1             /* clutch is slipping                       */
    #define CONVCD_STCLTH_SLIPOPN_BP    2             /* clutch is slipping open                  */
    #define CONVCD_STCLTH_SLIPCLSD_BP   3             /* clutch is slipping closed                */
    #define CONVCD_STCLTH_ERR_BP        7             /* error in clutch signal or signal invalid */


    #define CONVCD_STCLTH_CLSD_MSK      0x00          /* clutch is open                           */
    #define CONVCD_STCLTH_OPN_MSK       0x01          /* clutch is open                           */
    #define CONVCD_STCLTH_SLIP_MSK      0x02          /* clutch is slipping                       */
    #define CONVCD_STCLTH_SLIPOPN_MSK   0x04          /* clutch is slipping open                  */
    #define CONVCD_STCLTH_SLIPCLSD_MSK  0x08          /* clutch is slipping closed                */
    #define CONVCD_STCLTH_ERR_MSK       0x80          /* error in clutch signal or signal invalid */

    /* defines for Clth_stDiag */
    #define CLTH_STDIAG_EPB_BP          0     /* Activation of diagnosis of clutch pedal over EPB */
    #define CLTH_STDIAG_EPBILK_BP       1     /* Activation of diagnosis of clutch interlock      */
    #define CLTH_STDIAG_EPBERR_BP       2     /* Activation of Plausibility of EPB error value    */

	/* defines for message Clth_st */

	#define CLTH_ST_GBXPN_BP     		0


/*
 ***************************************************************************************************
 * type defs and enums
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

void Clth_VD_Proc_Ini(void);
void Clth_VD_Proc(void);
uint8 Clth_VD_TstPrfm(void);


#endif                                                  /* _CLTH_VD_PUB_H                        */
