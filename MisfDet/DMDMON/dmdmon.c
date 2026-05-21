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



#define     DMDMON_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */


#include   PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
#include   "dsm.h"
#if (SYSDIAG_NROBDOBSVRCFG_SC > 0)
    #include   "sysdiag.h"
#endif    
#include   <dmdmon.d>
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */
/************************************************************************/
/*          check of the system constants used in this module           */
/************************************************************************/
#ifndef TOTALNUMEXHBNK_SY
    #error '>>>> System constant TOTALNUMEXHBNK_SY not defined!'
#endif

#ifndef SYSDIAG_NROBDOBSVRCFG_SC
    #error '>>>> System constant SYSDIAG_NROBDOBSVRCFG_SC not defined!'
#endif

#if (SYSDIAG_NROBDOBSVRCFG_SC > 0)
#ifndef SYSDIAG_STNRMTYPUP_SC
    #error '>>>> System constant SYSDIAG_STNRMTYPUP_SC not defined!'
#endif
#endif

/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

/* Define-Constants                                                     */
/* ================                                                     */

#define    MAXBYTEU     255     /* maximum value of an unsigned byte */
#define    MAXWORDU     65535   /* maximum value of an unsigned word */
/*{constant_definition...}*/

/* Macros Local To This Module                                          */
/* ===========================                                          */

/*{macro_definition...}*/


/* Local Module RAM-Definitions (attribute static)                      */
/* ===============================================                      */

/* Definition of variables only local to this module. That is, not to   */
/* be exported to other modules and not relevant for calibration.       */

/*{static_bitstruktur_definition...}*/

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

/*{data_definition...}*/

/* Imported RAM-Definitions                                             */
/* ========================                                             */

/* Declaration of variables to be imported from other modules but not   */
/* relevant for application                                             */

/*{extern_data_definition...}*/

/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/
/* Processes prototypes definition */
void    dmdmon_Proc_DSM_Clear(void);
void    dmdmon_1000ms(void);
void    dmdmon_syn(void);

/****************************************************************
process: dmdmon_Proc_DSM_Clear
purpose:
****************************************************************/

#define START_SECTION_Task_rfcmclr
#include "pragma.h"
void    dmdmon_Proc_DSM_Clear(void)
{
	SET_B_ClrReq_dmdmon_1000ms;
}
#define STOP_SECTION_Task_rfcmclr
#include "pragma.h"

/****************************************************************
process: 1000ms
purpose:
****************************************************************/

#define START_SECTION_Task_r1000ms
#include "pragma.h"
void    dmdmon_1000ms(void)
{
	if(GET_B_ClrReq_dmdmon_1000ms)
	{
		dmdlfmb = 0;
		dmdsfmb_w = 0;
		dmdafmb = 0;
		dmdmilst = 0;
		CLR_B_ClrReq_dmdmon_1000ms;
	}
    if (GET_B_mdkat)
    {
        /* MIL is blinking */

        if (!GET_B_MDKAT_OLD)
        {
            /* recognition of a blinking MIL for the first time
               in this driving cycle */
            SET_B_MDKAT_OLD;

            /* start counter for current time in this driving cycle with blinking MIL */
            dcmilbl = 0;

            /* increment counter for number of phases with blinking MIL */
            if (dmdafmb != (Byte)MAXBYTEU)
            {
                dmdafmb++;
            }

            /* indicate that MIL is blinking because of cat damaging misfire */
            SET_B_milkat;
        }

        /* increment counter for current time in this driving cycle with blinking MIL */
        if (dcmilbl != (Byte)MAXBYTEU)
        {
            dcmilbl++;
        }

        /* if this is the maximum time ever seen store it in the nonvolatile RAM */
        if (dcmilbl > dmdlfmb)
        {
            dmdlfmb = dcmilbl;
        }

        /* increment counter for total driving time with blinking MIL */
        if (dmdsfmb_w != (Word)MAXWORDU)
        {
            dmdsfmb_w++;
        }
    }
    else
    {
        /* If there's an MD error and MIL is on, then set B_milabg */
        if ((DSM_GetSFCErr(DSM_GetCheckStatus(DFC_MD)) == DSM_FAULT_PERCENT_100))
        {
            SET_B_milabg;
        }
    }

}
#define STOP_SECTION_Task_r1000ms
#include "pragma.h"

