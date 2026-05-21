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

 #define     GbxECU2MILLmp_ModId                /* module identifier */


 /* Include Headerfiles                                                  */
 /* ===================                                                  */


 #include   PROJECT_H       /* project specific header file              */
                            /*  (defined in MAK- or PSB-file)            */
 #include   DFPMDEF_H       /* methods of fault path management          */
                            /*  (defined in <project>.h)                 */
                            /*  (if not necessary remove include line)   */

 #include "GbxECU2MILLmp_msg.h"
 #include "GbxECU2MILLmp_dat.h"

 #include "MILLmp_VD.h"
 #include "syc_vld2lcy_pub.h"


 /************************************************************************/
 /*                 Check of system constants used in this module        */
 /************************************************************************/
 /*{system_constant_check...}*/

 /************************************************************************/
 /*                 Module Internal Definitions                          */
 /************************************************************************/

 /* Define-Constants                                                     */
 /* ================                                                     */

 /* Macros Local To This Module                                          */
 /* ===========================                                          */

 /* Local Module RAM-Definitions (attribute static)                      */
 /* ===============================================                      */

/* counter for the number of WUCs to estimate, if the error is still
   visible in mode$03 of the transmission ECU */
MEMLAY_USE_ENVRAM (static uint8, GbxECU2MILLmp_ctWUC);

/* lock for the WUC counter, so it is only decremented once per drive */
static bool GbxECU2MILLmp_stWUCLck;

 /************************************************************************/
 /*                Prototypes                                            */
 /************************************************************************/
 void    GbxECU2MILLmp_Ini(void);
 void    GbxECU2MILLmp_200ms(void);
 void    GbxECU2MILLmp_1000msSwOff(void);
 void    GbxECU2MILLmp_fcmclr(void);

 /************************************************************************/
 /*                Process Definitions                                   */
 /************************************************************************/

 #define START_SECTION_Task_rini
 #include "pragma.h"
 void    GbxECU2MILLmp_Ini(void)
 {
	GbxECU2MILLmp_stWUCLck = FALSE;
 }

 #define STOP_SECTION_Task_rini
 #include "pragma.h"

 #define START_SECTION_Task_r200ms
 #include "pragma.h"
 void    GbxECU2MILLmp_200ms(void)
 {
 	if (DSM_GetDscPermission(FID_GbxMILReqVld))
 	{
		if (Com_stMILReq)
		{
			/* transmission has at least one error, which want's to turn on the MIL
			   this error is also visible in Mode$03 of the transmission ECU */
			MILLmp_VD_SetReq (MILLmp_TRAECU_MSK, MILLmp_MILON_MSK | MILLmp_MODE3VIS_MSK);
			GbxECU2MILLmp_ctWUC = 40;
		}
		else
		{
			if (GbxECU2MILLmp_ctWUC > 0)
			{
				/* Estimation: at least one error is visible in Mode$03 of the
				   transmission ECU */
				MILLmp_VD_SetReq (MILLmp_TRAECU_MSK, MILLmp_MODE3VIS_MSK);
			}
			else
			{
				/* no request from the transmission ECU */
				MILLmp_VD_SetReq (MILLmp_TRAECU_MSK, MILLmp_NOREQ_MSK);
			}
		}
	}
 }
 #define STOP_SECTION_Task_r200ms
 #include "pragma.h"

 #define START_SECTION_Task_r1000msSwOff
 #include "pragma.h"
 void    GbxECU2MILLmp_1000msSwOff(void)
 {
 if(SyC_stSub == SYC_POSTDRIVE)
{
 	if (DSM_GetDscPermission(FID_GbxMILReqVld))
 	{
		if (   (GbxECU2MILLmp_ctWUC > 0)
		    && (GbxECU2MILLmp_stWUCLck == FALSE)
		    && DSM_GetTrigger(DTRG_WarmUpCycle))
		{
			/* this drive was a wurm up cycle => decrement the counter*/
			GbxECU2MILLmp_ctWUC--;
			GbxECU2MILLmp_stWUCLck = TRUE;
		}
	}
 }else return;
 }
 #define STOP_SECTION_Task_r1000msSwOff
 #include "pragma.h"

 #define START_SECTION_Task_rfcmclr
 #include "pragma.h"
 void    GbxECU2MILLmp_fcmclr(void)
 {
 	/* the request should only be reset, if all errors in the transmission
 	   ECU are deleted, but this information is not available. */
	GbxECU2MILLmp_ctWUC = 0;
	MILLmp_VD_SetReq (MILLmp_TRAECU_MSK, MILLmp_NOREQ_MSK);
 }
 #define STOP_SECTION_Task_rfcmclr
 #include "pragma.h"
 /*{processes...}*/
