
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

#define     AMTR_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */


#include   PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
#include   DFPMDEF_H       /* methods of fault path management          */
                           /*  (defined in <project>.h)                 */
                           /*  (if not necessary remove include line)   */
#include   <amtr.d>
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */

#include   <reset.h>       /* driver header: Reset_EcuWasOff            */

#include   <syc.h>

/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/

#ifndef SY_AIRBAG
    #error >>>> 'SY_AIRBAG' not defined!
#endif

#ifndef SY_2HDP2
    #error >>>> 'SY_2HDP2' not defined!
#endif

#ifndef SY_SGANZ
    #error >>>> 'SY_SGANZ' not defined!
#endif

#ifndef SY_SGANZFR
    #error >>>> 'SY_SGANZFR' not defined!
#endif

#ifndef SY_DSM
    #error >>>> 'SY_DSM' not defined!
#endif

#ifndef SY_SGANMTR
    #error >>>> 'SY_SGANMTR' not defined!
#endif


#ifndef SY_MSVKOMP
    #error >>>> 'SY_MSVKOMP' not defined!
#endif

#ifndef SY_MSVHSS
    #error >>>> 'SY_MSVHSS' not defined!
#endif

#ifndef INJGDI_NUMPRESCIR_SY
    #error >>>> 'INJGDI_NUMPRESCIR_SY' not defined!
#endif

/*{system_constant_check...}*/

/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

/* Define-Constants                                                     */
/* ================                                                     */
#define _2SEKUNDEN 20u
#define _5SEKUNDEN 50u
#define _1SEKUNDEN 10u
/*{constant_definition...}*/

/* Macros Local To This Module                                          */
/* ===========================                                          */

#if (SY_AIRBAG > 0)

#define             SET_B_temp      (B_temp = TRUE)
#define             CLR_B_temp      (B_temp = FALSE)
#define             GET_B_temp      (B_temp)
#define             PUT_B_temp(val) (B_temp = (val))

#endif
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


/************************************************************************/
/*                 Global Definitions                                   */
/************************************************************************/
  #include "memlay.h"
        /* definition of non-volatile variables */
		/* MISRA RULE 8.8 VIOLATION :Defined via Header file  */
        MEMLAY_USE_ENVRAM(uint8, B_PwrOffEnad);


void    amtr_Proc_Ini(void);
void    amtr_Proc_10ms(void);
void    amtr_Proc_100ms(void);

/* Exported RAM-Definitions                                             */
/* ========================                                             */

/* Definition of variables to be exported to other modules but not      */
/* relevant for application                                             */

/*{global_ram_definition...}*/

/* Imported RAM-Definitions                                             */
/* ========================                                             */

/* Declaration of variables to be imported from other modules but not   */
/* relevant for application                                             */

/*{extern_ram_definition...}*/

/************************************************************************/
/*                 Definitions for statemachine                         */
/************************************************************************/
/*{statemachine}*/

/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/


/****************************************************************
process: amtr_Proc_Ini
purpose:
****************************************************************/

#define START_SECTION_Task_rini
#include "pragma.h"


void    amtr_Proc_Ini(void)
{
    if (Reset_EcuWasOff())
    {
      SET_B_sgwaraus;
    }
    else
    {
      CLR_B_sgwaraus;
    }

    DSM_RepSignalQuality(DSQ_AMTR,DSM_QUAL_ALL_OK);
    if(B_PwrOffEnad !=FALSE)
    {
        SET_Amtr_PwrOffEnad;
    }
    else
    {
        CLR_Amtr_PwrOffEnad;
    }
}
#define STOP_SECTION_Task_rini
#include "pragma.h"

/****************************************************************
process: amtr_10ms
purpose:
****************************************************************/

