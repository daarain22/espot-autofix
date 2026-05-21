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

 /**************************************************************************************************
 *
 * Description : PowerTrain Torque Ratio
 *
 * component of: Vehicle
 *
 **************************************************************************************************/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"



/* start of system constant check */
#ifndef TRQCONV_SY
  #error '>>>> TRQCONV_SY not defined!'
#endif
/* end of system constant check */


/*
 ***************************************************************************************************
 * private Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */


#include "dsm.h"
#include "srvb.h"

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

void PT_TrqRat_Proc_Ini(void);
void PT_TrqRat_Proc(void);

/*


/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */

#include "pt_msg.h"

#include "pt_trqrat_dat.h"


/*
 ***************************************************************************************************
 * private Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * local Variables
 ***************************************************************************************************
 */

__PRAGMA_USE__pt__10ms__RAM__x16__START
static sint16 rTrqTmp1_s16;      /* Result value 1 for PT_Trq */
static sint16 rTrqTmp3_s16;      /* Result value for PT_TrqWoConvRat */
__PRAGMA_USE__pt__10ms__RAM__x16__END


/*
 ***************************************************************************************************
 * Description :  Initialization function for PT_TrqRat
 *
 * Input messages:   -
 *
 * Output messages:  -   PT_rTrq  (Powertrain Torque Ratio)
 *
 *
 ***************************************************************************************************
*/

void PT_TrqRat_Proc_Ini(void)
{
    /* Intialiise powertrain torque ratio with a default value */
    PT_rTrq = PT_rTrqWoConvRat = PT_rTrqDfl_C;

    /* Intialiise static local variable */
    rTrqTmp3_s16 = rTrqTmp1_s16 = 0;
}

/*
 ***************************************************************************************************
 * Description :  This process provides the torque ratio of the complete powertrain.
 *                The value can be read from CAN (if available) or calculated using
 *                transmission ratio. If the powertrain has no grip
 *                or the velocity is lower than an applicable parameter, an applicable value
 *                is used as powertrain ratio.
 *
 *
 * Input messages :  GlbDa_vX         (Current vehicle speed)
 *                   PT_stGrip        (Powertrain grip state)
 *                   PT_rTraGear      (Transmission torque ratio)
 *                   Gbx_rTrq         (Torque ratio received by CAN)
 *
 * Output messages:  PT_rTrq          (Powertrain Torque Ratio)
 *
 * Remarks     :
 *
 * Exceptions  :
 *
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__pt__NormalSpeed__START
void PT_TrqRat_Proc(void)
{

    /* Local variable definitions */
    bool   b_GlbDa_vX_PT_vMinTrqRat_Tmp; /*   GlbDa_vX >= PT_vMinTrqRat_C */
    bool   b_NoGrip_Tmp;                 /*  !PT_bGrip for MT else PT_bNoGrip */
    sint16 rTrqTmp2_s16;                 /* Result value 2 for PT_Trq */

    /* If PowerTrain grip present, then calculate the power train torque ratio.
       In case power train grip is not present, freeze the value of torque ratio (PT_rTrqTmp1_mp)
     */

    b_GlbDa_vX_PT_vMinTrqRat_Tmp = (bool)(GlbDa_vX >= PT_vMinTrqRat_C);

    if (PT_stTraType == TRA_MT)
    {
        b_NoGrip_Tmp = !(GET_PT_bGrip);
    }
    else
    {
        b_NoGrip_Tmp = PT_bNoGrip;
    }

    if((!(b_NoGrip_Tmp)) || (PT_swtTrqRatNoFrz_C))

    {

       rTrqTmp1_s16 = PT_rTraGear;

    }

    /* Update measuring point with intermediate result of power train torque ratio  */
    PT_rTrqTmp1_mp = rTrqTmp1_s16;

    /* condition for reading torque ratio value from CAN is enabled  */
    if(DSM_GetDscPermission(FId_PTTrqRatCANPtd) && PT_swtDetTypeCAN_C)
    {
        /* Read the value from CAN */
        rTrqTmp2_s16 = Gbx_rTrq;
    }
    /* condition for reading torque ratio value from CAN is not enabled  */
    else
    {
        /* Read the calculated value of torque ratio */
        rTrqTmp2_s16 = rTrqTmp1_s16;
    }

    /* Update the measuring point for torque ratio */
    PT_rTrqTmp2_mp = rTrqTmp2_s16;

    /* If current vehicle speed is more than a minimum value and the calculation result is valid */
    /* (GlbDa_vX >= PT_vMinTrqRat_C)*/
    if( b_GlbDa_vX_PT_vMinTrqRat_Tmp && (rTrqTmp2_s16 != PT_RINVLDCALCRSLT))
    {
        /* Update Power train Torque ratio with the calculated result */
        PT_rTrq = rTrqTmp2_s16;
    }
    else
    {
        /* Update Power train Torque ratio with a default value */
        PT_rTrq = PT_rTrqDfl_C;
    }

    if( (b_NoGrip_Tmp) && (! GET_Tra_bRTraCan) && (!PT_swtTrqRatNoFrz_C))
    {
       /* rTrqTmp3_s16 = rTrqTmp3_s16 ->  do noting only if  rTrqTmp3_s16 is static  */
    }
    else
    {
        rTrqTmp3_s16 = PT_rTraGear;

    }


    /*   (GlbDa_vX >= PT_vMinTrqRat_C) */
    if ((b_GlbDa_vX_PT_vMinTrqRat_Tmp) && (rTrqTmp3_s16 != PT_RINVLDCALCRSLT))
    {
        PT_rTrqWoConvRat = rTrqTmp3_s16;

    }
    else
    {
        PT_rTrqWoConvRat = PT_rTrqDfl_C;

    }

}
__PRAGMA_USE__CODE__pt__NormalSpeed__END
