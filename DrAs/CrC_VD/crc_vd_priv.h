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
 #ifndef _CRC_VD_PRIV_H                                  /* protect multiple includes              */
    #define _CRC_VD_PRIV_H                              /* obsolete when consolidation is ready   */
/*
 ***************************************************************************************************
 * \moduledescription
 *                      Private  header of the VD for CRC
 *
 * \scope               [INTERN]
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define WAIT_ENABLE_ON    0
#define SET_ENABLE_ON     1
#define WAIT_MNSWT_ON     2
#define SET_FAILURE       3
#define SET_MNSWT         4
#define SET_HS_HOLD_FAULT 5
#define WAIT_ENABLE_OFF   6
#define SET_ENABLE_OFF    7

#define PANEL_MSK 3
#define PANEL_NOTLRN 8
#define PANCOD_ONE 0
#define PANCOD_TWO 1
#define SIXPOS_ONE 1
#define SIXPOS_FIVE 5
#define PANEL_LRNMSK 7
#define PANEL_TWOSTP 3
#define PANCOD_THREE 2
#define PANCOD_FOUR  3


/* Defines for CrC_stErr bitwise updation */
#define CRC_CSERR_BP        0
#define CRC_CNTERR_BP       1
#define CRC_PANERR_BP       2
#define CRC_PANPLSERR_BP    3
#define CRC_HWERR_BP        4
#define CRC_TOERR_BP        5
#define CRC_RXERR_BP        6
#define CRC_MSGERR_BP       7

/* Different states for tip detection */
#define NO_TIP            0
#define DEB_STPONE        1
#define DEB_STPTWO_STPONE 2
#define STPONE            3
#define STPTWO            4


/* defines to hold the step size in case of long step */
#define TIPDOWN_STEPSIZE 5
#define TIPUP_STEPSIZE   9


#endif /* _CRC_VD_PRIV_H */
