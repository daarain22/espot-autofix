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
 * Description :
 *
 **************************************************************************************************/


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "srvx.h"
#include "dsm.h"
#include "srvb.h"

#include "tra_rtnintfc_dat.h"

#include "tra_msg.h"

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
 void Tra_RtnIntfc_Proc_Ini(void);
 void Tra_RtnIntfc_Proc(void);
 
 
/*
 ***************************************************************************************************
 * private Defines
 ***************************************************************************************************
 */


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


 /*
 ***************************************************************************************************
 * Description :
 * Input messages:
 * Output messages:
 ***************************************************************************************************
 */
void Tra_RtnIntfc_Proc_Ini(void)
{
}

 /*
 ***************************************************************************************************
 * Description   :
 * Input messages:
 * Output messages:
 * Remarks     :
 * Exceptions  :
 ***************************************************************************************************
 */
void Tra_RtnIntfc_Proc(void)
{
	/* locals*/
	uint8 stNSetP;
	uint8 ASTIntvActv;
	uint16 stAST;
	
	stAST = 0;


	if (Tra_bFltIdlSpdDes_C)
	{
	stNSetP = TRA_STNSETP_FLT;
	}
	else
	{
	stNSetP = TRA_STNSETP_UNFLT;
	}

	if((Tra_bCANIdlSetP_C && DSM_GetDscPermission(FId_TraRtnIntfcIdlSetP)) != FALSE)
	{
		Tra_nMin = Gbx_nIdlDes;
	}
	else
	{
		Tra_nMin = Tra_nMin_C;
	}

	Tra_stNSetP = stNSetP;

     if( DSM_GetDscPermission(FId_TraRtnIntfcNMaxCan))
      {
          Tra_nMax = Tra_nMax_C;
      }
      else 
      
      {        
          if(DSM_GetDscPermission(FId_TraRtnIntfcNMaxVel))
                {
                    Veh_Vel = VehV_v;
                }
           else
                {
                   Veh_Vel = VEL_ZERO;                   
                }

        Tra_nMax = SrvX_IpoCurveS16(Veh_Vel , Tra_nMaxCanErr_CUR);
       }

	ASTIntvActv = Tra_bCANASTIntv_C && DSM_GetDscPermission(FId_TraRtnIntfcASTIntv) && Gbx_bASTIntv;
	
	if ((Tra_bAST_C)&&(ASTIntvActv))
	{
	SrvB_SetBit(stAST, TRA_ASTINTVACTV_BP);
	}
	else
	{
	/*nothing to do*/
	}
	
	if(Gbx_bASTNeutr)
	{
	SrvB_SetBit(stAST, TRA_ASTNEUTR_BP);
	}
	else
	{
	/*nothing to do*/
	}

	Tra_stAST = stAST;

	if((SrvB_GetBit(Tra_stAST, TRA_ASTINTVACTV_BP)) != FALSE)
	{
		Tra_nASTDes	 = Gbx_nASTDes;
		Tra_tiASTDes = Gbx_tiASTDes;
	}
	else
	{
		Tra_nASTDes	 = Tra_nASTDes_C;
		Tra_tiASTDes = Tra_tiASTDes_C;
	}
}

