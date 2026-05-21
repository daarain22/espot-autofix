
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


#define     SSTBER_ModId                   /* Module Identifier        */


/*************************************************************************

 Define Set Point Distribution
 *****************************

   SAABBCCDD
   |||||||||
   |||||||++------ DD = datatype:
   |||||||                                  UB = unsigned Byte
   |||||||                                  UW = unsigned Word
   |||||||                                  SB = signed Byte
   |||||||                                  SW = signed Word
   |||||||
   |||||++-------- CC = function groups:
   |||||                                    __ = allgemein verwendbar
   |||||                                    FE = Füllung
   |||||                                    LR = Lambdaregelung
   |||||                                    MF = Moment Fahrerwunsch
   |||||                                    OP = optimized data
   |||||                                    WL = Warmlauf
   |||||                                    ZU = Zündung
   |||||
   |||++---------- BB = number of set points:
   |||                                      08 =  8 Stützstellen
   |||                                      10 = 10 Stützstellen
   |||                                      ...
   |||
   |++------------ AA = physikal. quantities:
   |                                        MO = mabfa_w =
   |                                        NG = ngfil   =
   |                                        NM = nmot    = Motordrehzahl
   |                                        RL = rl      = relative Last
   |                                        TA = tans    = Ansauglufttemp.
   |                                        TM = tmot    = Motortemp.
   |
   +--------------  S = general mark for set point distribution

************************************************************************/


/* Include Headerfiles                                                 */
/* ===================                                                 */
#include    PROJECT_H
#include    <sstber.d>


/***********************************************************************/
/*                      Module Internal Definitions                    */
/***********************************************************************/

/* define-Constants                                                    */
/* ================                                                    */

/* Macros local to this module                                         */
/* ===========================                                         */

/* Local Module RAM-Definitions (Attribute static)                     */
/* ===============================================                     */

/* Definition of variables only local to this module                   */
/* that is, not to be exported to other modules.                       */

/*static    <Data Type>     <Name>;  */

/* Definition of local and exported RAM-Variables
   Declaration of imported RAM-Variables
   Definition of Applications Parameters
   Declaration of imported Application Parameters
   in generated Include-File                                           */

/***********************************************************************/


/* Local Prototypes (Attribute static)                                 */
/* ==================================                                  */
/* Declaration (Prototypes) of Functions, that are only used in this   */
/* module                                                              */
void sstber_10ms(void);
void sstber_20ms(void);
void sstber_50ms(void);
void sstber_100ms(void);
void sstber_200ms(void);

/* static   <Data Type>     <Name>  (<Data Type> <Parameter>,...);     */

/************************************************************************/
/*          check of the system constants used in this module           */
/************************************************************************/

#ifndef SY_TURBO
    #error '>>>> SY_TURBO undefined'
#endif
#ifndef SY_STADAP
    #error '>>>> SY_STADAP not defined!'
#endif
#ifndef SY_MDSRL
    #error '>>>> SY_MDSRL not defined!'
#endif
#ifndef SY_FFV
    #error '>>>> SY_FFV not defined!'
#endif
#ifndef SY_MDI
    #error '>>>> SY_MDI not defined!'
#endif
#ifndef SY_VS
    #error >>>> 'SY_VS' not defined!
#endif

/*{system_constant_check...}*/

/***********************************************************************/
/*                  Calculate And Store Set Points                     */
/*                  ==============================                     */
/*                  10ms grid                                          */
/*                  ---------                                          */
#define START_SECTION_Task_r10ms_a
#include "pragma.h"

void    sstber_10ms(void)
{
/***********************************************************************/
/*      set points for all, 10ms                                       */
/***********************************************************************/

/***********************************************************************/
/*      set points only for ignition, 10ms                             */
/***********************************************************************/
        esst_snm08ps3uw =   SST_SNM08PS3UW;
        esst_snm16zuuw  =   SST_SNM16ZUUW;
        esst_srl12zuuw  =   SST_SRL12ZUUW;
               
#if (SY_HSP > 0)
        esst_srl08zhpuw = SRL08ZHPUW(rl_w);
#endif

/***********************************************************************/
/*      set points only for mixture control, 10ms                      */
/***********************************************************************/
#if (SY_STADAP > 0)
        esst_sks06esub  =   SST_SKS06ESUB;
#endif
        esst_snm12esub  =   SST_SNM12ESUB;
        esst_sts08esub  =   SST_STS08ESUB;
        esst_snm06esub  =   SST_SNM06ESUB;
        esst_srp06esub  =   SST_SRP06ESUB;
        esst_sim08esuw  =   SST_SIM08ESUW;

/***********************************************************************/
/*      set points only for torque control, 10ms                       */
/***********************************************************************/
        esst_sga08mdub  =   SST_SGA08MDUB;


/***********************************************************************/
/*      set points only for xxx, 10ms                       */
/***********************************************************************/
#if (SY_MDSRL > 0)
        esst_srl11opuw  =   SST_SRL11OPUW(rl_w);
#endif

/***********************************************************************/
/* NWSOLLE 39.10 not matching STNW 8.x - takeover code from SSTNW 1.80  */
/* only for SY_AVS==1, until NWSOLLE changed                            */
/*   as rlnw_w is not available - used rlsol_w instead                  */
/***********************************************************************/
#if 	(SY_VS > 0)
    	esst_snm16neuw = SNM16NEUW((uint16)nmot_w);
    	esst_snm05neuw = SNM05NEUW((uint16)nmot_w);
    	esst_srl12neuw = SRL12NEUW((uint16)rlsol_w);
    	esst_srl05neuw = SRL05NEUW((uint16)rlsol_w);
    	esst_snm05nwuw = SNM05NWUW((uint16)nmot_w);
#endif

}
#define STOP_SECTION_Task_r10ms_a
#include "pragma.h"

