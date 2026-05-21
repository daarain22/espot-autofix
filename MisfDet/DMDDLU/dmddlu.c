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


#define     DMDDLU_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */


#include   PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
#include    "dsm.h"
#include    "syc.h"
#include    "misfdet.h"
#include   <dmddlu.d>
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */


/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

#ifndef BUEK_SY
  #error >>>> 'BUEK_SY' not defined
#endif

#ifndef SY_DLUTVAR
  #error >>>> 'SY_DLUTVAR' not defined
#endif

#ifndef SY_DMDADAP
  #error >>>> 'SY_DMDADAP' not defined
#endif

#ifndef SY_DMDBTGT
  #error >>>> 'SY_DMDBTGT' undefined!
#endif

#ifndef SY_FANT
  #error >>>> 'SY_FANT' not defined
#endif

#ifndef SY_HEV
  #error >>>> 'SY_HEV' not defined
#endif

#ifndef SY_HMB
  #error >>>> 'SY_HMB' not defined
#endif

#ifndef MISFDET_REDFCT_SC
  #error >>>> 'MISFDET_REDFCT_SC' undefined!
#endif

#ifndef SY_SCH
  #error >>>> 'SY_SCH' not defined
#endif

#ifndef ECUNUM_SY
  #error >>>> 'ECUNUM_SY' not defined
#endif

#ifndef SY_VS
  #error >>>> 'SY_VS' not defined
#endif

#if(SY_VS == 1)
    #ifndef SY_VSDMD
      #error >>>> 'SY_VSDMD' not defined
    #endif
#endif

#ifndef SY_VVT
  #error >>>> 'SY_VVT' not defined
#endif

#ifndef MISFDET_NUMCYLMAX_SC
  #error >>>> 'MISFDET_NUMCYLMAX_SC' not defined
#endif

/* Define-Constants                                                     */
/* ================                                                     */
#define FAKT_ONE            32768       /* = 1.0   16 Bit   0 ... < 2   */

/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/
void dmddlu_20ms(void);
void dmddlu_syn(void);