#define START_SECTION_Task_r10ms
#include "pragma.h"
#include "dsm.h"
void amtr_Proc_10ms(void)
{
/* MISRA RULE 18.4 VIOLATION : An object of union type has been defined */
    SfpType locSfpMSVE;
    bool _Z_msve;
	
	

	if(SyC_stSub == SYC_DRIVE)
	{
	#if (SY_AIRBAG > 0)
		bit     B_temp;
	#endif

	#if ( (INJGDI_NUMPRESCIR_SY > 1) || ((SY_2HDP2 > 0) && (SY_SGANZ == 1)) || ((SY_SGANZ > 1) && (SY_SGANZFR > 1) && (SY_DSM > 0) && (SY_SGANMTR > 1)) )
		SfpType locSfpMSVE2;
	#endif
		/* MISRA RULE 18.4 VIOLATION : An object of union type has been defined */
		locSfpMSVE = getSfp(DFP_MSVE);
	#if ( (INJGDI_NUMPRESCIR_SY > 1) || ((SY_2HDP2 > 0) && (SY_SGANZ == 1)) || ((SY_SGANZ > 1) && (SY_SGANZFR > 1) && (SY_DSM > 0) && (SY_SGANMTR > 1)) )
		/* MISRA RULE 18.4 VIOLATION : An object of union type has been defined */
	   locSfpMSVE2 = getSfp(DFP_MSVE2);
	#endif
		DSM_RepSignalQuality(DSQ_AMTR,DSM_QUAL_ALL_OK);

		if(B_rqtmtr_msg)
		{
			DSM_RepSignalQuality(DSQ_AMTR,DSM_QUAL_TESTER);
		}

		if ( tdamtron_tonv < KW_TDAMTRON)
		{
			tdamtron_tonv++;
		}
		else
		{
			SET_B_kl15_tonv;
		}

	#if (MOTRLY2_TYPAVL_SY != FALSE)
		if ( tmairly_tonv < Amtr_tiMotRly2OffDly_C)
		{
			tmairly_tonv++;
			MotRly2_r = PRC_ZERO;
		}
		else
		{
			MotRly2_r = PRC_100;
		}
	#endif

		/* determination of B_ezmnmsve */
			/* MISRA RULE 18.4 VIOLATION : An object of union type has been defined */
		if(   (getSfpMin(locSfpMSVE) && getSfpErf(locSfpMSVE) && getSfpZyf(locSfpMSVE))
	#if ( (INJGDI_NUMPRESCIR_SY > 1) || ((SY_2HDP2 > 0) && (SY_SGANZ == 1)) || ((SY_SGANZ > 1) && (SY_SGANZFR > 1) && (SY_DSM > 0) && (SY_SGANMTR > 1)) )
			/* MISRA RULE 18.4 VIOLATION : An object of union type has been defined */
	   || (getSfpMin(locSfpMSVE2) && getSfpErf(locSfpMSVE2) && getSfpZyf(locSfpMSVE2))
	#endif
		  )
		{
			SET_B_ezmnmsve;
		}
		else
		{
			CLR_B_ezmnmsve;
		}

	#if ( (INJGDI_NUMPRESCIR_SY > 1) || ((SY_2HDP2 > 0) && (SY_SGANZ == 1)) || ((SY_SGANZ > 1) && (SY_SGANZFR > 1) && (SY_DSM > 0) && (SY_SGANMTR > 1)) )
		_Z_msve = getSfpZyf(locSfpMSVE) && getSfpZyf(locSfpMSVE2);
	#else
		_Z_msve = getSfpZyf(locSfpMSVE);
	#endif


		if( (_Z_msve) && (tdamtron_tonv >= KW_TDAMTRON) && !(GET_B_ezmnmsve) )
		{
			B_PwrOffEnad = FALSE;
		}

		/* Additional switch-off enable conditions */
		if (VehV_v > 0)
		{
			SET_B_vgtzero;
		}
		if (GETBIT_B(KW_CWAMTR,1))
		{
			if (!GET_B_vgtzero && !getErf(DFP_VFZ) && GET_B_sgwaraus)
			{
				SET_B_swenable;
			}
			else
			{
				CLR_B_swenable;
			}
		}


		if(GET_B_swenable)
		{
			B_PwrOffEnad = TRUE;
		}


		/* determination of B_amtr */

		#if (SY_AIRBAG > 0)

			#if (SY_MSVKOMP == 4)
				PUT_B_temp( GET_B_nmin_msg && GET_B_airbag_msg );
			#elif (SY_MSVKOMP == 6)
				if (MfVlv_swtHDPTyp_C != 0)
				{
					PUT_B_temp( GET_B_nmin_msg && GET_B_airbag_msg );
				}
				else
				{
					PUT_B_temp( GET_B_airbag_msg );
				}
			#else
				PUT_B_temp( GET_B_airbag_msg );
			#endif

		#endif


		if( (GET_B_kl15_tonv)

				&& !(
						 ( GET_B_ezmnmsve && !GETBIT_B(KW_CWAMTR, 0) && ( B_PwrOffEnad || !GETBIT_B(KW_CWAMTR,1)) )
					  || ( GET_B_rqtmtr_msg && (arqtmtr_w_msg == (uint16)MINWORD) )
					  #if ( (SY_MSVHSS == 2) && (SY_MSVKOMP == 2) )
						  || (MfVlv_bReqSwtOffHSS_msg)
					  #endif
					  #if ( (SY_MSVHSS == 2) && (SY_MSVKOMP == 6) )
						  || ((MfVlv_swtHDPTyp_C == 0) && MfVlv_bReqSwtOffHSS_msg)
					  #endif
					  #if (SY_AIRBAG > 0)
						   || ( GET_B_temp )
					  #endif
					)
		  )
		{
			SET_B_mtr_msg;
		}
		else
		{
			CLR_B_mtr_msg;
		}

		/* determination of B_nosttmtr_msg */
		if ( (GET_B_ezmnmsve && !GETBIT_B(KW_CWAMTR, 0) &&
			 (B_PwrOffEnad || !GETBIT_B(KW_CWAMTR,1)) ) && GET_B_rqtmtr_msg)
		{
			SET_B_nosttmtr_msg;
		}
		else
		{
			CLR_B_nosttmtr_msg;
		}

		if(B_PwrOffEnad !=FALSE)
		{
			SET_Amtr_PwrOffEnad;
		}
		else
		{
			CLR_Amtr_PwrOffEnad;
		}
	}
	
	else
	{
		/* Do Nothing*/
	}
}

#define STOP_SECTION_Task_r10ms
#include "pragma.h"

/****************************************************************
process: \*{text}*\
purpose:
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"
void    amtr_Proc_100ms(void)
{
	
	
	if(SyC_stSub == SYC_POSTDRIVE) 
	{ 
	    mtr_tonv++;
		
		#if (SY_MSVKOMP == 4)
			if(Epm_nEng < Amtr_nEngOffLim_C)
			{
				mtr_tofv++;
			}
			else
			{
				mtr_tofv=0;
			}

			if((mtr_tofv <= _1SEKUNDEN) && (mtr_tonv <= _5SEKUNDEN))
		#else	
			if(mtr_tonv < _2SEKUNDEN)
				
		#endif
			 {
				

		#if (MOTRLY2_TYPAVL_SY != FALSE)
				if(MotRly2_r != PRC_ZERO)
				{
					MotRly2_r = PRC_100;
				}
		#endif
			}
			else
			{
				CLR_B_mtr_msg;
		#if (MOTRLY2_TYPAVL_SY != FALSE)
				MotRly2_r = PRC_ZERO;
		#endif
			}
		} 
		
	else 
	     { 
	      /* Do nothing */
	     }

}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"