/****************************************************************
process: syn
purpose:
****************************************************************/
#define START_SECTION_Task_rsyn
#include "pragma.h"
void dmdmon_syn(void)
{

    uint16 t1uint16;
    uint16 t2uint16;
#if (SY_NG > 0)
	uint16 t3uint16;
#endif
	uint8  idx;

     /* standard value calculation for abg */
    if ((ivzabgOld_w != ivzabg_w) && (ivzabg_w == 0))
    {
		uint32 t1uint32;
		t1uint32 = 0;

		if ((B_ivzabg1Old) && !(GETBIT_B(CWDMDE,1)))
		{
			t1uint16 = ((GET_B_kh1iold) ? AHEAGWSK : AHEAGWS);
		}
		else
		{
                    #if (SY_FFV > 0)
                       t1uint16 =  KL_KLAHEAGWETH;
                    #else
                       t1uint16 =  AHEAGW;
                    #endif
		}

		t1uint32 = (uint32)DivU32((uint32)DivU32(((uint32)fzabgsold_w << 15),(t1uint16)),5);
		MisfDet_StdDiagValEmi = (t1uint32 > (32767)?(sint16)32767:(sint16)t1uint32);
		MisfDet_stStdDiagValEmi = 1;
#if (SYSDIAG_NROBDOBSVRCFG_SC > 0)
        MisfDet_flgNrmFltEmiWrOk = SysDiag_RprtNrmFltVal((uint16) MisfDet_nrFltIdEmi_C, (sint16)MisfDet_StdDiagValEmi, (uint8)SYSDIAG_STNRMTYPUP_SC);
#endif
    }
    else
    {
		MisfDet_stStdDiagValEmi = 0;
    }

#if (SY_NG > 0)
     /* standard value calculation for abgCng */
    if ((ivzabgCngOld_w != ivzabgCng_w) && (ivzabgCng_w == 0))
    {
		uint32 t3uint32;
		t3uint32 = 0;

		if ((B_ivzabg1Old) && !(GETBIT_B(CWDMDE,1)))
		{
			t3uint16 = ((GET_B_kh1iold) ? AHEAGWSK : AHEAGWS);
		}
		else
		{
                    #if (SY_FFV > 0)
                       t3uint16 =  KL_KLAHEAGWETH;
                    #else
                       t3uint16 =  AHEAGW;
                    #endif
		}

		t3uint32 = (uint32)DivU32((uint32)DivU32(((uint32)fzabgsCngold_w << 15),(t3uint16)),5);
		MisfDet_StdDiagValEmiCng = (t3uint32 > (32767)?(sint16)32767:(sint16)t3uint32);
		MisfDet_stStdDiagValEmiCng = 1;
#if (SYSDIAG_NROBDOBSVRCFG_SC > 0)
        MisfDet_flgNrmFltEmiCngWrOk = SysDiag_RprtNrmFltVal((uint16) MisfDet_nrFltIdEmiCng_C, (sint16)MisfDet_StdDiagValEmiCng, (uint8)SYSDIAG_STNRMTYPUP_SC);
#endif
    }
    else
    {
		MisfDet_stStdDiagValEmiCng = 0;
    }
#endif

#if (SY_NG > 0)
    fzabgsCngold_w = fzabgsCng_w;
    ivzabgCngOld_w = ivzabgCng_w;
#endif
    fzabgsold_w = fzabgs_w;
    ivzabgOld_w = ivzabg_w;
    PUT_B_kh1iold (GET_B_kh1i);
    PUT_B_ivzabg1Old (GET_B_ivzabg1);


    /* standard value calculation for kat */
    if (((ivzkatold_w != ivzkat_w) && (ivzkat_w == 0)))
    {
		sint16 t1sint16;
		uint32 t2uint32;

		idx = 0;
		t1sint16 = 0;
		t2uint32 = 0;
		stStdDiagValCatLoc = 0;

		while (idx < TOTALNUMEXHBNK_SY)
		{
		    t2uint16 = ((GET_B_ivzkat1Old && (tengstdmd <= TMASKIV1)) ? AHEKS1A(idx) : AHEKSA(idx));
			t2uint32 = (uint32)DivU32((uint32)DivU32(((uint32)fzkatsbOld_w[idx] << 15),(t2uint16)),5);
			t1sint16 = (t2uint32 > (32767)?(sint16)32767:(sint16)t2uint32);

      	    if (t1sint16 > stStdDiagValCatLoc)
		    {
				  stStdDiagValCatLoc = t1sint16;
		    }
		    idx++;
		}
		MisfDet_StdDiagValCat  = stStdDiagValCatLoc;
		MisfDet_stStdDiagValCat = 1;
#if (SYSDIAG_NROBDOBSVRCFG_SC > 0)
        MisfDet_flgNrmFltCatWrOk =  SysDiag_RprtNrmFltVal((uint16) MisfDet_nrFltIdCat_C, (sint16)MisfDet_StdDiagValCat, (uint8)SYSDIAG_STNRMTYPUP_SC);
#endif
    }
    else
    {
		MisfDet_stStdDiagValCat = 0;
    }

    PUT_B_ivzkat1Old (GET_B_ivzkat1);

    for (idx=0u; idx<TOTALNUMEXHBNK_SY; idx++)
    {
    	fzkatsbOld_w[idx] = fzkatsb_w[idx];
	}

    ivzkatold_w = ivzkat_w;

}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"