#define START_SECTION_Task_r20ms
#include "pragma.h"
void dmddlu_20ms(void)
{
	if (SyC_stSub == SYC_DRIVE)
	{

#if (NUMCYL_CAL_OR_EVEN)
	IF_NUMCYL_EVEN
	    {
    	    sint16 temp_S16;
    /*----------------------------- Base map selection -----------------------------------------*/
	        if (!GET_B_mdstop)
	        {
	            if(GET_B_ll && (DSM_GetDscPermission(FId_MisfDetVehSpdDiag) && (VehV_v == 0))
	            #if(SY_HEV > 0)
	                && (CWIDLESEL != 1)
	            #endif
	              )
	                {
    	                fdlurb_w = KFDLURMI(midmd_w, (uint16)Epm_nEng);             /*  Epm_nEng and midmd_w input for KF_KFDLURMI */
        	        }
	            else
	            #if (SY_SCH == 1)
	                if (GET_CoEOM_flgStrat)
    	            {
        	            fdlurb_w = GKF_KFDLURS;
	                }
    	            else
	            #endif
	        #if(SY_VS == 1)
	            #if(SY_VSDMD == 1)
	                if (GET_B_vs)
	                {
	                    fdlurb_w = GKF_KFDLURV;
	                }
	                else
	            #endif
	        #endif
	        #if (SY_HMB > 0)
	            if (GET_CoEng_bHEM)
	            {
	                fdlurb_w = GKF_KFDLURHM;
	            }
	            else
	        #endif
	        #if (SY_DMDBTGT > 0)
	            if (PT_stTraType == TRA_DCT)
    	        {
	                fdlurb_w = GKF_KFDLUR4;  /* For double clutch transmision */
    	        }
	            else if (PT_stTraType == TRA_MT)
    	        {
        	        fdlurb_w = GKF_KFDLUR3; /* For manual gear transmission */
	            }
    	        else
	        #endif
 	  #if (MISFDET_REDFCT_SC == 0)
    	        if (GET_B_wkr)
        	    {
            	    fdlurb_w = GKF_KFDLUR2;
	            }
    	        else if (GET_B_wk)
        	    {
            	    fdlurb_w = GKF_KFDLUR1;
	            }
    	        else
	  #endif
        	    {
            	    fdlurb_w = GKF_KFDLUR;
	            }
        
    /*----------------------------- dlur corrections -----------------------------------------*/
	  #if (SY_VVT == 1)
    	        if ((fofstat >= 1) || (fonstat >= 2) || (lurminstat >= 2))
	  #else
    	        if ((fofstat >= 1) || (fonstat >= 2))
	  #endif
    	        {
        	        temp_S16 = add_S16S16_S16(fdlurb_w, flurktm_w);
	  #if ((SY_DMDADAP == 0) && (SY_DLUTVAR > 0))
    	    #if (NUMCYL_CAL_OR_EQ_4)
			    IF_NUMCYL_EQ_4
					{
					    if(fofstat == 2)
        	            {
            	            temp_S16 = add_S16S16_S16(temp_S16, mul_S16S16_S16(flurmin3_w, 2));
                	    }
					}
			#endif		
	  #endif
    	            fdlurs_w = add_S16S16_S16(temp_S16, GKL_DLURMIN);
        	    }
            	else
	            {
    	            fdlurs_w = add_S16S16_S16(fdlurb_w, flurktm_w);
        	    }        
        /*------------- Multiplication factor for catalyst heating ----------------------*/
	  #if (MISFDET_REDFCT_SC == 0)	
	            if (GET_B_lurkhe_corr)
    	        {
        	        fdlurkhei_w = KL_DLURKHE;   /* zwavgret is used as input to curve DLURKHE  */
	            }
    	        else
	  #endif
        	    {
            	    fdlurkhei_w = (uint16)FAKT_ONE; /* FAKT_ONE = 32768 dec. = 1.0 phys. */
	            }
    	        fdlurs_w = mul_R15_S16U16_S16(fdlurs_w, (uint16)fdlurkhei_w);
        
        /*------------- Offset for end of line test with increased idle speed ----------*/
	        #if (SY_FANT > 0)
    	        if ( GET_MisfDet_stNIncByTstrReq )
        	    {
            	    fdlurs_w = add_S16S16_S16( fdlurs_w, MisfDet_dnDifThdOffsNInc_C );
	            }
	        #endif

        /*------------- Offset during 2 SG torque deviation after torque drop ------*/
	        #if ( (ECUNUM_SY > 1) && (BUEK_SY > 0) )
    	        if(GET_MisfDet_stBnkDeAftTqDrp)
        	    {
            	   MisfDet_dnDifThdOffsBnkDeAftTqDrp = GKF_MisfDet_dnDifThdOffsBnkDeAftTqDrp_GM;
	               fdlurs_w = add_S16S16_S16( fdlurs_w, MisfDet_dnDifThdOffsBnkDeAftTqDrp);
    	        }
        	    else 
	            {
    	            MisfDet_dnDifThdOffsBnkDeAftTqDrp = 0;
        	    }
	        #endif
    	    }
        }
#endif /* ((SY_ZYLZG == 3) || (SY_ZYLZG == 5)) */
        
	}
}




#define STOP_SECTION_Task_r20ms
#include "pragma.h"


#define START_SECTION_Task_rsyn
#include "pragma.h"
void dmddlu_syn(void)
{
    
#if (NUMCYL_CAL_OR_EVEN)
	IF_NUMCYL_EVEN
        {
		    sint16 temp_S16;

            if (!GET_B_mdstop)
            {
            /*--- calculation of dlurs ---*/
    #if (SY_HMB > 0)
                if (GET_CoEng_bHEM)
                {
                    temp_S16 = sub_S16S16_S16(dlurs_w, KW_DMXRDLHM);
                }
                else
    #endif
                {
                    temp_S16 = sub_S16S16_S16(dlurs_w, KW_DMXRDL);
                }

                if(temp_S16 > fdlurs_w)
                {
                    dlurs_w = temp_S16;
                }
                else
                {
                    dlurs_w = fdlurs_w;
                }

            /*--- calculation of B_dluerk ---*/
                PUT_B_dlutsk(dlutsk_w > dlurs_w);
                if (GET_B_lustop || (Epm_nEngLRes < KW_NMIDLU) || GET_B_analu)
                {
                    CLR_B_dluerk;
                }
                else
                {
                    PUT_B_dluerk(GET_B_dlutsk);
                }

            }
        }

#endif /*  ((SY_ZYLZG == 3) || (SY_ZYLZG == 5)) */
}       
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

