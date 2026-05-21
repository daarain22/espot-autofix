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


#define     SSTDMD_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */


#include   PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
#include    "syc.h"
#include   "misfdet.h"
#include   <services.h>   
#include   <sstdmd.d>
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */


/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/

#ifndef SY_CVT
    #error >>>> 'SY_CVT' not defined!
#endif

#ifndef SY_DMDADAP
    #error >>>> 'SY_DMDADAP' not defined!
#endif

#ifndef SY_FONAZNM
  #error >>>> 'SY_FONAZNM' undefined!
#elif ((SY_FONAZNM > 8) || (SY_FONAZNM < 2))
  #error >>>> 'SY_FONAZNM > 8 or SY_FONAZNM < 2' not supported for DMD
#endif

#ifndef SY_SCH
    #error >>>> 'SY_SCH' not defined!
#endif

#ifndef SY_VS
    #error >>>> 'SY_VS' not defined!
#endif

 #ifndef SY_HMB
    #error >>>> 'SY_HMB' not defined!
#endif

#ifndef CHDT_SY
    #error >>>> 'CHDT_SY' not defined!
#endif

/*{system_constant_check...}*/

 /************************************************************************/
 /*                 Module Internal Definitions                          */
 /************************************************************************/

 /* Define-Constants                                                     */
 /* ================                                                     */

 /*{constant_definition...}*/

 /* Macros Local To This Module                                          */
 /* ===========================                                          */

 /*{macro_definition...}*/

 /* Local Module RAM-Definitions (attribute static)                      */
 /* ===============================================                      */

 /* Definition of variables only local to this module. That is, not to   */
 /* be exported to other modules and not relevant for calibration.       */

 /*{static_ram_section...}*/

 /* Local Prototypes (attribute static)                                  */
 /* ===================================                                  */

 /* Declarations (Prototypes) of functions, only used in this module     */

 /*{static_function_prototype...}*/

void sstdmd_IniEnd(void);
void sstdmd_20ms(void);
void sstdmd_100ms(void);


/****************************************************************
process: sstdmd_ini2(void)
purpose:
****************************************************************/
#define START_SECTION_Task_rini2
#include "pragma.h"
void sstdmd_IniEnd(void)
{
	sint32 temp1_s32;
	sint32 temp2_s32;
    #if(CHDT_SY > 0)
    if (!(TMOTSELDMD == 1))
    {
        temp1_s32 = CHdT_t;
		temp2_s32 = CHdT_tStrt;
    }
    else
    #endif
    {
        temp1_s32 = CEngDsT_t;
		temp2_s32 = CEngDsT_tStrt;
    }
    tengdmd =   SrvB_Div_S32S32_U8( (4*(temp1_s32 + FACT_TEMP + 48*TEMP_RES_REV)), (TEMP_RES_REV*3));
    tengstdmd = SrvB_Div_S32S32_U8( (4*(temp2_s32 + FACT_TEMP + 48*TEMP_RES_REV)), (TEMP_RES_REV*3));
}
#define STOP_SECTION_Task_rini2
#include "pragma.h"

/****************************************************************
process: sstdmd_20ms
purpose:
****************************************************************/

#define START_SECTION_Task_r20ms
#include "pragma.h"

void sstdmd_20ms(void)
{
	if (SyC_stSub == SYC_DRIVE)
	{
	    uint16 temp_u16;

	    if(!GET_B_mdzgstp)
	    {
    	    if(    (KW_CWMIDMD == 1)
        	   || ((KW_CWMIDMD == 2) && GET_B_gsch))
	        {
    	        temp_u16 = miist_w;
        	}
	        else
    	    {
        	    temp_u16 = miautget_w;
	        }

    	    #if(SY_HMB>0)
        	if(GET_CoEng_bHEM)
	        {
    	        temp_u16 =  mul_Rx_U16U16_U16(temp_u16, (uint16)(KW_FMIDMDHMB), 6);
        	}
	        #endif

    	    midmd_w = temp_u16;
        	midmd = (uint8)(temp_u16 >> 8);

	         esst_smi08dmub  = SST_SMI08DMUB;
    	    #if((SY_SCH==1)||(SY_VS==1))
    		esst_smi08dm1ub = SST_SMI08DM1UB;
	        #endif

    	    #if(SY_DMDADAP==0)
        	    #if(SY_CVT!=0)
	        	if (GET_B_cvt)
		        {
    	            esst_smi03dm3ub = SST_SMI03DM3UB;
        	        esst_smi04dm3ub = SST_SMI04DM3UB;
	        	}
		        else
    	        #endif
	    	    {
            	    if(GET_B_autget)
                	{
	                    esst_smi03dm2ub = SST_SMI03DM2UB;
    	                esst_smi04dm2ub = SST_SMI04DM2UB;
        	        }
            	    else
                	{
                    	esst_smi03dm1ub = SST_SMI03DM1UB;
	                    esst_smi04dm1ub = SST_SMI04DM1UB;
    	            }
	    	    }
	        #endif
    	}
	}
}

#define STOP_SECTION_Task_r20ms
#include "pragma.h"

/****************************************************************
process: sstdmd_100ms
purpose:
****************************************************************/

#define START_SECTION_Task_r100ms
#include "pragma.h"

void sstdmd_100ms(void)
{
	if (SyC_stSub == SYC_DRIVE)
	{
		sint32 temp1_s32;
		sint32 temp2_s32;
	    if(!GET_B_mdzgstp)
	    {
    	    esst_snm08dmub = SST_SNM08DMUB;
        	#if((SY_SCH==1)||(SY_VS==1))
	        esst_snm08dm3ub = SST_SNM08DM3UB;
    	    #endif

        	#if(SY_CVT!=0)
	        if(GET_B_cvt)
    	    {
        	    #if(SY_DMDADAP==0)
            	esst_snm08dm4ub = SST_SNM08DM4UB;
	            #endif
    	        esst_snm09dm3ub = SST_SNM09DM3UB;
	    	}
		    else
    	    #endif
        	{
            	if(GET_B_autget)
	            {
    	            #if(SY_DMDADAP==0)
        	        esst_snm08dm2ub = SST_SNM08DM2UB;
            	    #endif
                	esst_snm09dm2ub = SST_SNM09DM2UB;
	            }
    	        else
        	    {
            	    #if(SY_DMDADAP==0)
                	esst_snm08dm1ub = SST_SNM08DM1UB;
	                #endif
    	            esst_snm09dm1ub = SST_SNM09DM1UB;
        	    }
		    }

    	    #if(CHDT_SY > 0)
            if (!(TMOTSELDMD == 1))
            {
                temp1_s32 = CHdT_t;
                temp2_s32 = CHdT_tStrt;
            }
            else
            #endif
            {
                temp1_s32 = CEngDsT_t;
                temp2_s32 = CEngDsT_tStrt;
            }
            tengdmd =   SrvB_Div_S32S32_U8( (4*(temp1_s32 + FACT_TEMP + 48*TEMP_RES_REV)), (TEMP_RES_REV*3));
            tengstdmd = SrvB_Div_S32S32_U8( (4*(temp2_s32 + FACT_TEMP + 48*TEMP_RES_REV)), (TEMP_RES_REV*3));
    	}
	}
}

#define STOP_SECTION_Task_r100ms
#include "pragma.h"
/*{processes...}*/
