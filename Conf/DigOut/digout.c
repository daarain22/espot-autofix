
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
 **************************************************************************
 </RBHead>*/

#define     DigOut_ModId        /* Module Identifier */

/* Include Headerfiles */
/* =================== */


#include PROJECT_H

#include <common.h>
#include <dio.h>

/* generated Include-File */
/* ====================== */

#include <digout.d>         /* DAMOS definitions and declarations: */
                            /* - definitions of local RAMs, exported */
                            /*   RAMs and Application Parameters */
                            /* - declarations of imported RAMs and */
                            /*   Application Parameters */
#include "syc_vld2lcy_pub.h"

/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/

/*{system_constant_check...}*/

#ifndef SY_DLDP
    #error '>>>> SY_DLDP not defined!'
#endif

/************************************************************************/
/*                     Module Internal Definitions                      */
/************************************************************************/

/* define-Constants */
/* ================ */


/* externals */
/* ========= */

/* Macros local to this module */
/* =========================== */


/* Local Module RAM-Definitions (Attribute static) */
/* =============================================== */

/* Definition of variables only local to this module */
/* that is, not to be exported to other modules. */


/********************************************************************/

/* Local Prototypes (Attribute static) */
/* =================================== */
/* Declaration (Prototypes) of Functions, that are only used in this module */

void DigOut_10msPreDrive (void);
void DigOut_10ms (void);
void DigOut_10msSwOff (void);

static inline void DigOut_WritetoHWS (void)  __attribute__ ((always_inline));

#define START_SECTION_Task_r10msPreDrive
#include "pragma.h"
void DigOut_10msPreDrive (void)
{
    if (SyC_stSub  == SYC_PREDRIVE)
    {
    DigOut_WritetoHWS();
    }
    else return;
}
#define STOP_SECTION_Task_r10msPreDrive
#include "pragma.h"

#define START_SECTION_Task_r10ms
#include "pragma.h"
void DigOut_10ms (void)
{
    DigOut_WritetoHWS();
}
#define STOP_SECTION_Task_r10ms
#include "pragma.h"

#define START_SECTION_Task_r10msSwOff
#include "pragma.h"
void DigOut_10msSwOff (void)
{
    if(SyC_stSub == SYC_POSTDRIVE)
    DigOut_WritetoHWS();
else return;
}
#define STOP_SECTION_Task_r10msSwOff
#include "pragma.h"

#define START_SECTION_Fast_Codemem
#include "pragma.h"
#include "Std_Types.h"

//#include "rba_SyC_Cfg_SchM.h"

//#include "rba_SyC_PowerOn.h"
//#include "rba_SyC_States.h"

//#include "rba_IoSigPwr.h"
//#include "rba_Reset.h"
//#include "rba_T15.h"

//#include "Bfx.h"

void DigOut_WritetoHWS (void)
{
	//Std_ReturnType                      PwrWak_StdRet;
    //uint8                               PwrWakSrc_u8;
		
     /* Activation leak detection pump */
#if (SY_DLDP == 1)
     Dio_Set(A_S_LDP,   GET_B_ldp);
#endif
     /* Activation Electric gasoline Pump */
     Dio_Set(A_S_EKPR, GET_B_mtr);

     /*Activation Heater LSF 1 */
     Dio_Set(HEGO_adS2B1HtrPs, GET_B_hshe);
	 
	/*CY327 SPI Status der WAK Pins*/
//	PwrWak_StdRet       = rba_IoSigPwr_GetWakeUpSource(   &PwrWakSrc_u8);	 
	/*Klemme 50 ein */
//	if( Bfx_TstBitMask_u8u8_u8(PwrWakSrc_u8, RBA_IOEXTCY327_WAK_RWAKPIN1_MSK) == TRUE )
//	{
		/* Set T50 Status */
//     Dio_Set(A_S_STR1, TRUE);
//     Dio_Set(A_S_STR2, TRUE);
//	}
//	else
//	{
		/* Set T50 Status */
//     Dio_Set(A_S_STR1, FALSE);
//     Dio_Set(A_S_STR2, FALSE);
	
//	}


}
#define STOP_SECTION_Fast_Codemem
#include "pragma.h"

    /** end of file *****************************************************/
