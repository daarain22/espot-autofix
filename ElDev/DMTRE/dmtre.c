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

#define     DMTRE_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */


#include   PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
#include   DFPMDEF_H       /* methods of fault path management          */
                           /*  (defined in <project>.h)                 */
                           /*  (if not necessary remove include line)   */
#include   <dmtre.d>
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */
#include   "dps_tmp.h"

#include 	"syc.h"

void    dmtre_Proc_10ms(void);
void    dmtre_Proc_100ms(void);
void    DMTRE_Proc_DSM_Clear(void);
/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/
/*{system_constant_check...}*/

/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

/* Define-Constants                                                     */
/* ================                                                     */
#define BIT_MAXERR		1u
#define BIT_SIGERR		3u
#define	BIT_MINERR	    5u
#define BIT_DPSUPDATED 15u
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


/************************************************************************/
/*                 Global Definitions                                   */
/************************************************************************/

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
process: \*{text}*\
purpose:
****************************************************************/

#define START_SECTION_Task_r10ms
#include "pragma.h"
void    dmtre_Proc_10ms(void)
{
	if(SyC_stSub == SYC_DRIVE)
	{
		if (GET_DMTRE_flgClr10ms)
		{
			mtrfzmn = MINBYTE;
			mtrfzsi = MINBYTE;			
			B_minmtre_msg = FALSE;
			B_sigmtre_msg = FALSE;
			Dps_ClrErr(DPS_MTRE, KW_CWPSMTRE);
			CLR_DMTRE_flgClr10ms;
		}
		if(KW_CWPSMTRE != MINBYTE)
		{
			/* test while MTR is off */
			TURN_ON_DEL_VAR(!B_mtr_msg, tdmtron_TONV, KW_TDMTRON, B_nmtr_TONV)
			if(GET_B_nmtr_TONV)
			{
				mtre_errormin = Dps_Error(DPS_MTRE);
				if(GETBIT_W(mtre_errormin, BIT_DPSUPDATED))
				{
					/* check if low time was long enough */
					if(mtrzlo < KW_MTRAPLO)
					{
						mtrzlo++;
					}
					if(mtrzlo >= KW_MTRAPLO)
					{
						B_mtrlofin_msg = TRUE; /* low time was long enough for test */
					}
					
					/* detect SIG-Error */
					if(GETBIT_W(mtre_errormin, BIT_SIGERR))
					{
						SET_B_mtresi;
						if(mtrfzsi < KW_MTRPLO)
						{
							mtrfzsi++;
						}
					}
					else
					{
						CLR_B_mtresi;
						mtrfzsi = MINBYTE;
					}
					if (mtrfzsi >= KW_MTRPLO)
					{
						B_sigmtre_msg = TRUE;
					}
					else 
					{
						B_sigmtre_msg = FALSE;
					}

					/* detect MIN-Error */
					if(GETBIT_W(mtre_errormin, BIT_MINERR))
					{
						SET_B_mtremn;
						if(mtrfzmn < KW_MTRPLO)
						{
							mtrfzmn++;
						}
					}
					else
					{
						CLR_B_mtremn;
						mtrfzmn = MINBYTE;
					}
					if(mtrfzmn >= KW_MTRPLO)
					{
						B_minmtre_msg = TRUE;
					}
					else
					{
						B_minmtre_msg = FALSE;
					}
				}
			}
		}
	}
}
#define STOP_SECTION_Task_r10ms
#include "pragma.h"
		
#define START_SECTION_Task_r100ms
#include "pragma.h"
void    dmtre_Proc_100ms(void)
{
	if(SyC_stSub == SYC_DRIVE)
	{
		if ((GET_DMTRE_flgClr10ms) == FALSE)
		{
			if (GET_DMTRE_flgClr100ms)
			{
				mtrfzmx = MINBYTE;
				mtrzhi  = MINBYTE;
				CLR_B_maxmtre;
				CLR_B_mtrhifin;
				CLR_DMTRE_flgClr100ms;
			}
			SfpType locsfp_mtre = getSfp(DFP_MTRE);

			if(KW_CWPSMTRE == MINBYTE)
			{
				clrErfTyp(locsfp_mtre);
				setSfpZyf(locsfp_mtre);
			}
			else
			{
				/* test while MTR is on */
				if(B_mtr_msg)
				{
					/* check if high-time is long enough */
					if(mtrzhi < KW_MTRAPHI)
					{
						mtrzhi++;
					}
					else
					{
						SET_B_mtrhifin; /* high time was long enough for test */
					}

					mtre_errormax = Dps_Error(DPS_MTRE);

					/* detect MAX-Error */
					if(GETBIT_W(mtre_errormax, BIT_MAXERR))
					{
						SET_B_mtremx;
						if(mtrfzmx < KW_MTRPHI)
						{
							mtrfzmx++;
						}
					}
					else
					{
						CLR_B_mtremx;
						mtrfzmx = MINBYTE;
					}
					PUT_B_maxmtre(mtrfzmx >= KW_MTRPHI);
				}

				/* dfpm action */
				if(B_mtrlofin_msg && GET_B_mtrhifin)
				{
					/* low- and high-test completed */
					if(GET_B_maxmtre)
					{
						setErfMax(locsfp_mtre);
					}
					else
					{
						if(B_minmtre_msg)
						{
							setErfMin(locsfp_mtre);
						}
						else
						{
							if(B_sigmtre_msg)
							{
								setErfSig(locsfp_mtre);
							}
							else
							{
								/* no error -> healing */
								clrErfTyp(locsfp_mtre);
							}
						}
					}
					setSfpZyf(locsfp_mtre);
				}
			}			
			repSfp(DFP_MTRE, locsfp_mtre);
		}
	}
	
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"


#define START_SECTION_Task_rfcmclr
#include "pragma.h"
void    DMTRE_Proc_DSM_Clear(void)
{
	if(getClf(DFP_MTRE))
	{
		SET_DMTRE_flgClr10ms;
		SET_DMTRE_flgClr100ms;
	}	
}
#define STOP_SECTION_Task_rfcmclr
#include "pragma.h"
