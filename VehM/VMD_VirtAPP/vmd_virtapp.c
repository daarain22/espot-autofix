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

/***************************************************************************************************
 *
 * Description : The function calculates a virtual accelerator pedal value, based on the
 *               coordinated torque demand (VMD_trqDes)
 *
 * Component of: VMD (Vehicle motion demand)
 *
 **************************************************************************************************/

#ifndef _COMMON_H
#include "common.h"
#endif

#include "vmd_virtapp_inf.h"


/*
 ***************************************************************************************************
 * Local Type definitions
 ***************************************************************************************************
 */

/*
 *********************************************************************
 * Prototypes
 *********************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Description    : Init process of VMD_VirtAPP_Proc
 *
 * Input messages :
 *
 * Output messages:
 *
 * Exceptions  :
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__vehmot__LowSpeed__START
void VMD_VirtAPP_Proc_Ini(void)
{

}
__PRAGMA_USE__CODE__vehmot__LowSpeed__END
/*
 ***************************************************************************************************
 * Description    :
 *
 * Input messages : VMD_trqDes,
 *                  Epm_nEng,
 *                  VehMot_rTrqDfftl,
 *                  PT_rTrq,
 *                  PT_trqLos,
 *                  RngMod_trqClthMin,
 *                  EngDem_trqInrLimLead,
 *
 *
 * Output messages: VMD_rVirtAPP
 *
 *
 *
 * Exceptions  :
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__vehmot__NormalSpeed__START
void VMD_VirtAPP_Proc(void)
{

    /* Local variables     */

    sint32 trqVirtAPPTmp;    /* local variable to hold the virtual pedal value */
    sint16 trqVirtAPP;
    sint16 facVirtAPP;
    sint16 trqInrLimLead;
    sint16 trqclthprt;
    sint16 trqminInrLimLead;
    /* Initialize the local variables */
    trqVirtAPPTmp = 0;
    trqVirtAPP = 0;
    facVirtAPP = 0;

    /*******************************************************/
    /*   Calculation of  virtual accelerator pedal value   */
    /******************************************************/


    /* Divide the Vehicle Demand Torque by Differential ratio VehMot_rTrqDfftl and
    the transmission ratio PT_rTrq, to convert VMD_trqDes from propulsion torque to inner torque*/
    trqVirtAPPTmp = SrvB_MulDiv32(VMD_trqDes, TRANS_R_RES_REV, VehMot_rTrqDfftl);

    trqVirtAPP = SrvB_MulDiv16( trqVirtAPPTmp, NORM_TRQ2TRQPRPHIGH, PT_rTrq);

    /* Also consider the frictional losses in the Gearbox, PT_trqLos and
    the Engine,RngMod_trqClthMin  */
    trqVirtAPP = SrvB_Add16(trqVirtAPP, PT_trqLos);

    /* Consider Gear Box protection torque CoPT_trqPTPrt */

	/*modification of Cal of virtual accpedal exended with imple of C4159*/
	trqclthprt =SrvB_Add16(CoPT_trqPTPrt, PT_trqLos);
	
	trqclthprt = SrvB_Sub16(trqclthprt, RngMod_trqClthMin);
	   
   	trqVirtAPP = SrvB_Sub16(trqVirtAPP, RngMod_trqClthMin);

    #if (CMBTYP_SY == CMBTYP_GS)
    trqInrLimLead = SrvB_Min(EngDem_trqInrLimLead , RngMod_trqInrMax);
    #else
    trqInrLimLead = EngDem_trqInrLimLead;
    #endif

    trqminInrLimLead = SrvB_Min(trqclthprt, trqInrLimLead);

    /* Divide the result by EngDem_trqInrLimLead to represent
    Vehicle Demand Torque as inner torque */

    facVirtAPP = SrvB_MulDiv16(trqVirtAPP,FACT_RES_REV, trqminInrLimLead);

    /* Write the measurement point */
    VMD_facVirtApp = facVirtAPP;

    /* Update the message VMD_rVirtAPP */
    VMD_rVirtAPP = SrvX_IpoMapS16S16(Epm_nEng, facVirtAPP, VMD_rVirtLd_MAP);

    #if defined(VMD_VIRTAPP_END_BYP)
    VMD_VIRTAPP_END_BYP
    #endif
}
__PRAGMA_USE__CODE__vehmot__NormalSpeed__END