/***********************************************************************/
/*                  Calculate And Store Set Points                     */
/*                  ==============================                     */
/*                  20ms grid                                          */
/*                  ---------                                          */
#define START_SECTION_Task_r20ms
#include "pragma.h"

void    sstber_20ms(void)
{
/***********************************************************************/
/*      set points for all, 20ms                                       */
/***********************************************************************/
        esst_snm16__uw  =   SST_SNM16__UW(nmot_w);

/***********************************************************************/
/*      set points only for idle mode, 20ms                            */
/***********************************************************************/
        esst_sng06llsb  =   SST_SNG06LLSB;
        esst_stn06llub  =   SST_STN06LLUB;
        esst_sta04llub  =   SST_STA04LLUB;
        esst_smi04llub  =   SST_SMI04LLUB;
        esst_snm06llub  =   SST_SNM06LLUB;

/***********************************************************************/
/*      set points only for OP, 20ms                                   */
/***********************************************************************/
#if (SY_FFV == 0)
        esst_snm16opuw  =   SST_SNM16OPUW;
#endif
/***********************************************************************/
/*      set points for tank ventilation, 20ms                          */
/***********************************************************************/
        //esst_snm04teub  =   SST_SNM04TEUB;

 //       esst_sts08fsub  =   SST_STS08FSUB;

/***********************************************************************/
/*	   	set points for LLRMR, 20ms  		  		                   */
/***********************************************************************/
        esst_snm06lluw = SST_SNM06LLUW;


}
#define STOP_SECTION_Task_r20ms
#include "pragma.h"

/***********************************************************************/
/*                  Calculate And Store Set Points                     */
/*                  ==============================                     */
/*                  50ms grid                                          */
/*                  ---------                                          */
#define START_SECTION_Task_r50ms
#include "pragma.h"

void    sstber_50ms(void)
{
/***********************************************************************/
/*      set points for LDRLMX, LDRTVMA, LDRPLS, ...                    */
/***********************************************************************/
#if (SY_TURBO > 0)
        esst_snm08ldub  =   SST_SNM08LDUB;
        esst_snm08lduw  =   SST_SNM08LDUW;
        esst_sta08ldub  =   SST_STA08LDUB;
        esst_snm12lduw  =   SST_SNM12LDUW;
#endif
}
#define STOP_SECTION_Task_r50ms
#include "pragma.h"


/***********************************************************************/
/*                  Calculate And Store Set Points                     */
/*                  ==============================                     */
/*                  100ms grid                                         */
/*                  ----------                                         */
#define START_SECTION_Task_r100ms
#include "pragma.h"

void    sstber_100ms(void)
{
/***********************************************************************/
/*      set points only for tank ventilation, 100ms                    */
/***********************************************************************/
        //esst_smi04teuw  =   SST_SMI04TEUW;
        //esst_sta04teub  =   SST_STA04TEUB;

/***********************************************************************/
/*      set points only for continuos lambda control, 100ms            */
/***********************************************************************/
        esst_snm08lhub  =   SST_SNM08LHUB;

}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"

/***********************************************************************/
/*                  Calculate And Store Set Points                     */
/*                  ==============================                     */
/*                  200ms grid                                         */
/*                  ----------                                         */
#define START_SECTION_Task_r200ms
#include "pragma.h"

void    sstber_200ms(void)
{
/***********************************************************************/
/*      set points for all, 200ms                                      */
/***********************************************************************/
        esst_stm08__ub  =   SST_STM08__UB;

/***********************************************************************/
/*      set points only for idle mode, 200ms                           */
/***********************************************************************/
        esst_stm06llub  =   SST_STM06LLUB;

/***********************************************************************/
/*      set points only for fuel cut off, 200ms                        */
/***********************************************************************/
        esst_stm04saub  =   SST_STM04SAUB;

/***********************************************************************/
/*      set points only for mixture control, 200ms                     */
/***********************************************************************/
        esst_sts12esub  =   SST_STS12ESUB;
        esst_sta06esub  =   SST_STA06ESUB;
        esst_stm12esub  =   SST_STM12ESUB;
        esst_snm08lauw  =   SST_SNM08LAUW;

/***********************************************************************/
/*      set points only for BBKH (200ms)                               */
/***********************************************************************/

/***********************************************************************/
/*      set points only for exhaust temperature modell, 200ms          */
/***********************************************************************/
        esst_stm10tmub  =   SST_STM10TMUB;

/***********************************************************************/
/*      set points only for AWEA                                       */
/***********************************************************************/
        esst_snm10fsub  =   SST_SNM10FSUB;
        esst_srl08fsub  =   SST_SRL08FSUB;

#if (SY_TURBO > 0)
        esst_srl12fsub  =   SST_SRL12FSUB;
        esst_snm12fsub  =   SST_SNM12FSUB;
#endif



/***********************************************************************/
/*      set points only for ESNSWL                                     */
/***********************************************************************/
        esst_sim06esuw = SST_SIM06ESUW;
        esst_fho04esub = SST_FHO04ESUB;


/***********************************************************************/
/*      set points only for BGFAWU                                     */
/***********************************************************************/

        esst_stm08gkub  =   SST_STM08GKUB;
        esst_snm06gkub  =   SST_SNM06GKUB;
        esst_srl06gkub  =   SST_SRL06GKUB;
        esst_sga08gkub  =   SST_SGA08GKUB;

}
#define STOP_SECTION_Task_r200ms
#include "pragma.h"
